// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#undef WINRT_LEAN_AND_MEAN

#include "WinRTHttpResource.h"

#include "HttpSettings.g.cpp"
#include <CppRuntimeOptions.h>
#include <Networking/IBlobResource.h>
#include <ReactPropertyBag.h>
#include <Utils/CppWinrtLessExceptions.h>
#include <Utils/WinRTConversions.h>
#include <utilities.h>
#include "IRedirectEventSource.h"
#include "Networking/NetworkPropertyIds.h"
#include "OriginPolicyHttpFilter.h"
#include "RedirectHttpFilter.h"

// Boost Libraries
#include <boost/algorithm/string.hpp>

// Windows API
#include <winapifamily.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Security.Cryptography.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Web.Http.Headers.h>
#if WINAPI_FAMILY_PARTITION(WINAPI_PARTITION_DESKTOP)
#include <WinInet.h>
#else
#define INTERNET_ERROR_BASE 12000
#define ERROR_INTERNET_TIMEOUT (INTERNET_ERROR_BASE + 2)
#define ERROR_INTERNET_NAME_NOT_RESOLVED (INTERNET_ERROR_BASE + 7)
#define ERROR_INTERNET_CANNOT_CONNECT (INTERNET_ERROR_BASE + 29)
#define ERROR_INTERNET_CONNECTION_ABORTED (INTERNET_ERROR_BASE + 30)
#define ERROR_INTERNET_CONNECTION_RESET (INTERNET_ERROR_BASE + 31)
#define ERROR_INTERNET_DISCONNECTED (INTERNET_ERROR_BASE + 163)
#define ERROR_INTERNET_PROXY_SERVER_UNREACHABLE (INTERNET_ERROR_BASE + 165)
#endif

// Standard Library
#include <chrono>

using std::function;
using std::scoped_lock;
using std::shared_ptr;
using std::string;
using std::vector;
using std::weak_ptr;

using winrt::fire_and_forget;
using winrt::hresult_error;
using winrt::to_hstring;
using winrt::Microsoft::ReactNative::JSValueObject;
using winrt::Windows::Foundation::IAsyncOperation;
using winrt::Windows::Foundation::IInspectable;
using winrt::Windows::Foundation::Uri;
using winrt::Windows::Security::Cryptography::CryptographicBuffer;
using winrt::Windows::Storage::StorageFile;
using winrt::Windows::Storage::Streams::DataReader;
using winrt::Windows::Storage::Streams::UnicodeEncoding;
using winrt::Windows::Web::Http::HttpBufferContent;
using winrt::Windows::Web::Http::HttpMethod;
using winrt::Windows::Web::Http::HttpRequestMessage;
using winrt::Windows::Web::Http::HttpStreamContent;
using winrt::Windows::Web::Http::HttpStringContent;
using winrt::Windows::Web::Http::IHttpClient;
using winrt::Windows::Web::Http::IHttpContent;
using winrt::Windows::Web::Http::Headers::HttpMediaTypeHeaderValue;

namespace {

constexpr uint32_t operator""_KiB(unsigned long long int x) {
  return static_cast<uint32_t>(1024 * x);
}

constexpr uint32_t operator""_MiB(unsigned long long int x) {
  return static_cast<uint32_t>(1024_KiB * x);
}

constexpr char responseTypeText[] = "text";
constexpr char responseTypeBase64[] = "base64";
constexpr char responseTypeBlob[] = "blob";
constexpr char retryOnTransientNetworkErrorOption[] = "Http.RetryOnTransientNetworkError";

bool IsRetryableMethod(HttpMethod const &method) {
  // C++/WinRT object equality checks COM identity, so compare method values instead.
  // See https://learn.microsoft.com/uwp/cpp-ref-for-winrt/get-abi.
  auto methodName = method.ToString();
  return boost::iequals(methodName, HttpMethod::Get().ToString()) ||
      boost::iequals(methodName, HttpMethod::Head().ToString());
}

bool IsRetryableTransportError(HRESULT error) noexcept {
  switch (static_cast<uint32_t>(error)) {
    case static_cast<uint32_t>(HRESULT_FROM_WIN32(ERROR_INTERNET_TIMEOUT)):
    case static_cast<uint32_t>(HRESULT_FROM_WIN32(ERROR_INTERNET_NAME_NOT_RESOLVED)):
    case static_cast<uint32_t>(HRESULT_FROM_WIN32(ERROR_INTERNET_CANNOT_CONNECT)):
    case static_cast<uint32_t>(HRESULT_FROM_WIN32(ERROR_INTERNET_CONNECTION_ABORTED)):
    case static_cast<uint32_t>(HRESULT_FROM_WIN32(ERROR_INTERNET_CONNECTION_RESET)):
    case static_cast<uint32_t>(HRESULT_FROM_WIN32(ERROR_INTERNET_DISCONNECTED)):
    case static_cast<uint32_t>(HRESULT_FROM_WIN32(ERROR_INTERNET_PROXY_SERVER_UNREACHABLE)):
      return true;
    default:
      return false;
  }
}

} // namespace
namespace Microsoft::React::Networking {

// May throw winrt::hresult_error
void AttachMultipartHeaders(IHttpContent content, const JSValueObject &headers) {
  HttpMediaTypeHeaderValue contentType{nullptr};

  // Headers are generally case-insensitive
  // https://www.ietf.org/rfc/rfc2616.txt section 4.2
  // TODO: Consolidate with PerformRequest's header parsing.
  for (auto &header : headers) {
    auto &name = header.first;
    auto value = header.second.AsString();

    if (boost::iequals(name.c_str(), "Content-Type")) {
      contentType = HttpMediaTypeHeaderValue::Parse(to_hstring(value));
    } else if (boost::iequals(name.c_str(), "Authorization")) {
      bool success = content.Headers().TryAppendWithoutValidation(to_hstring(name), to_hstring(value));
      if (!success) {
        throw hresult_error{E_INVALIDARG, L"Failed to append Authorization"};
      }
    } else {
      content.Headers().Append(to_hstring(name), to_hstring(value));
    }
  }

  if (contentType) {
    content.Headers().ContentType(contentType);
  }
}

#pragma region WinRTHttpResource

WinRTHttpResource::WinRTHttpResource(IHttpClient &&client) noexcept : m_client{std::move(client)} {}

WinRTHttpResource::WinRTHttpResource() noexcept : WinRTHttpResource(winrt::Windows::Web::Http::HttpClient{}) {}

WinRTHttpResource::WinRTHttpResource(IHttpClient &&client, HttpClientFactory clientFactory) noexcept
    : m_clientFactory{std::move(clientFactory)}, m_client{std::move(client)} {}

#pragma region IWinRTHttpRequestFactory

IAsyncOperation<HttpRequestMessage> WinRTHttpResource::CreateRequest(
    HttpMethod &&method,
    Uri &&uri,
    winrt::Windows::Foundation::Collections::IMap<winrt::hstring, IInspectable> props,
    bool includeContent) noexcept /*override*/ {
  auto request = HttpRequestMessage{std::move(method), std::move(uri)};
  for (auto prop : props) {
    request.Properties().Insert(prop.Key(), prop.Value());
  }

  auto iReqArgs = request.Properties().Lookup(L"RequestArgs");
  auto reqArgs = iReqArgs.as<RequestArgs>();
  auto self = shared_from_this();

  HttpMediaTypeHeaderValue contentType{nullptr};
  string contentEncoding;
  string contentLength;

  // Headers are generally case-insensitive
  // https://www.ietf.org/rfc/rfc2616.txt section 4.2
  for (auto &header : reqArgs->Headers) {
    auto &name = header.first;
    auto &value = header.second;

    if (boost::iequals(name.c_str(), "Content-Type")) {
      bool success = HttpMediaTypeHeaderValue::TryParse(to_hstring(value), contentType);
      if (!success) {
        if (self->m_onError) {
          self->m_onError(reqArgs->RequestId, "Failed to parse Content-Type", false);
        }
        co_return nullptr;
      }
    } else if (boost::iequals(name.c_str(), "Content-Encoding")) {
      contentEncoding = value;
    } else if (boost::iequals(name.c_str(), "Content-Length")) {
      contentLength = value;
    } else if (boost::iequals(name.c_str(), "Authorization")) {
      bool success = request.Headers().TryAppendWithoutValidation(to_hstring(name), to_hstring(value));
      if (!success) {
        if (self->m_onError) {
          self->m_onError(reqArgs->RequestId, "Failed to append Authorization", false);
        }
        co_return nullptr;
      }
    } else if (boost::iequals(name.c_str(), "User-Agent")) {
      bool success = request.Headers().TryAppendWithoutValidation(to_hstring(name), to_hstring(value));
      if (!success) {
        if (self->m_onError) {
          self->m_onError(reqArgs->RequestId, "Failed to append User-Agent", false);
        }
        co_return nullptr;
      }
    } else {
      try {
        request.Headers().Append(to_hstring(name), to_hstring(value));
      } catch (hresult_error const &e) {
        if (self->m_onError) {
          self->m_onError(reqArgs->RequestId, Utilities::HResultToString(e), false);
        }
        co_return nullptr;
      }
    }
  }

  // Initialize content
  IHttpContent content{nullptr};
  auto &data = reqArgs->Data;
  if (includeContent && !data.empty()) {
    auto bodyHandler = self->m_requestBodyHandler.lock();
    if (bodyHandler && bodyHandler->Supports(data)) {
      auto contentTypeString = contentType ? winrt::to_string(contentType.ToString()) : "";
      JSValueObject blob;
      try {
        blob = bodyHandler->ToRequestBody(data, contentTypeString);
      } catch (const std::invalid_argument &e) {
        if (self->m_onError) {
          self->m_onError(reqArgs->RequestId, e.what(), false);
        }
        co_return nullptr;
      }
      auto &bytes = blob["bytes"].AsArray();
      auto byteVector = vector<uint8_t>(bytes.size());
      for (auto &byte : bytes) {
        byteVector.push_back(static_cast<uint8_t>(byte.AsUInt8()));
      }
      auto view = winrt::array_view<uint8_t const>{byteVector};
      auto buffer = CryptographicBuffer::CreateFromByteArray(view);
      content = HttpBufferContent{std::move(buffer)};
    } else if (data.find("string") != data.cend()) {
      content = HttpStringContent{to_hstring(data["string"].AsString())};
    } else if (data.find("base64") != data.cend()) {
      auto buffer = CryptographicBuffer::DecodeFromBase64String(to_hstring(data["base64"].AsString()));
      content = HttpBufferContent{std::move(buffer)};
    } else if (data.find("uri") != data.cend()) {
      auto file = co_await StorageFile::GetFileFromApplicationUriAsync(Uri{to_hstring(data["uri"].AsString())});
      auto stream = co_await file.OpenReadAsync();
      content = HttpStreamContent{std::move(stream)};
    } else if (data.find("formData") != data.cend()) {
      winrt::Windows::Web::Http::HttpMultipartFormDataContent multiPartContent;
      auto &formData = data["formData"].AsArray();

      // #6046 -  Overwriting WinRT's HttpMultipartFormDataContent implicit Content-Type clears the generated boundary
      contentType = nullptr;

      for (auto &formDataPart : formData) {
        IHttpContent formContent{nullptr};
        auto &formDataPartObj = formDataPart.AsObject();
        if (!formDataPartObj["string"].IsNull()) {
          formContent = HttpStringContent{to_hstring(formDataPartObj["string"].AsString())};
        } else if (!formDataPartObj["uri"].IsNull()) {
          auto filePath = to_hstring(formDataPartObj["uri"].AsString());
          auto file = co_await StorageFile::GetFileFromPathAsync(filePath);
          auto stream = co_await file.OpenReadAsync();
          formContent = HttpStreamContent{stream};
        }
        if (formContent) {
          AttachMultipartHeaders(formContent, formDataPartObj["headers"].AsObject());
          multiPartContent.Add(formContent, to_hstring(formDataPartObj["fieldName"].AsString()));
        }
      } // foreach form data part
      content = multiPartContent;
    }
  }

  // Attach content headers
  if (content != nullptr) {
    if (contentType) {
      content.Headers().ContentType(contentType);
    }
    if (!contentEncoding.empty()) {
      if (!content.Headers().ContentEncoding().TryParseAdd(to_hstring(contentEncoding))) {
        if (self->m_onError)
          self->m_onError(reqArgs->RequestId, "Failed to parse Content-Encoding", false);

        co_return nullptr;
      }
    }

    if (!contentLength.empty()) {
      try {
        const auto contentLengthHeader = std::stol(contentLength);
        content.Headers().ContentLength(contentLengthHeader);
      } catch (const std::invalid_argument &e) {
        if (self->m_onError)
          self->m_onError(reqArgs->RequestId, e.what() + string{" ["} + contentLength + "]", false);

        co_return nullptr;
      } catch (const std::out_of_range &e) {
        if (self->m_onError)
          self->m_onError(reqArgs->RequestId, e.what() + string{" ["} + contentLength + "]", false);

        co_return nullptr;
      }
    }

    request.Content(content);
  }

  co_return request;
}

#pragma endregion IWinRTHttpRequestFactory

#pragma region IHttpResource

void WinRTHttpResource::SendRequest(
    string &&method,
    string &&url,
    int64_t requestId,
    Headers &&headers,
    JSValueObject &&data,
    string &&responseType,
    bool useIncrementalUpdates,
    int64_t timeout,
    bool withCredentials,
    std::function<void(int64_t)> &&callback) noexcept /*override*/ {
  // Enforce supported args
  assert(responseType == responseTypeText || responseType == responseTypeBase64 || responseType == responseTypeBlob);

  if (callback) {
    callback(requestId);
  }

  try {
    HttpMethod httpMethod{to_hstring(std::move(method))};
    Uri uri{to_hstring(std::move(url))};

    auto iReqArgs = winrt::make<RequestArgs>();
    auto reqArgs = iReqArgs.as<RequestArgs>();
    reqArgs->RequestId = requestId;
    reqArgs->Headers = std::move(headers);
    reqArgs->Data = std::move(data);
    reqArgs->IncrementalUpdates = useIncrementalUpdates;
    reqArgs->WithCredentials = withCredentials;
    reqArgs->ResponseType = std::move(responseType);
    reqArgs->Timeout = timeout;

    PerformSendRequest(std::move(httpMethod), std::move(uri), iReqArgs);
  } catch (std::exception const &e) {
    if (m_onError) {
      m_onError(requestId, e.what(), false);
    }
  } catch (hresult_error const &e) {
    if (m_onError) {
      m_onError(requestId, Utilities::HResultToString(e), false);
    }
  } catch (...) {
    if (m_onError) {
      m_onError(requestId, "Unidentified error sending HTTP request", false);
    }
  }
}

void WinRTHttpResource::AbortRequest(int64_t requestId) noexcept /*override*/ {
  ResponseOperation request{nullptr};

  {
    scoped_lock lock{m_mutex};
    auto iter = m_responses.find(requestId);
    if (iter == std::end(m_responses)) {
      return;
    }
    request = iter->second;
    m_responses.erase(iter);
  }

  try {
    request.Cancel();
  } catch (hresult_error const &e) {
    if (m_onError) {
      m_onError(requestId, Utilities::HResultToString(e), false);
    }
  }
}

void WinRTHttpResource::ClearCookies() noexcept /*override*/ {
  assert(false);
  // NOT IMPLEMENTED
}

void WinRTHttpResource::SetOnRequestSuccess(function<void(int64_t requestId)> &&handler) noexcept /*override*/ {
  m_onRequestSuccess = std::move(handler);
}

void WinRTHttpResource::SetOnResponse(function<void(int64_t requestId, Response &&response)> &&handler) noexcept
/*override*/ {
  m_onResponse = std::move(handler);
}

void WinRTHttpResource::SetOnData(function<void(int64_t requestId, string &&responseData)> &&handler) noexcept
/*override*/ {
  m_onData = std::move(handler);
}

void WinRTHttpResource::SetOnData(function<void(int64_t requestId, JSValueObject &&responseData)> &&handler) noexcept
/*override*/
{
  m_onDataObject = std::move(handler);
}

void WinRTHttpResource::SetOnIncrementalData(
    function<void(int64_t requestId, string &&responseData, int64_t progress, int64_t total)> &&handler) noexcept
/*override*/ {
  m_onIncrementalData = std::move(handler);
}

void WinRTHttpResource::SetOnDataProgress(
    function<void(int64_t requestId, int64_t progress, int64_t total)> &&handler) noexcept
/*override*/ {
  m_onDataProgress = std::move(handler);
}

void WinRTHttpResource::SetOnResponseComplete(function<void(int64_t requestId)> &&handler) noexcept /*override*/ {
  m_onComplete = std::move(handler);
}

void WinRTHttpResource::SetOnError(
    function<void(int64_t requestId, string &&errorMessage, bool isTimeout)> &&handler) noexcept
/*override*/ {
  m_onError = std::move(handler);
}

#pragma endregion IHttpResource

void WinRTHttpResource::TrackResponse(int64_t requestId, ResponseOperation response) noexcept {
  scoped_lock lock{m_mutex};
  m_responses[requestId] = response;
}

ResponseOperation WinRTHttpResource::TryStartRetry(
    int64_t requestId,
    ResponseOperation const &expected,
    IHttpClient const &client,
    HttpRequestMessage const &request) {
  scoped_lock lock{m_mutex};
  auto iter = m_responses.find(requestId);
  if (iter == m_responses.end() || iter->second != expected) {
    return nullptr;
  }

  auto replacement = client.SendRequestAsync(request);
  iter->second = replacement;
  return replacement;
}

bool WinRTHttpResource::TryUntrackResponse(int64_t requestId, ResponseOperation const &expected) noexcept {
  scoped_lock lock{m_mutex};
  auto iter = m_responses.find(requestId);
  if (iter == m_responses.end() || (expected && iter->second != expected)) {
    return false;
  }

  m_responses.erase(iter);
  return true;
}

WinRTHttpResource::HttpClientSnapshot WinRTHttpResource::GetHttpClientSnapshot() noexcept {
  scoped_lock lock{m_mutex};
  return {m_client, m_clientGeneration};
}

bool WinRTHttpResource::TryReplaceHttpClient(uint64_t expectedGeneration) {
  if (!m_clientFactory) {
    return false;
  }

  scoped_lock factoryLock{m_clientFactoryMutex};
  {
    scoped_lock lock{m_mutex};
    if (m_clientGeneration != expectedGeneration) {
      return true;
    }
  }

  auto replacement = m_clientFactory();

  scoped_lock lock{m_mutex};
  if (m_clientGeneration != expectedGeneration) {
    return true;
  }

  m_client = std::move(replacement);
  ++m_clientGeneration;
  return true;
}

void WinRTHttpResource::InitializeHttpClient() {
  m_client = m_clientFactory();
}

fire_and_forget
WinRTHttpResource::PerformSendRequest(HttpMethod &&method, Uri &&rtUri, IInspectable const &args) noexcept {
  // Keep references after coroutine suspension.
  auto self = shared_from_this();
  auto coArgs = args;
  auto reqArgs = coArgs.as<RequestArgs>();
  auto coMethod = std::move(method);
  auto coUri = std::move(rtUri);
  auto retryOnTransientNetworkError = GetRuntimeOptionBool(retryOnTransientNetworkErrorOption);

  // Ensure background thread
  co_await winrt::resume_background();

  auto props = winrt::single_threaded_map<winrt::hstring, IInspectable>();
  props.Insert(L"RequestArgs", coArgs);
  auto timeoutDeadline = std::chrono::steady_clock::time_point::max();

  try {
    HttpRequestMessage coRequest{nullptr};
    ResponseOperation sendRequestOp{nullptr};
    ResponseOperation trackedRequestOp{nullptr};
    auto isText = reqArgs->ResponseType == responseTypeText;

    for (uint32_t attempt = 0;; ++attempt) {
      auto coRequestOp = CreateRequest(HttpMethod{coMethod}, Uri{coUri}, props, /*includeContent*/ true);
      co_await lessthrow_await_adapter<IAsyncOperation<HttpRequestMessage>>{coRequestOp};
      auto coRequestOpHR = coRequestOp.ErrorCode();
      if (coRequestOpHR < 0) {
        if (self->m_onError) {
          self->m_onError(reqArgs->RequestId, Utilities::HResultToString(std::move(coRequestOpHR)), false);
        }
        self->TryUntrackResponse(reqArgs->RequestId);
        co_return;
      }

      coRequest = coRequestOp.GetResults();

      // If URI handler is available, it takes over request processing.
      if (auto uriHandler = self->m_uriHandler.lock()) {
        auto uri = winrt::to_string(coRequest.RequestUri().ToString());
        try {
          if (uriHandler->Supports(uri, reqArgs->ResponseType)) {
            auto blob = uriHandler->Fetch(uri);
            if (self->m_onDataObject && self->m_onRequestSuccess) {
              self->m_onDataObject(reqArgs->RequestId, std::move(blob));
              self->m_onRequestSuccess(reqArgs->RequestId);
            }

            if (self->m_onComplete) {
              self->m_onComplete(reqArgs->RequestId);
            }

            self->TryUntrackResponse(reqArgs->RequestId);
            co_return;
          }
        } catch (const hresult_error &e) {
          if (self->m_onError) {
            self->m_onError(reqArgs->RequestId, Utilities::HResultToString(e), false);
          }
          self->TryUntrackResponse(reqArgs->RequestId);
          co_return;
        } catch (const std::exception &e) {
          if (self->m_onError) {
            self->m_onError(reqArgs->RequestId, e.what(), false);
          }
          self->TryUntrackResponse(reqArgs->RequestId);
          co_return;
        }
      }

      auto clientSnapshot = self->GetHttpClientSnapshot();

      if (reqArgs->Timeout > 0) {
        if (timeoutDeadline == std::chrono::steady_clock::time_point::max()) {
          timeoutDeadline = std::chrono::steady_clock::now() + std::chrono::milliseconds{reqArgs->Timeout};
        }
        auto remainingBeforeDispatch = std::chrono::duration_cast<winrt::Windows::Foundation::TimeSpan>(
            timeoutDeadline - std::chrono::steady_clock::now());
        if (remainingBeforeDispatch.count() <= 0) {
          // Client replacement, the factory mutex wait, or request reconstruction consumed the remaining
          // timeout budget. Report the timeout here instead of dispatching another request.
          // On retries, atomically claim the tracked operation first so a concurrent AbortRequest stays silent.
          if (attempt > 0 && !self->TryUntrackResponse(reqArgs->RequestId, trackedRequestOp)) {
            co_return;
          }

          if (self->m_onError) {
            self->m_onError(reqArgs->RequestId, Utilities::HResultToString(HRESULT_FROM_WIN32(ERROR_TIMEOUT)), true);
          }
          co_return;
        }
      }

      if (attempt == 0) {
        sendRequestOp = clientSnapshot.Client.SendRequestAsync(coRequest);
        self->TrackResponse(reqArgs->RequestId, sendRequestOp);
      } else {
        sendRequestOp = self->TryStartRetry(reqArgs->RequestId, trackedRequestOp, clientSnapshot.Client, coRequest);
        if (!sendRequestOp) {
          co_return;
        }
      }
      trackedRequestOp = sendRequestOp;

      if (reqArgs->Timeout > 0) {
        auto remainingTimeout = std::chrono::duration_cast<winrt::Windows::Foundation::TimeSpan>(
            timeoutDeadline - std::chrono::steady_clock::now());
        if (remainingTimeout.count() <= 0) {
          sendRequestOp.Cancel();
          if (self->m_onError) {
            self->m_onError(reqArgs->RequestId, Utilities::HResultToString(HRESULT_FROM_WIN32(ERROR_TIMEOUT)), true);
          }
          self->TryUntrackResponse(reqArgs->RequestId);
          co_return;
        }

        // See https://devblogs.microsoft.com/oldnewthing/20220415-00/?p=106486
        auto timedOut = std::make_shared<bool>(false);
        auto sendRequestTimeout = [](auto timedOut, auto ticks) -> ResponseOperation {
          co_await winrt::resume_after(ticks);
          *timedOut = true;
          co_return nullptr;
        }(timedOut, remainingTimeout);

        co_await lessthrow_await_adapter<ResponseOperation>{winrt::when_any(sendRequestOp, sendRequestTimeout)};

        // Cancel either still unfinished coroutine.
        sendRequestTimeout.Cancel();
        sendRequestOp.Cancel();

        if (*timedOut) {
          if (self->m_onError) {
            // TODO: Try to replace with either:
            //       WININET_E_TIMEOUT
            //       ERROR_INTERNET_TIMEOUT
            //       INET_E_CONNECTION_TIMEOUT
            self->m_onError(reqArgs->RequestId, Utilities::HResultToString(HRESULT_FROM_WIN32(ERROR_TIMEOUT)), true);
          }
          self->TryUntrackResponse(reqArgs->RequestId);
          co_return;
        }
      } else {
        co_await lessthrow_await_adapter<ResponseOperation>{sendRequestOp};
      }

      auto result = sendRequestOp.ErrorCode();
      if (result >= 0) {
        break;
      }

      if (attempt == 0 && retryOnTransientNetworkError && IsRetryableMethod(coMethod) &&
          IsRetryableTransportError(result) && self->TryReplaceHttpClient(clientSnapshot.Generation)) {
        continue;
      }

      if (self->m_onError) {
        self->m_onError(reqArgs->RequestId, Utilities::HResultToString(std::move(result)), false);
      }
      self->TryUntrackResponse(reqArgs->RequestId);
      co_return;
    }

    auto response = sendRequestOp.GetResults();
    if (response) {
      if (self->m_onResponse) {
        auto url = to_string(response.RequestMessage().RequestUri().AbsoluteUri());

        // Gather headers for both the response content and the response itself
        // See Invoke-WebRequest PowerShell cmdlet or Chromium response handling
        Headers responseHeaders;
        for (auto header : response.Headers()) {
          responseHeaders.emplace(to_string(header.Key()), to_string(header.Value()));
        }
        for (auto header : response.Content().Headers()) {
          responseHeaders.emplace(to_string(header.Key()), to_string(header.Value()));
        }

        self->m_onResponse(
            reqArgs->RequestId,
            {static_cast<int32_t>(response.StatusCode()), std::move(url), std::move(responseHeaders)});
      }
    }

    // #9534 - Support HTTP incremental updates
    if (response && response.Content()) {
      auto inputStream = co_await response.Content().ReadAsInputStreamAsync();
      auto reader = DataReader{inputStream};

      // Accumulate all incoming request data in 8MB chunks
      // Note, the minimum apparent valid chunk size is 128 KB
      // Apple's implementation appears to grab 5-8 KB chunks
      const uint32_t segmentSize = reqArgs->IncrementalUpdates ? 128_KiB : 8_MiB;

      // Let response handler take over, if set
      if (auto responseHandler = self->m_responseHandler.lock()) {
        if (responseHandler->Supports(reqArgs->ResponseType)) {
          vector<uint8_t> responseData{};
          while (auto loaded = co_await reader.LoadAsync(segmentSize)) {
            auto length = reader.UnconsumedBufferLength();
            auto data = vector<uint8_t>(length);
            reader.ReadBytes(data);

            responseData.insert(responseData.cend(), data.cbegin(), data.cend());
          }

          auto blob = responseHandler->ToResponseData(std::move(responseData));

          if (self->m_onDataObject && self->m_onRequestSuccess) {
            self->m_onDataObject(reqArgs->RequestId, std::move(blob));
            self->m_onRequestSuccess(reqArgs->RequestId);
          }

          if (self->m_onComplete) {
            self->m_onComplete(reqArgs->RequestId);
          }
          self->TryUntrackResponse(reqArgs->RequestId);
          co_return;
        }
      }

      if (isText) {
        reader.UnicodeEncoding(UnicodeEncoding::Utf8);
      }

      int64_t receivedBytes = 0;
      string responseData;
      winrt::Windows::Storage::Streams::IBuffer buffer;
      while (auto loaded = co_await reader.LoadAsync(segmentSize)) {
        auto length = reader.UnconsumedBufferLength();
        receivedBytes += length;

        if (isText) {
          auto data = vector<uint8_t>(length);
          reader.ReadBytes(data);

          auto incrementData = string(Common::Utilities::CheckedReinterpretCast<char *>(data.data()), data.size());
          // #9534 - Send incremental updates.
          // See https://github.com/facebook/react-native/blob/v0.70.6/Libraries/Network/RCTNetworking.mm#L561
          if (reqArgs->IncrementalUpdates) {
            responseData = std::move(incrementData);

            if (self->m_onIncrementalData) {
              // For total, see #10849
              self->m_onIncrementalData(reqArgs->RequestId, std::move(responseData), receivedBytes, 0 /*total*/);
            }
          } else {
            responseData += std::move(incrementData);
          }
        } else {
          buffer = reader.ReadBuffer(length);
          auto data = CryptographicBuffer::EncodeToBase64String(buffer);

          responseData += winrt::to_string(std::wstring_view(data));

          if (self->m_onDataProgress) {
            // For total, see #10849
            self->m_onDataProgress(reqArgs->RequestId, receivedBytes, 0 /*total*/);
          }
        }
      }

      // If dealing with text-incremental response data, use m_onIncrementalData instead
      if (self->m_onData && !(reqArgs->IncrementalUpdates && isText)) {
        self->m_onData(reqArgs->RequestId, std::move(responseData));
      }

      if (self->m_onComplete) {
        self->m_onComplete(reqArgs->RequestId);
      }
    } else {
      if (self->m_onError) {
        self->m_onError(reqArgs->RequestId, response == nullptr ? "request failed" : "No response content", false);
      }
    }
  } catch (std::exception const &e) {
    if (self->m_onError) {
      self->m_onError(reqArgs->RequestId, e.what(), false);
    }
  } catch (hresult_error const &e) {
    if (self->m_onError) {
      self->m_onError(reqArgs->RequestId, Utilities::HResultToString(e), false);
    }
  } catch (...) {
    if (self->m_onError) {
      self->m_onError(reqArgs->RequestId, "Unhandled exception during request", false);
    }
  }

  self->TryUntrackResponse(reqArgs->RequestId);
} // PerformSendRequest

#pragma region IHttpModuleProxy

void WinRTHttpResource::AddUriHandler(shared_ptr<IUriHandler> /*uriHandler*/) noexcept /*override*/
{
  // TODO: Implement custom URI handling.
}

void WinRTHttpResource::AddRequestBodyHandler(shared_ptr<IRequestBodyHandler> requestBodyHandler) noexcept /*override*/
{
  m_requestBodyHandler = weak_ptr<IRequestBodyHandler>(requestBodyHandler);
}

void WinRTHttpResource::AddResponseHandler(shared_ptr<IResponseHandler> responseHandler) noexcept /*override*/
{
  m_responseHandler = weak_ptr<IResponseHandler>(responseHandler);
}

#pragma endregion IHttpModuleProxy

#pragma endregion WinRTHttpResource

#pragma region IHttpResource

/*static*/ shared_ptr<IHttpResource> IHttpResource::Make(IInspectable const &inspectableProperties) noexcept {
  using namespace winrt::Microsoft::ReactNative;
  using winrt::Windows::Web::Http::HttpClient;

  winrt::hstring defaultUserAgent;
  if (inspectableProperties) {
    auto propBag = ReactPropertyBag{inspectableProperties.as<IReactPropertyBag>()};
    if (auto userAgentProp = propBag.Get(DefaultUserAgentPropertyId())) {
      defaultUserAgent = *userAgentProp;
    }
  }

  auto userAgent = GetRuntimeOptionString("Http.UserAgent");
  if (userAgent.size() > 0) {
    defaultUserAgent = winrt::to_hstring(userAgent);
  }

  auto originPolicy = static_cast<OriginPolicy>(GetRuntimeOptionInt("Http.OriginPolicy"));
  auto globalOrigin = GetRuntimeOptionString("Http.GlobalOrigin");
  auto createClient =
      [defaultUserAgent, originPolicy, globalOrigin](weak_ptr<IWinRTHttpRequestFactory> requestFactory) {
        auto redirFilter = winrt::make<RedirectHttpFilter>(defaultUserAgent);
        redirFilter.as<RedirectHttpFilter>()->SetRequestFactory(std::move(requestFactory));

        if (originPolicy == OriginPolicy::None) {
          return HttpClient{redirFilter};
        }

        auto opFilter = winrt::make<OriginPolicyHttpFilter>(string{globalOrigin}, redirFilter);
        redirFilter.as<RedirectHttpFilter>()->SetRedirectSource(opFilter.as<IRedirectEventSource>());

        return HttpClient{opFilter};
      };

  auto requestFactory = std::make_shared<weak_ptr<IWinRTHttpRequestFactory>>();
  auto clientFactory = [createClient = std::move(createClient), requestFactory]() {
    return createClient(*requestFactory);
  };
  auto result = std::make_shared<WinRTHttpResource>(IHttpClient{nullptr}, clientFactory);
  *requestFactory = result;
  result->InitializeHttpClient();

  // Register resource as HTTP module proxy.
  if (inspectableProperties) {
    auto propBag = ReactPropertyBag{inspectableProperties.as<IReactPropertyBag>()};
    auto moduleProxy = weak_ptr<IHttpModuleProxy>{result};
    propBag.Set(HttpModuleProxyPropertyId(), std::move(moduleProxy));

    // #11439 - Best-effort attempt to set up the HTTP handler after an initial call to addNetworkingHandler failed.
    if (auto prop = propBag.Get(BlobResourcePropertyId())) {
      if (auto blobRc = prop.Value().lock()) {
        blobRc->AddNetworkingHandler();
      }
    }
  }

  return result;
}

/*static*/ shared_ptr<IHttpResource> IHttpResource::Make() noexcept {
  auto inspectableProperties = IInspectable{nullptr};
  return Make(inspectableProperties);
}

#pragma endregion IHttpResource

} // namespace Microsoft::React::Networking

namespace winrt::Microsoft::ReactNative::implementation {

void HttpSettings::SetDefaultUserAgent(
    const winrt::Microsoft::ReactNative::ReactInstanceSettings &settings,
    const winrt::hstring &userAgent) noexcept {
  winrt::Microsoft::ReactNative::ReactPropertyBag(settings.Properties())
      .Set(::Microsoft::React::DefaultUserAgentPropertyId(), userAgent);
};

} // namespace winrt::Microsoft::ReactNative::implementation
