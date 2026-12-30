// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#include <CppUnitTest.h>

#include <CppRuntimeOptions.h>
#include <Networking/WinRTHttpResource.h>
#include <Networking/WinRTTypes.h>
#include <winrt/Windows.Storage.Streams.h>
#include "WinRTNetworkingMocks.h"

// Windows API
#include <Windows.h>
// Leaving a line so clang-format does not reorder the WinInet include.
#include <WinInet.h>

// Standard Library
#include <atomic>
#include <chrono>
#include <future>
#include <thread>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace winrt::Windows::Web::Http;

using Microsoft::React::Networking::ResponseOperation;
using Microsoft::React::Networking::WinRTHttpResource;
using winrt::Windows::Foundation::Uri;

namespace Microsoft::React::Test {

namespace {

struct RequestResult {
  int StatusCode{0};
  std::string Content;
  std::string Error;
  bool IsTimeout{false};
};

RequestResult SendRequest(std::string method, WinRTHttpResource::HttpClientFactory clientFactory, int64_t timeout = 0) {
  auto initialClient = clientFactory();
  auto resource = std::make_shared<WinRTHttpResource>(std::move(initialClient), std::move(clientFactory));
  auto result = std::make_shared<RequestResult>();
  auto completionCount = std::make_shared<std::atomic<int>>(0);
  auto completed = std::make_shared<std::promise<void>>();

  resource->SetOnResponse([result](int64_t, Microsoft::React::Networking::IHttpResource::Response &&response) {
    result->StatusCode = static_cast<int>(response.StatusCode);
  });
  resource->SetOnData([result](int64_t, std::string &&content) { result->Content = std::move(content); });
  resource->SetOnResponseComplete([completionCount, completed](int64_t) {
    if (++(*completionCount) == 1) {
      completed->set_value();
    }
  });
  resource->SetOnError([result, completionCount, completed](int64_t, std::string &&error, bool isTimeout) {
    result->Error = std::move(error);
    result->IsTimeout = isTimeout;
    if (++(*completionCount) == 1) {
      completed->set_value();
    }
  });

  resource->SendRequest(
      std::move(method),
      "http://mockserver.rnw/officedev/office-js/issues/4972",
      1, /*requestId*/
      {}, /*headers*/
      {}, /*data*/
      "text",
      false, /*useIncrementalUpdates*/
      timeout,
      false, /*withCredentials*/
      [](int64_t) {});

  completed->get_future().wait();
  return *result;
}

HttpClient MakeFailingClient(std::shared_ptr<std::atomic<int>> attempts, HRESULT error) {
  auto filter = winrt::make<MockHttpBaseFilter>();
  filter.as<MockHttpBaseFilter>()->Mocks.SendRequestAsync = [attempts,
                                                             error](HttpRequestMessage const &) -> ResponseOperation {
    ++(*attempts);
    throw winrt::hresult_error{error};
    co_return nullptr;
  };

  return HttpClient{filter};
}

HttpClient MakeSuccessfulClient(
    std::shared_ptr<std::atomic<int>> attempts,
    HttpStatusCode status = HttpStatusCode::Ok) {
  auto filter = winrt::make<MockHttpBaseFilter>();
  filter.as<MockHttpBaseFilter>()->Mocks.SendRequestAsync =
      [attempts, status](HttpRequestMessage const &request) -> ResponseOperation {
    ++(*attempts);
    HttpResponseMessage response{status};
    response.RequestMessage(request);
    response.Content(HttpStringContent{status == HttpStatusCode::Ok ? L"recovered" : L"server error"});
    co_return response;
  };

  return HttpClient{filter};
}

HttpClient
MakeDelayedFailingClient(std::shared_ptr<std::atomic<int>> attempts, HRESULT error, std::chrono::milliseconds delay) {
  auto filter = winrt::make<MockHttpBaseFilter>();
  filter.as<MockHttpBaseFilter>()->Mocks.SendRequestAsync =
      [attempts, error, delay](HttpRequestMessage const &) -> ResponseOperation {
    // Lambda captures are not part of the coroutine frame. Copy them before suspending.
    auto coError = error;
    ++(*attempts);
    co_await winrt::resume_after(winrt::Windows::Foundation::TimeSpan{delay.count() * 10000});
    throw winrt::hresult_error{coError};
    co_return nullptr;
  };

  return HttpClient{filter};
}

HttpClient MakeDelayedSuccessfulClient(std::shared_ptr<std::atomic<int>> attempts, std::chrono::milliseconds delay) {
  auto filter = winrt::make<MockHttpBaseFilter>();
  filter.as<MockHttpBaseFilter>()->Mocks.SendRequestAsync =
      [attempts, delay](HttpRequestMessage const &request) -> ResponseOperation {
    // Lambda captures and reference parameters do not outlive suspension. Copy them before suspending.
    auto coRequest = request;
    ++(*attempts);
    co_await winrt::resume_after(winrt::Windows::Foundation::TimeSpan{delay.count() * 10000});
    HttpResponseMessage response{HttpStatusCode::Ok};
    response.RequestMessage(coRequest);
    response.Content(HttpStringContent{L"recovered"});
    co_return response;
  };

  return HttpClient{filter};
}

HttpClient MakeBodyCapturingClient(std::shared_ptr<std::vector<uint8_t>> sentBody) {
  auto filter = winrt::make<MockHttpBaseFilter>();
  filter.as<MockHttpBaseFilter>()->Mocks.SendRequestAsync =
      [sentBody](HttpRequestMessage const &request) -> ResponseOperation {
    // Lambda captures and reference parameters do not outlive suspension. Copy them before suspending.
    auto coRequest = request;
    auto coSentBody = sentBody;
    if (auto content = coRequest.Content()) {
      auto buffer = co_await content.ReadAsBufferAsync();
      auto reader = winrt::Windows::Storage::Streams::DataReader::FromBuffer(buffer);
      coSentBody->resize(buffer.Length());
      reader.ReadBytes(*coSentBody);
    }
    HttpResponseMessage response{HttpStatusCode::Ok};
    response.RequestMessage(coRequest);
    response.Content(HttpStringContent{L"ok"});
    co_return response;
  };

  return HttpClient{filter};
}

// Stands in for BlobModuleRequestBodyHandler: claims every body and returns fixed bytes.
struct FixedBytesRequestBodyHandler : public Microsoft::React::IRequestBodyHandler {
  std::vector<uint8_t> Bytes;

  bool Supports(winrt::Microsoft::ReactNative::JSValueObject &) override {
    return true;
  }

  winrt::Microsoft::ReactNative::JSValueObject ToRequestBody(
      winrt::Microsoft::ReactNative::JSValueObject &,
      std::string &) override {
    return {
        {"type", "application/octet-stream"},
        {"size", Bytes.size()},
        {"bytes", winrt::Microsoft::ReactNative::JSValueArray(Bytes.cbegin(), Bytes.cend())}};
  }
};

} // namespace

TEST_CLASS (WinRTHttpResourceUnitTest) {
  TEST_CLASS_INITIALIZE(Initialize) {
    winrt::uninit_apartment();
  }

  TEST_METHOD_CLEANUP(MethodCleanup) {
    Microsoft::React::SetRuntimeOptionBool("Http.RetryOnTransientNetworkError", false);
  }

  TEST_METHOD(RetryDisabledPreservesConnectionFailure) {
    auto attempts = std::make_shared<std::atomic<int>>(0);
    auto clientCreations = std::make_shared<std::atomic<int>>(0);

    auto result = SendRequest("GET", [attempts, clientCreations]() {
      ++(*clientCreations);
      return MakeFailingClient(attempts, HRESULT_FROM_WIN32(ERROR_INTERNET_CANNOT_CONNECT));
    });

    Assert::AreEqual(1, attempts->load());
    Assert::AreEqual(1, clientCreations->load());
    Assert::AreNotEqual("", result.Error.c_str());
  }

  TEST_METHOD(GetConnectionFailureCreatesFreshClientAndRetriesOnce) {
    auto attempts = std::make_shared<std::atomic<int>>(0);
    auto clientCreations = std::make_shared<std::atomic<int>>(0);
    Microsoft::React::SetRuntimeOptionBool("Http.RetryOnTransientNetworkError", true);

    auto result = SendRequest("GET", [attempts, clientCreations]() {
      auto creation = ++(*clientCreations);
      return creation == 1 ? MakeFailingClient(attempts, HRESULT_FROM_WIN32(ERROR_INTERNET_CANNOT_CONNECT))
                           : MakeSuccessfulClient(attempts);
    });

    Assert::AreEqual(2, attempts->load());
    Assert::AreEqual(2, clientCreations->load());
    Assert::AreEqual(200, result.StatusCode);
    Assert::AreEqual("recovered", result.Content.c_str());
    Assert::AreEqual("", result.Error.c_str());
  }

  TEST_METHOD(HeadConnectionFailureCreatesFreshClientAndRetriesOnce) {
    auto attempts = std::make_shared<std::atomic<int>>(0);
    auto clientCreations = std::make_shared<std::atomic<int>>(0);
    Microsoft::React::SetRuntimeOptionBool("Http.RetryOnTransientNetworkError", true);

    auto result = SendRequest("HEAD", [attempts, clientCreations]() {
      auto creation = ++(*clientCreations);
      return creation == 1 ? MakeFailingClient(attempts, HRESULT_FROM_WIN32(ERROR_INTERNET_CANNOT_CONNECT))
                           : MakeSuccessfulClient(attempts);
    });

    Assert::AreEqual(2, attempts->load());
    Assert::AreEqual(2, clientCreations->load());
    Assert::AreEqual(200, result.StatusCode);
    Assert::AreEqual("", result.Error.c_str());
  }

  TEST_METHOD(GetRepeatedConnectionFailureStopsAfterOneRetry) {
    auto attempts = std::make_shared<std::atomic<int>>(0);
    auto clientCreations = std::make_shared<std::atomic<int>>(0);
    Microsoft::React::SetRuntimeOptionBool("Http.RetryOnTransientNetworkError", true);

    auto result = SendRequest("GET", [attempts, clientCreations]() {
      ++(*clientCreations);
      return MakeFailingClient(attempts, HRESULT_FROM_WIN32(ERROR_INTERNET_CANNOT_CONNECT));
    });

    Assert::AreEqual(2, attempts->load());
    Assert::AreEqual(2, clientCreations->load());
    Assert::AreNotEqual("", result.Error.c_str());
  }

  TEST_METHOD(GetInternetTimeoutCreatesFreshClientAndRetriesOnce) {
    auto attempts = std::make_shared<std::atomic<int>>(0);
    auto clientCreations = std::make_shared<std::atomic<int>>(0);
    Microsoft::React::SetRuntimeOptionBool("Http.RetryOnTransientNetworkError", true);

    auto result = SendRequest("GET", [attempts, clientCreations]() {
      auto creation = ++(*clientCreations);
      return creation == 1 ? MakeFailingClient(attempts, HRESULT_FROM_WIN32(ERROR_INTERNET_TIMEOUT))
                           : MakeSuccessfulClient(attempts);
    });

    Assert::AreEqual(2, attempts->load());
    Assert::AreEqual(2, clientCreations->load());
    Assert::AreEqual(200, result.StatusCode);
    Assert::AreEqual("recovered", result.Content.c_str());
    Assert::AreEqual("", result.Error.c_str());
  }

  TEST_METHOD(PostConnectionFailureDoesNotRetry) {
    auto attempts = std::make_shared<std::atomic<int>>(0);
    auto clientCreations = std::make_shared<std::atomic<int>>(0);
    Microsoft::React::SetRuntimeOptionBool("Http.RetryOnTransientNetworkError", true);

    auto result = SendRequest("POST", [attempts, clientCreations]() {
      ++(*clientCreations);
      return MakeFailingClient(attempts, HRESULT_FROM_WIN32(ERROR_INTERNET_CANNOT_CONNECT));
    });

    Assert::AreEqual(1, attempts->load());
    Assert::AreEqual(1, clientCreations->load());
    Assert::AreNotEqual("", result.Error.c_str());
  }

  TEST_METHOD(MixedCaseGetConnectionFailureCreatesFreshClientAndRetriesOnce) {
    auto attempts = std::make_shared<std::atomic<int>>(0);
    auto clientCreations = std::make_shared<std::atomic<int>>(0);
    Microsoft::React::SetRuntimeOptionBool("Http.RetryOnTransientNetworkError", true);

    auto result = SendRequest("gEt", [attempts, clientCreations]() {
      auto creation = ++(*clientCreations);
      return creation == 1 ? MakeFailingClient(attempts, HRESULT_FROM_WIN32(ERROR_INTERNET_CANNOT_CONNECT))
                           : MakeSuccessfulClient(attempts);
    });

    Assert::AreEqual(2, attempts->load());
    Assert::AreEqual(2, clientCreations->load());
    Assert::AreEqual(200, result.StatusCode);
    Assert::AreEqual("recovered", result.Content.c_str());
    Assert::AreEqual("", result.Error.c_str());
  }

  TEST_METHOD(RetryUsesRemainingRequestTimeout) {
    auto attempts = std::make_shared<std::atomic<int>>(0);
    auto clientCreations = std::make_shared<std::atomic<int>>(0);
    Microsoft::React::SetRuntimeOptionBool("Http.RetryOnTransientNetworkError", true);

    auto start = std::chrono::steady_clock::now();
    auto result = SendRequest(
        "GET",
        [attempts, clientCreations]() {
          auto creation = ++(*clientCreations);
          return creation == 1
              ? MakeDelayedFailingClient(
                    attempts, HRESULT_FROM_WIN32(ERROR_INTERNET_CANNOT_CONNECT), std::chrono::milliseconds{200})
              : MakeDelayedSuccessfulClient(attempts, std::chrono::milliseconds{1000});
        },
        800);
    auto elapsed = std::chrono::steady_clock::now() - start;

    Assert::AreEqual(2, attempts->load());
    Assert::AreEqual(2, clientCreations->load());
    Assert::IsTrue(result.IsTimeout);
    Assert::AreNotEqual("", result.Error.c_str());
    Assert::IsTrue(elapsed < std::chrono::milliseconds{1200});
  }

  // Regression test for a Copilot PR review comment on #16662: if client replacement, the factory mutex wait, or
  // request reconstruction consumes the remaining timeout budget, the retry loop must report the timeout instead
  // of dispatching another request.
  TEST_METHOD(SlowClientReplacementExceedingTimeoutReportsTimeoutWithoutRetryDispatch) {
    auto attempts = std::make_shared<std::atomic<int>>(0);
    auto clientCreations = std::make_shared<std::atomic<int>>(0);
    Microsoft::React::SetRuntimeOptionBool("Http.RetryOnTransientNetworkError", true);

    auto result = SendRequest(
        "GET",
        [attempts, clientCreations]() {
          auto creation = ++(*clientCreations);
          if (creation == 1) {
            return MakeFailingClient(attempts, HRESULT_FROM_WIN32(ERROR_INTERNET_CANNOT_CONNECT));
          }

          // Simulate a slow replacement client creation (e.g. factory-mutex contention or expensive
          // reconstruction) that, by itself, consumes the remaining request timeout budget.
          std::this_thread::sleep_for(std::chrono::milliseconds{300});
          return MakeSuccessfulClient(attempts);
        },
        100);

    Assert::AreEqual(1, attempts->load());
    Assert::AreEqual(2, clientCreations->load());
    Assert::IsTrue(result.IsTimeout);
    Assert::AreNotEqual("", result.Error.c_str());
  }

  // Aborts the request while the replacement client is being created, optionally waiting past the request timeout
  // before letting replacement finish, and verifies no callback is delivered for the aborted request.
  void TestAbortDuringClientReplacement(int64_t timeout, std::chrono::milliseconds delayAfterAbort) {
    auto attempts = std::make_shared<std::atomic<int>>(0);
    auto clientCreations = std::make_shared<std::atomic<int>>(0);
    auto callbackCount = std::make_shared<std::atomic<int>>(0);
    auto replacementStarted = std::make_shared<std::promise<void>>();
    auto allowReplacement = std::make_shared<std::promise<void>>();
    auto allowReplacementFuture = allowReplacement->get_future().share();
    Microsoft::React::SetRuntimeOptionBool("Http.RetryOnTransientNetworkError", true);

    WinRTHttpResource::HttpClientFactory clientFactory =
        [attempts, clientCreations, replacementStarted, allowReplacementFuture]() {
          auto creation = ++(*clientCreations);
          if (creation == 1) {
            return MakeFailingClient(attempts, HRESULT_FROM_WIN32(ERROR_INTERNET_CANNOT_CONNECT));
          }

          replacementStarted->set_value();
          allowReplacementFuture.wait();
          return MakeSuccessfulClient(attempts);
        };

    auto initialClient = clientFactory();
    auto resource = std::make_shared<WinRTHttpResource>(std::move(initialClient), std::move(clientFactory));
    resource->SetOnResponse(
        [callbackCount](int64_t, Microsoft::React::Networking::IHttpResource::Response &&) { ++(*callbackCount); });
    resource->SetOnData([callbackCount](int64_t, std::string &&) { ++(*callbackCount); });
    resource->SetOnResponseComplete([callbackCount](int64_t) { ++(*callbackCount); });
    resource->SetOnError([callbackCount](int64_t, std::string &&, bool) { ++(*callbackCount); });

    resource->SendRequest(
        "GET",
        "http://mockserver.rnw/officedev/office-js/issues/4972",
        1, /*requestId*/
        {}, /*headers*/
        {}, /*data*/
        "text",
        false, /*useIncrementalUpdates*/
        timeout,
        false, /*withCredentials*/
        [](int64_t) {});

    replacementStarted->get_future().wait();
    resource->AbortRequest(1);
    std::this_thread::sleep_for(delayAfterAbort);
    allowReplacement->set_value();
    std::this_thread::sleep_for(std::chrono::milliseconds{50});

    Assert::AreEqual(1, attempts->load());
    Assert::AreEqual(2, clientCreations->load());
    Assert::AreEqual(0, callbackCount->load());
  }

  TEST_METHOD(AbortDuringClientReplacementDoesNotDeliverRetryResponse) {
    TestAbortDuringClientReplacement(0 /*timeout*/, std::chrono::milliseconds{0});
  }

  TEST_METHOD(AbortDuringClientReplacementDoesNotDeliverTimeoutAfterDeadline) {
    TestAbortDuringClientReplacement(100 /*timeout*/, std::chrono::milliseconds{300});
  }

  TEST_METHOD(ConcurrentFailuresShareOneReplacementClient) {
    auto attempts = std::make_shared<std::atomic<int>>(0);
    auto clientCreations = std::make_shared<std::atomic<int>>(0);
    auto completions = std::make_shared<std::atomic<int>>(0);
    auto completed = std::make_shared<std::promise<void>>();
    Microsoft::React::SetRuntimeOptionBool("Http.RetryOnTransientNetworkError", true);

    WinRTHttpResource::HttpClientFactory clientFactory = [attempts, clientCreations]() {
      auto creation = ++(*clientCreations);
      if (creation > 1) {
        return MakeSuccessfulClient(attempts);
      }

      auto filter = winrt::make<MockHttpBaseFilter>();
      filter.as<MockHttpBaseFilter>()->Mocks.SendRequestAsync =
          [attempts](HttpRequestMessage const &) -> ResponseOperation {
        // Lambda captures are not part of the coroutine frame. Copy them before suspending.
        auto coAttempts = attempts;
        ++(*coAttempts);
        while (coAttempts->load() < 2) {
          co_await winrt::resume_after(winrt::Windows::Foundation::TimeSpan{10000});
        }
        throw winrt::hresult_error{HRESULT_FROM_WIN32(ERROR_INTERNET_CANNOT_CONNECT)};
        co_return nullptr;
      };
      return HttpClient{filter};
    };

    auto initialClient = clientFactory();
    auto resource = std::make_shared<WinRTHttpResource>(std::move(initialClient), std::move(clientFactory));
    resource->SetOnResponse([](int64_t, Microsoft::React::Networking::IHttpResource::Response &&) {});
    resource->SetOnData([](int64_t, std::string &&) {});
    resource->SetOnResponseComplete([completions, completed](int64_t) {
      if (++(*completions) == 2) {
        completed->set_value();
      }
    });
    resource->SetOnError([completions, completed](int64_t, std::string &&, bool) {
      if (++(*completions) == 2) {
        completed->set_value();
      }
    });

    for (int64_t requestId = 1; requestId <= 2; ++requestId) {
      resource->SendRequest(
          "GET",
          "http://mockserver.rnw/officedev/office-js/issues/4972",
          requestId,
          {}, /*headers*/
          {}, /*data*/
          "text",
          false, /*useIncrementalUpdates*/
          0, /*timeout*/
          false, /*withCredentials*/
          [](int64_t) {});
    }

    completed->get_future().wait();

    Assert::AreEqual(4, attempts->load());
    Assert::AreEqual(2, clientCreations->load());
    Assert::AreEqual(2, completions->load());
  }

  // Regression test for a Copilot PR review comment on #16717: a retry that waits for m_mutex while a concurrent
  // retry dispatches must not dispatch once its timeout deadline has expired.
  TEST_METHOD(RetryBlockedByConcurrentDispatchPastDeadlineReportsTimeoutWithoutDispatch) {
    auto clientCreations = std::make_shared<std::atomic<int>>(0);
    auto originalDispatches = std::make_shared<std::atomic<int>>(0);
    auto replacementDispatches = std::make_shared<std::atomic<int>>(0);
    auto replacementDispatchStarted = std::make_shared<std::atomic<bool>>(false);
    auto firstSucceeded = std::make_shared<std::atomic<bool>>(false);
    auto secondTimedOut = std::make_shared<std::atomic<bool>>(false);
    auto completions = std::make_shared<std::atomic<int>>(0);
    auto completed = std::make_shared<std::promise<void>>();
    Microsoft::React::SetRuntimeOptionBool("Http.RetryOnTransientNetworkError", true);

    WinRTHttpResource::HttpClientFactory clientFactory =
        [clientCreations, originalDispatches, replacementDispatches, replacementDispatchStarted]() {
          auto filter = winrt::make<MockHttpBaseFilter>();
          if (++(*clientCreations) == 1) {
            // The first request fails once both requests have been dispatched to the original client, so neither
            // starts on the replacement client. The second fails only after the first request's retry holds
            // m_mutex while dispatching.
            filter.as<MockHttpBaseFilter>()->Mocks.SendRequestAsync =
                [originalDispatches,
                 replacementDispatchStarted](HttpRequestMessage const &request) -> ResponseOperation {
              // Lambda captures and reference parameters do not outlive suspension. Copy them before suspending.
              auto coDispatches = originalDispatches;
              auto coStarted = replacementDispatchStarted;
              auto isFirstRequest = request.RequestUri().Path() == L"/first";
              ++(*coDispatches);
              while (isFirstRequest ? coDispatches->load() < 2 : !coStarted->load()) {
                co_await winrt::resume_after(winrt::Windows::Foundation::TimeSpan{10000});
              }
              throw winrt::hresult_error{HRESULT_FROM_WIN32(ERROR_INTERNET_CANNOT_CONNECT)};
              co_return nullptr;
            };
          } else {
            filter.as<MockHttpBaseFilter>()->Mocks.SendRequestAsync =
                [replacementDispatches,
                 replacementDispatchStarted](HttpRequestMessage const &request) -> ResponseOperation {
              if (++(*replacementDispatches) == 1) {
                replacementDispatchStarted->store(true);
                // Runs synchronously inside TryStartRetry, holding m_mutex past the second request's deadline.
                std::this_thread::sleep_for(std::chrono::milliseconds{600});
              }
              HttpResponseMessage response{HttpStatusCode::Ok};
              response.RequestMessage(request);
              response.Content(HttpStringContent{L"recovered"});
              co_return response;
            };
          }
          return HttpClient{filter};
        };

    auto initialClient = clientFactory();
    auto resource = std::make_shared<WinRTHttpResource>(std::move(initialClient), std::move(clientFactory));
    resource->SetOnResponse([](int64_t, Microsoft::React::Networking::IHttpResource::Response &&) {});
    resource->SetOnData([](int64_t, std::string &&) {});
    resource->SetOnResponseComplete([firstSucceeded, completions, completed](int64_t requestId) {
      if (requestId == 1) {
        firstSucceeded->store(true);
      }
      if (++(*completions) == 2) {
        completed->set_value();
      }
    });
    resource->SetOnError([secondTimedOut, completions, completed](int64_t requestId, std::string &&, bool isTimeout) {
      if (requestId == 2 && isTimeout) {
        secondTimedOut->store(true);
      }
      if (++(*completions) == 2) {
        completed->set_value();
      }
    });

    resource->SendRequest(
        "GET",
        "http://mockserver.rnw/first",
        1, /*requestId*/
        {}, /*headers*/
        {}, /*data*/
        "text",
        false, /*useIncrementalUpdates*/
        0, /*timeout*/
        false, /*withCredentials*/
        [](int64_t) {});
    resource->SendRequest(
        "GET",
        "http://mockserver.rnw/second",
        2, /*requestId*/
        {}, /*headers*/
        {}, /*data*/
        "text",
        false, /*useIncrementalUpdates*/
        300, /*timeout*/
        false, /*withCredentials*/
        [](int64_t) {});

    completed->get_future().wait();

    Assert::AreEqual(2, clientCreations->load());
    Assert::AreEqual(1, replacementDispatches->load());
    Assert::IsTrue(firstSucceeded->load());
    Assert::IsTrue(secondTimedOut->load());
  }

  TEST_METHOD(CertificateValidationFailureDoesNotRetry) {
    auto attempts = std::make_shared<std::atomic<int>>(0);
    auto clientCreations = std::make_shared<std::atomic<int>>(0);
    Microsoft::React::SetRuntimeOptionBool("Http.RetryOnTransientNetworkError", true);

    auto result = SendRequest("GET", [attempts, clientCreations]() {
      ++(*clientCreations);
      return MakeFailingClient(attempts, HRESULT_FROM_WIN32(ERROR_INTERNET_INVALID_CA));
    });

    Assert::AreEqual(1, attempts->load());
    Assert::AreEqual(1, clientCreations->load());
    Assert::AreNotEqual("", result.Error.c_str());
  }

  TEST_METHOD(HttpErrorResponseDoesNotRetry) {
    auto attempts = std::make_shared<std::atomic<int>>(0);
    auto clientCreations = std::make_shared<std::atomic<int>>(0);
    Microsoft::React::SetRuntimeOptionBool("Http.RetryOnTransientNetworkError", true);

    auto result = SendRequest("GET", [attempts, clientCreations]() {
      ++(*clientCreations);
      return MakeSuccessfulClient(attempts, HttpStatusCode::ServiceUnavailable);
    });

    Assert::AreEqual(1, attempts->load());
    Assert::AreEqual(1, clientCreations->load());
    Assert::AreEqual(503, result.StatusCode);
    Assert::AreEqual("server error", result.Content.c_str());
    Assert::AreEqual("", result.Error.c_str());
  }

  TEST_METHOD(RequestBodyHandlerBytesAreSentUnchanged) {
    auto sentBody = std::make_shared<std::vector<uint8_t>>();
    auto bodyHandler = std::make_shared<FixedBytesRequestBodyHandler>();
    bodyHandler->Bytes = {0x48, 0x69, 0x21};
    auto error = std::make_shared<std::string>();
    auto completionCount = std::make_shared<std::atomic<int>>(0);
    auto completed = std::make_shared<std::promise<void>>();

    WinRTHttpResource::HttpClientFactory clientFactory = [sentBody]() { return MakeBodyCapturingClient(sentBody); };
    auto initialClient = clientFactory();
    auto resource = std::make_shared<WinRTHttpResource>(std::move(initialClient), std::move(clientFactory));
    resource->AddRequestBodyHandler(bodyHandler);
    resource->SetOnResponse([](int64_t, Microsoft::React::Networking::IHttpResource::Response &&) {});
    resource->SetOnData([](int64_t, std::string &&) {});
    resource->SetOnResponseComplete([completionCount, completed](int64_t) {
      if (++(*completionCount) == 1) {
        completed->set_value();
      }
    });
    resource->SetOnError([error, completionCount, completed](int64_t, std::string &&message, bool) {
      *error = std::move(message);
      if (++(*completionCount) == 1) {
        completed->set_value();
      }
    });

    winrt::Microsoft::ReactNative::JSValueObject data{
        {"blob", winrt::Microsoft::ReactNative::JSValueObject{{"blobId", "mock"}}}};
    resource->SendRequest(
        "POST",
        "http://mockserver.rnw/upload",
        1, /*requestId*/
        {}, /*headers*/
        std::move(data),
        "text",
        false, /*useIncrementalUpdates*/
        0, /*timeout*/
        false, /*withCredentials*/
        [](int64_t) {});

    completed->get_future().wait();

    Assert::AreEqual("", error->c_str());
    Assert::AreEqual(size_t{3}, sentBody->size());
    Assert::IsTrue(bodyHandler->Bytes == *sentBody);
  }
};

} // namespace Microsoft::React::Test
