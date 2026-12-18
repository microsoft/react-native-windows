
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#pragma once

#include <dwrite.h>
#include <winrt/base.h>
#include <cmath>

namespace Microsoft::ReactNative {

winrt::com_ptr<::IDWriteFactory> DWriteFactory() noexcept;

inline float GetLineBaseline(
    IDWriteTextLayout &layout,
    UINT32 textLength,
    const wchar_t *familyName,
    float lineHeight,
    float pointScaleFactor) noexcept {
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

  // Yoga floors the node origin. Subtract the two floored origins relative to a pixel-aligned center
  // instead of flooring their difference, which loses a pixel for odd or fractional line heights.
  const float top = pointScaleFactor > 0
      ? (std::ceil(lineHeight * pointScaleFactor / 2) - std::ceil(fontHeight * pointScaleFactor / 2)) / pointScaleFactor
      : (lineHeight - fontHeight) / 2;
  return metrics.ascent * scale + top;
}

} // namespace Microsoft::ReactNative
