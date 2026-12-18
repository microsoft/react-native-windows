
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#pragma once

#include <dwrite.h>
#include <winrt/base.h>
#include <cmath>

namespace Microsoft::ReactNative {

winrt::com_ptr<::IDWriteFactory> DWriteFactory() noexcept;

inline float
GetCenteredLineOriginRemainderPx(float centerY, float contentTop, float lineHeight, float pointScaleFactor) noexcept {
  // Recover the fraction Yoga discarded only if the mounted line is at the centered origin.
  const float centeredTopPx = (centerY - lineHeight / 2) * pointScaleFactor;
  const float mountedTopPx = std::round(contentTop * pointScaleFactor);
  return std::floor(centeredTopPx) == mountedTopPx ? centeredTopPx - mountedTopPx : 0;
}

inline float GetLineBaseline(
    IDWriteTextLayout &layout,
    UINT32 textLength,
    const wchar_t *familyName,
    float lineHeight,
    float pointScaleFactor,
    float originRemainderPx = 0) noexcept {
  const float fallback = lineHeight * 0.8f;
  // Uniform line spacing has one baseline for all runs. Don't let the first run move a larger one into the clip.
  DWRITE_TEXT_RANGE range{};
  float size{};
  DWRITE_FONT_WEIGHT weight{};
  DWRITE_FONT_STYLE style{};
  UINT32 nameLength{};
  if (FAILED(layout.GetFontSize(0, &size, &range)) || range.length < textLength ||
      FAILED(layout.GetFontWeight(0, &weight, &range)) || range.length < textLength ||
      FAILED(layout.GetFontStyle(0, &style, &range)) || range.length < textLength ||
      FAILED(layout.GetFontFamilyNameLength(0, &nameLength, &range)) || range.length < textLength) {
    return fallback;
  }

  IDWriteTextFormat &format = layout;
  winrt::com_ptr<IDWriteFontCollection> collection;
  winrt::com_ptr<IDWriteFontFamily> family;
  winrt::com_ptr<IDWriteFont> font;
  UINT32 index{};
  BOOL found{};
  if (FAILED(format.GetFontCollection(collection.put())) ||
      FAILED(collection->FindFamilyName(familyName, &index, &found)) || !found ||
      FAILED(collection->GetFontFamily(index, family.put())) ||
      FAILED(family->GetFirstMatchingFont(weight, format.GetFontStretch(), style, font.put()))) {
    // Preserve the previous behavior when DirectWrite has to substitute an unknown family.
    return fallback;
  }

  DWRITE_FONT_METRICS metrics{};
  font->GetMetrics(&metrics);
  const float scale = size / metrics.designUnitsPerEm;
  const float fontHeight = (metrics.ascent + metrics.descent) * scale;
  if (lineHeight < fontHeight) {
    // A compressed line cannot fit the font box. Don't move its descenders further into the clip.
    return fallback;
  }

  // Round the natural text origin only once, including the fraction lost at the top of the line.
  const float halfLeading = (lineHeight - fontHeight) / 2;
  const float top = pointScaleFactor > 0
      ? std::floor(halfLeading * pointScaleFactor + originRemainderPx) / pointScaleFactor
      : halfLeading;
  return metrics.ascent * scale + top;
}

} // namespace Microsoft::ReactNative
