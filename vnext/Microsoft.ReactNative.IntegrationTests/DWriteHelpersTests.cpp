// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#include "pch.h"

#include <limits>
#include "../Microsoft.ReactNative/Fabric/DWriteHelpers.h"
#include "ParagraphLayout.h"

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
      for (float scale : {1.0f, 1.25f, 1.5f, 2.0f}) {
        ParagraphLayout tree{scale};
        for (float rowHeight : {60.0f, 61.0f, 61.5f, 64.0f}) {
          tree.Layout(rowHeight, natural.height);
          const auto centered = tree.TextTop() + natural.baseline;
          for (float height : {16.0f, 20.0f, 20.5f, 21.0f, 22.0f, 23.75f, 24.0f, 40.0f}) {
            if (height < natural.height) {
              continue;
            }
            const auto remainder = tree.Layout(rowHeight, height);
            const float baseline = Microsoft::ReactNative::GetLineBaseline(*layout, 4, height, scale, remainder);
            TestCheck(std::abs(tree.TextTop() + baseline - centered) < 0.001f);
          }
        }
      }
    }
  }

  TEST_METHOD(LayoutOnlyRowKeepsUnroundedCenterAndAsymmetricPadding) {
    ParagraphLayout tree{1.5f};
    tree.SetDirection(YGFlexDirectionColumn);
    tree.SetPadding(YGEdgeTop, 3);
    tree.SetPadding(YGEdgeBottom, 1);
    const auto remainder = tree.Layout(61, 24);
    TestCheck(std::abs(tree.RowHeight() * 1.5f - 92) < 0.001f);
    TestCheck(std::abs(remainder - 0.75f) < 0.001f);
    const auto top = tree.TextTop();
    TestCheck(std::abs(tree.Layout(60.5f, 24) - 0.375f) < 0.001f);
    TestCheck(tree.TextTop() == top);
  }

  TEST_METHOD(ParentResizeDoesNotMoveTopAlignedOrAbsoluteText) {
    ParagraphLayout tree{1};
    tree.SetAlignSelf(YGAlignFlexStart);
    TestCheck(tree.Layout(20, 20) == 0);
    TestCheck(tree.Layout(21, 20) == 0);
    tree.SetAlignSelf(YGAlignAuto);
    tree.SetPositionType(YGPositionTypeAbsolute);
    tree.SetPosition(YGEdgeTop, 20);
    TestCheck(tree.Layout(61, 21) == 0);
    TestCheck(tree.Layout(62, 21) == 0);
  }

  TEST_METHOD(VerticalAutoMarginsOverrideCenteringOnResize) {
    for (auto direction : {YGFlexDirectionRow, YGFlexDirectionColumn}) {
      for (auto edge : {YGEdgeBottom, YGEdgeVertical, YGEdgeAll}) {
        ParagraphLayout tree{1};
        tree.SetDirection(direction);
        tree.SetMarginAuto(edge);
        tree.SetMargin(YGEdgeTop, 0);
        TestCheck(tree.Layout(20, 20) == 0);
        const float top = tree.TextTop();
        TestCheck(tree.Layout(21, 20) == 0);
        TestCheck(tree.TextTop() == top);

        tree.SetMargin(YGEdgeBottom, 0);
        TestCheck(tree.Layout(21, 20) == 0.5f);
        tree.SetMarginAuto(YGEdgeTop);
        TestCheck(tree.Layout(21, 20) == 0);
      }
    }
  }

  TEST_METHOD(RelativeOffsetsAreAppliedBeforeRounding) {
    ParagraphLayout tree{1};
    tree.SetPosition(YGEdgeTop, 0.5f);
    TestCheck(tree.Layout(61, 20) == 0);
    TestCheck(tree.Layout(61, 21) == 0.5f);

    tree.SetPosition(YGEdgeTop, std::numeric_limits<float>::quiet_NaN());
    tree.SetPosition(YGEdgeBottom, 0.5f);
    TestCheck(tree.Layout(61, 21) == 0.5f);

    tree.SetDirection(YGFlexDirectionColumnReverse);
    tree.SetPosition(YGEdgeTop, 0.25f);
    TestCheck(tree.Layout(61, 21) == 0.75f);

    tree.SetDirection(YGFlexDirectionRow);
    tree.SetRowPadding(YGEdgeVertical, 5);
    tree.SetPositionPercent(YGEdgeTop, 5);
    TestCheck(tree.Layout(60, 20) == 0.5f);
    tree.SetPositionType(YGPositionTypeStatic);
    TestCheck(tree.Layout(60, 20) == 0);
  }

  TEST_METHOD(MixedFontSizesKeepTheSameBaselineInEitherOrder) {
    auto factory = CreateFactory();
    auto large = CreateFormat(*factory, L"Segoe UI", 30);
    winrt::com_ptr<IDWriteTextLayout> reference;
    winrt::check_hresult(factory->CreateTextLayout(L"\u00c9g", 2, large.get(), 200, 40, reference.put()));
    const auto expected = Microsoft::ReactNative::GetLineBaseline(*reference, 2, 40, 1);
    for (float firstSize : {14.0f, 30.0f}) {
      auto format = CreateFormat(*factory, L"Segoe UI", firstSize);
      winrt::com_ptr<IDWriteTextLayout> layout;
      winrt::check_hresult(factory->CreateTextLayout(L"\u00c9g\u00c9g", 4, format.get(), 200, 40, layout.put()));
      winrt::check_hresult(layout->SetFontSize(firstSize == 14 ? 30.0f : 14.0f, {2, 2}));
      const float baseline = Microsoft::ReactNative::GetLineBaseline(*layout, 4, 40, 1);
      TestCheck(std::abs(baseline - expected) < 0.001f);
      winrt::check_hresult(layout->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM, 40, baseline));
      DWRITE_OVERHANG_METRICS overhang{};
      winrt::check_hresult(layout->GetOverhangMetrics(&overhang));
      TestCheck(overhang.top <= 0);
    }
  }

  TEST_METHOD(HighlightingASpanKeepsTheLineCentered) {
    auto factory = CreateFactory();
    auto format = CreateFormat(*factory, L"Segoe UI", 14);
    winrt::com_ptr<IDWriteTextLayout> layout;
    winrt::check_hresult(factory->CreateTextLayout(L"Hello world", 11, format.get(), 200, 28, layout.put()));
    const auto plain = Microsoft::ReactNative::GetLineBaseline(*layout, 11, 28, 1);
    winrt::check_hresult(layout->SetFontWeight(DWRITE_FONT_WEIGHT_BOLD, {6, 5}));
    const auto highlighted = Microsoft::ReactNative::GetLineBaseline(*layout, 11, 28, 1);
    TestCheck(std::abs(highlighted - plain) < 0.001f);
  }

  TEST_METHOD(CompressedLineRetainsRoomForDescenders) {
    auto factory = CreateFactory();
    auto format = CreateFormat(*factory, L"Segoe UI", 20);
    winrt::com_ptr<IDWriteTextLayout> layout;
    winrt::check_hresult(factory->CreateTextLayout(L"Project", 7, format.get(), 200, 20, layout.put()));
    const auto baseline = Microsoft::ReactNative::GetLineBaseline(*layout, 7, 20, 1);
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
    const auto baseline = Microsoft::ReactNative::GetLineBaseline(*layout, 5, 20, 1);
    const auto expanded = Microsoft::ReactNative::GetLineBaseline(*layout, 5, 40, 1);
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
