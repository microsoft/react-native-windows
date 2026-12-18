
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#pragma once

#include <dwrite.h>
#include <winrt/base.h>
#include <cmath>

namespace Microsoft::ReactNative {

winrt::com_ptr<::IDWriteFactory> DWriteFactory() noexcept;

inline float GetLineBaseline(
    IDWriteTextFormat &format,
    const wchar_t *familyName,
    float lineHeight,
    float pointScaleFactor) noexcept {
  const float fallback = lineHeight * 0.8f;
  winrt::com_ptr<IDWriteFontCollection> collection;
  winrt::com_ptr<IDWriteFontFamily> family;
  winrt::com_ptr<IDWriteFont> font;
  UINT32 index{};
  BOOL found{};
  if (FAILED(format.GetFontCollection(collection.put())) ||
      FAILED(collection->FindFamilyName(familyName, &index, &found)) || !found ||
      FAILED(collection->GetFontFamily(index, family.put())) ||
      FAILED(family->GetFirstMatchingFont(
          format.GetFontWeight(), format.GetFontStretch(), format.GetFontStyle(), font.put()))) {
    // Preserve the previous behavior when DirectWrite has to substitute an unknown family.
    return fallback;
  }

  DWRITE_FONT_METRICS metrics{};
  font->GetMetrics(&metrics);
  const float scale = format.GetFontSize() / metrics.designUnitsPerEm;
  const float halfLeading = (lineHeight - (metrics.ascent + metrics.descent) * scale) / 2;
  if (halfLeading < 0) {
    // A compressed line cannot fit the font box. Don't move its descenders further into the clip.
    return fallback;
  }

  // Match Yoga's rounding of the top of a centered text node, in physical pixels.
  const float top = pointScaleFactor > 0 ? std::floor(halfLeading * pointScaleFactor) / pointScaleFactor : halfLeading;
  return metrics.ascent * scale + top;
}

} // namespace Microsoft::ReactNative
