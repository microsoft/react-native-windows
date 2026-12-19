
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#pragma once

#include <dwrite.h>
#include <winrt/base.h>
#include <algorithm>
#include <cmath>
#include <string>

namespace Microsoft::ReactNative {

winrt::com_ptr<::IDWriteFactory> DWriteFactory() noexcept;

inline float GetLineBaseline(
    IDWriteTextLayout &layout,
    UINT32 textLength,
    float lineHeight,
    float pointScaleFactor,
    float originRemainderPx = 0) noexcept {
  const float fallback = lineHeight * 0.8f;
  IDWriteTextFormat &format = layout;
  winrt::com_ptr<IDWriteFontCollection> collection;
  if (!textLength || FAILED(format.GetFontCollection(collection.put()))) {
    return fallback;
  }

  // Uniform spacing shares a baseline across runs. Reserve enough space on both sides for every font.
  float ascent = 0;
  float descent = 0;
  std::wstring familyName;
  for (UINT32 position = 0; position < textLength;) {
    DWRITE_TEXT_RANGE range{};
    UINT32 end = textLength;
    const auto includeRange = [&](HRESULT hr) {
      if (FAILED(hr)) {
        return false;
      }
      end = std::min(end, range.startPosition + range.length);
      return end > position;
    };
    float size{};
    DWRITE_FONT_WEIGHT weight{};
    DWRITE_FONT_STYLE style{};
    UINT32 nameLength{};
    if (!includeRange(layout.GetFontSize(position, &size, &range)) ||
        !includeRange(layout.GetFontWeight(position, &weight, &range)) ||
        !includeRange(layout.GetFontStyle(position, &style, &range)) ||
        !includeRange(layout.GetFontFamilyNameLength(position, &nameLength, &range))) {
      return fallback;
    }

    familyName.resize(nameLength + 1);
    winrt::com_ptr<IDWriteFontFamily> family;
    winrt::com_ptr<IDWriteFont> font;
    UINT32 index{};
    BOOL found{};
    if (FAILED(layout.GetFontFamilyName(position, familyName.data(), nameLength + 1)) ||
        FAILED(collection->FindFamilyName(familyName.c_str(), &index, &found)) || !found ||
        FAILED(collection->GetFontFamily(index, family.put())) ||
        FAILED(family->GetFirstMatchingFont(weight, format.GetFontStretch(), style, font.put()))) {
      return fallback;
    }

    DWRITE_FONT_METRICS metrics{};
    font->GetMetrics(&metrics);
    const float scale = size / metrics.designUnitsPerEm;
    ascent = std::max(ascent, metrics.ascent * scale);
    descent = std::max(descent, metrics.descent * scale);
    position = end;
  }

  const float fontHeight = ascent + descent;
  if (lineHeight < fontHeight) {
    // A compressed line cannot fit the font box. Don't move its descenders further into the clip.
    return fallback;
  }

  // Round the natural text origin only once, including the fraction lost at the top of the line.
  const float halfLeading = (lineHeight - fontHeight) / 2;
  const float top = pointScaleFactor > 0
      ? std::floor(halfLeading * pointScaleFactor + originRemainderPx) / pointScaleFactor
      : halfLeading;
  return ascent + top;
}

} // namespace Microsoft::ReactNative
