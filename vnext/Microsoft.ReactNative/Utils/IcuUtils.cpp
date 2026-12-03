// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#include "pch.h"
#include "IcuUtils.h"
#include <icu.h>
#include <winrt/Windows.Data.Text.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <cwctype>

namespace Microsoft::ReactNative::IcuUtils {

namespace {

void GetFallbackBoundaries(
    const wchar_t *text,
    int32_t length,
    std::vector<std::pair<int32_t, int32_t>> &boundaries) noexcept {
  try {
    winrt::Windows::Data::Text::WordsSegmenter segmenter{L"und"};
    for (const auto &token : segmenter.GetTokens(winrt::hstring{text, static_cast<uint32_t>(length)})) {
      const auto range = token.SourceTextSegment();
      boundaries.emplace_back(
          static_cast<int32_t>(range.StartPosition), static_cast<int32_t>(range.StartPosition + range.Length));
    }
  } catch (...) {
    boundaries.clear();
  }
}

} // namespace

bool IsIcuAvailable() noexcept {
  // icu.dll ships with Windows 10 1903+; react-native-win32.dll delay-loads it to also load on older systems.
  // Retain the System32 module so delay-loaded calls and iterator cleanup use the same module.
  static const HMODULE icuModule = LoadLibraryExW(L"icu.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  return icuModule != nullptr;
}

void UBreakIteratorDeleter::operator()(void *ptr) const noexcept {
  if (ptr && IsIcuAvailable()) {
    ubrk_close(static_cast<UBreakIterator *>(ptr));
  }
}

WordBreakIterator::WordBreakIterator(const wchar_t *text, int32_t length, TextBackend backend) noexcept
    : m_length(length) {
  if (!text || length <= 0) {
    return;
  }

  if (backend == TextBackend::Auto && IsIcuAvailable()) {
    UErrorCode status = U_ZERO_ERROR;
    auto *iter = ubrk_open(UBRK_WORD, nullptr, reinterpret_cast<const UChar *>(text), length, &status);
    if (U_SUCCESS(status)) {
      m_breakIterator.reset(static_cast<void *>(iter));
    }
  } else {
    GetFallbackBoundaries(text, length, m_fallbackBoundaries);
  }
}

bool WordBreakIterator::IsValid() const noexcept {
  return m_breakIterator != nullptr || !m_fallbackBoundaries.empty();
}

bool WordBreakIterator::GetWordBoundaries(int32_t position, int32_t &outStart, int32_t &outEnd) const noexcept {
  if (position < 0 || position >= m_length) {
    return false;
  }

  if (m_breakIterator) {
    auto *iter = static_cast<UBreakIterator *>(m_breakIterator.get());

    int32_t start = ubrk_preceding(iter, position + 1);
    if (start == UBRK_DONE) {
      start = 0;
    }

    int32_t end = ubrk_following(iter, position);
    if (end == UBRK_DONE) {
      end = m_length;
    }

    int32_t ruleStatus = ubrk_getRuleStatus(iter);
    if (ruleStatus == UBRK_WORD_NONE) {
      return false;
    }

    outStart = start;
    outEnd = end;
    return true;
  }

  for (const auto &[start, end] : m_fallbackBoundaries) {
    if (position < start) {
      break;
    }
    if (position < end) {
      outStart = start;
      outEnd = end;
      return true;
    }
  }
  return false;
}

bool IsAlphanumeric(UChar32 codePoint, TextBackend backend) noexcept {
  if (backend == TextBackend::Auto && IsIcuAvailable()) {
    return u_isalnum(codePoint) != 0;
  }
  // The CRT classification is locale-dependent and only supports BMP code points.
  return codePoint >= 0 && codePoint <= 0xFFFF && std::iswalnum(static_cast<wint_t>(codePoint)) != 0;
}

UChar32 GetCodePointAt(const wchar_t *str, int32_t length, int32_t pos) noexcept {
  if (!str || length <= 0 || pos < 0 || pos >= length) {
    return 0;
  }
  UChar32 cp;
  U16_GET(str, 0, pos, length, cp);
  return cp;
}

int32_t MoveToPreviousCodePoint(const wchar_t *str, int32_t pos) noexcept {
  if (!str || pos <= 0) {
    return 0;
  }
  U16_BACK_1(str, 0, pos);
  return pos;
}

int32_t MoveToNextCodePoint(const wchar_t *str, int32_t length, int32_t pos) noexcept {
  if (!str || length <= 0 || pos >= length) {
    return length;
  }
  U16_FWD_1(str, pos, length);
  return pos;
}

} // namespace Microsoft::ReactNative::IcuUtils
