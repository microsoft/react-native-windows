// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#include "pch.h"

#include "../Microsoft.ReactNative/Fabric/DWriteHelpers.h"

namespace ReactNativeIntegrationTests {

namespace {

winrt::com_ptr<IDWriteFactory> CreateFactory() {
  winrt::com_ptr<IDWriteFactory> factory;
  winrt::check_hresult(DWriteCreateFactory(
      DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), reinterpret_cast<IUnknown **>(factory.put())));
  return factory;
}

winrt::com_ptr<IDWriteTextFormat> CreateFormat(IDWriteFactory &factory, const wchar_t *family, float size) {
  winrt::com_ptr<IDWriteTextFormat> format;
  winrt::check_hresult(factory.CreateTextFormat(
      family,
      nullptr,
      DWRITE_FONT_WEIGHT_REGULAR,
      DWRITE_FONT_STYLE_NORMAL,
      DWRITE_FONT_STRETCH_NORMAL,
      size,
      L"",
      format.put()));
  return format;
}

} // namespace

TEST_CLASS (DWriteHelpersTests) {
  TEST_METHOD(ExplicitLineHeightKeepsTheNaturalTextLineCentered) {
    auto factory = CreateFactory();
    for (float size : {12.0f, 14.0f, 16.0f}) {
      auto format = CreateFormat(*factory, L"Segoe UI", size);
      winrt::com_ptr<IDWriteTextLayout> layout;
      winrt::check_hresult(factory->CreateTextLayout(L"Save", 4, format.get(), 200, 64, layout.put()));
      DWRITE_LINE_METRICS natural{};
      UINT32 count{};
      winrt::check_hresult(layout->GetLineMetrics(&natural, 1, &count));
      for (float rowHeight : {60.0f, 61.0f, 64.0f}) {
        for (float scale : {1.0f, 1.25f, 1.5f, 2.0f}) {
          const auto centered = std::floor((rowHeight - natural.height) * scale / 2) / scale + natural.baseline;
          for (float height : {16.0f, 20.0f, 20.5f, 21.0f, 22.0f, 23.75f, 24.0f, 40.0f}) {
            if (height < natural.height) {
              continue;
            }
            const float origin = std::floor((rowHeight - height) * scale / 2) / scale;
            const auto remainder =
                Microsoft::ReactNative::GetCenteredLineOriginRemainderPx(rowHeight / 2, origin, height, scale);
            const float baseline =
                Microsoft::ReactNative::GetLineBaseline(*layout, 4, L"Segoe UI", height, scale, remainder);
            TestCheck(std::abs(origin + baseline - centered) < 0.001f);
          }
        }
      }
    }
  }

  TEST_METHOD(NonCenteredLineIgnoresParentCenter) {
    TestCheck(Microsoft::ReactNative::GetCenteredLineOriginRemainderPx(30.5f, 0, 20, 1) == 0);
    TestCheck(Microsoft::ReactNative::GetCenteredLineOriginRemainderPx(30.5f, 21, 20, 1) == 0);
  }

  TEST_METHOD(MixedFontSizesKeepTheSameBaselineInEitherOrder) {
    auto factory = CreateFactory();
    for (float firstSize : {14.0f, 30.0f}) {
      auto format = CreateFormat(*factory, L"Segoe UI", firstSize);
      winrt::com_ptr<IDWriteTextLayout> layout;
      winrt::check_hresult(factory->CreateTextLayout(L"\u00c9g\u00c9g", 4, format.get(), 200, 40, layout.put()));
      winrt::check_hresult(layout->SetFontSize(firstSize == 14 ? 30.0f : 14.0f, {2, 2}));
      const float baseline = Microsoft::ReactNative::GetLineBaseline(*layout, 4, L"Segoe UI", 40, 1);
      TestCheck(baseline == 32);
      winrt::check_hresult(layout->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM, 40, baseline));
      DWRITE_OVERHANG_METRICS overhang{};
      winrt::check_hresult(layout->GetOverhangMetrics(&overhang));
      TestCheck(overhang.top <= 0);
    }
  }

  TEST_METHOD(CompressedLineRetainsRoomForDescenders) {
    auto factory = CreateFactory();
    auto format = CreateFormat(*factory, L"Segoe UI", 20);
    winrt::com_ptr<IDWriteTextLayout> layout;
    winrt::check_hresult(factory->CreateTextLayout(L"Project", 7, format.get(), 200, 20, layout.put()));
    const auto baseline = Microsoft::ReactNative::GetLineBaseline(*layout, 7, L"Segoe UI", 20, 1);
    winrt::check_hresult(layout->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM, 20, baseline));
    DWRITE_OVERHANG_METRICS overhang{};
    winrt::check_hresult(layout->GetOverhangMetrics(&overhang));
    TestCheck(overhang.bottom < 1.0f);
  }

  TEST_METHOD(ExtraLeadingIsSplitEvenlyBetweenLines) {
    auto factory = CreateFactory();
    auto format = CreateFormat(*factory, L"Consolas", 14);
    winrt::com_ptr<IDWriteTextLayout> layout;
    winrt::check_hresult(factory->CreateTextLayout(L"Ag\nAg", 5, format.get(), 200, 80, layout.put()));
    const auto baseline = Microsoft::ReactNative::GetLineBaseline(*layout, 5, L"Consolas", 20, 1);
    const auto expanded = Microsoft::ReactNative::GetLineBaseline(*layout, 5, L"Consolas", 40, 1);
    TestCheck(std::abs(expanded - baseline - 10) < 0.001f);
    winrt::check_hresult(layout->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM, 40, expanded));
    DWRITE_LINE_METRICS lines[2]{};
    UINT32 count{};
    winrt::check_hresult(layout->GetLineMetrics(lines, 2, &count));
    TestCheck(count == 2);
    TestCheck(lines[0].height == 40 && lines[1].height == 40);
    TestCheck(lines[0].baseline == lines[1].baseline);
  }
};

} // namespace ReactNativeIntegrationTests
