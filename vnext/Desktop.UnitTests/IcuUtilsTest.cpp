// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#include <CppUnitTest.h>
#include <Utils/IcuUtils.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace Microsoft::ReactNative::IcuUtils;

namespace Microsoft::React::Test {

namespace {

// Exercise the same contract with automatic ICU selection and real WinRT segmentation.
constexpr TextBackend Backends[]{TextBackend::Auto, TextBackend::Fallback};

void LogBackend(TextBackend backend) {
  Logger::WriteMessage(IsIcuAvailable() ? "IsIcuAvailable() == true" : "IsIcuAvailable() == false");
  Logger::WriteMessage(backend == TextBackend::Auto ? "TextBackend::Auto" : "TextBackend::Fallback");
}

bool SplitsSurrogatePair(const wchar_t *text, int32_t length, int32_t boundary) {
  return boundary > 0 && boundary < length && text[boundary - 1] >= 0xD800 && text[boundary - 1] <= 0xDBFF &&
      text[boundary] >= 0xDC00 && text[boundary] <= 0xDFFF;
}

} // namespace

TEST_CLASS (IcuUtilsTest) {
 public:
  TEST_METHOD(WordBoundaries) {
    constexpr wchar_t text[] = L"Hello world 123!";
    constexpr int32_t length = _countof(text) - 1;
    for (auto backend : Backends) {
      LogBackend(backend);
      WordBreakIterator iterator{text, length, backend};
      Assert::IsTrue(iterator.IsValid());

      // Check every character, including token edges, to catch off-by-one lookups.
      for (int32_t position = 0; position < length; ++position) {
        int32_t start = -1;
        int32_t end = -1;
        const bool found = iterator.GetWordBoundaries(position, start, end);
        if (position == 5 || position == 11 || position == 15) {
          Assert::IsFalse(found);
        } else {
          Assert::IsTrue(found);
          const int32_t expectedStart = position < 5 ? 0 : position < 11 ? 6 : 12;
          const int32_t expectedEnd = position < 5 ? 5 : position < 11 ? 11 : 15;
          Assert::AreEqual(expectedStart, start);
          Assert::AreEqual(expectedEnd, end);
        }
      }
    }
  }

  TEST_METHOD(InvalidInput) {
    for (auto backend : Backends) {
      LogBackend(backend);
      WordBreakIterator nullText{nullptr, 1, backend};
      WordBreakIterator emptyText{L"", 0, backend};
      WordBreakIterator negativeLength{L"a", -1, backend};
      Assert::IsFalse(nullText.IsValid());
      Assert::IsFalse(emptyText.IsValid());
      Assert::IsFalse(negativeLength.IsValid());

      int32_t start = -1;
      int32_t end = -1;
      Assert::IsFalse(nullText.GetWordBoundaries(0, start, end));
      Assert::IsFalse(emptyText.GetWordBoundaries(0, start, end));
      Assert::IsFalse(negativeLength.GetWordBoundaries(0, start, end));
      WordBreakIterator iterator{L"a", 1, backend};
      Assert::IsTrue(iterator.IsValid());
      Assert::IsFalse(iterator.GetWordBoundaries(-1, start, end));
      Assert::IsFalse(iterator.GetWordBoundaries(1, start, end));
    }
  }

  TEST_METHOD(NonLatinAndSurrogates) {
    constexpr wchar_t text[] = L"\u041F\u0440\u0438\u0432\u0435\u0442 \u4E16\u754C, \U0001D400!";
    constexpr int32_t length = _countof(text) - 1;
    for (auto backend : Backends) {
      LogBackend(backend);
      WordBreakIterator iterator{text, length, backend};
      Assert::IsTrue(iterator.IsValid());
      int32_t foundCount = 0;
      // Segmentation varies by OS; only UTF-16 range integrity is invariant.
      for (int32_t position = 0; position < length; ++position) {
        int32_t start = -1;
        int32_t end = -1;
        if (iterator.GetWordBoundaries(position, start, end)) {
          ++foundCount;
          Assert::IsTrue(start >= 0 && start <= position);
          Assert::IsTrue(end > position && end <= length);
          Assert::IsFalse(SplitsSurrogatePair(text, length, start));
          Assert::IsFalse(SplitsSurrogatePair(text, length, end));
        }
      }
      Assert::IsTrue(foundCount > 0);
    }
  }

  TEST_METHOD(Classification) {
    for (auto backend : Backends) {
      LogBackend(backend);
      // ASCII classification is independent of the CRT locale and ICU availability.
      for (auto character : {L'A', L'Z', L'a', L'z', L'0', L'9'}) {
        Assert::IsTrue(IsAlphanumeric(character, backend));
      }
      for (auto character : {L' ', L'!', L'-'}) {
        Assert::IsFalse(IsAlphanumeric(character, backend));
      }
      if (backend == TextBackend::Fallback) {
        Assert::IsFalse(IsAlphanumeric(0x1D400, backend));
      }
    }
  }
};

} // namespace Microsoft::React::Test
