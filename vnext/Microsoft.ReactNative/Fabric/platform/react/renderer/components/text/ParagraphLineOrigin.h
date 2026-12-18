// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#pragma once

#include <yoga/Yoga.h>
#include <cmath>

namespace Microsoft::ReactNative {

inline float GetCenteredLineOriginRemainderPx(YGNodeRef paragraph, float pointScaleFactor) noexcept {
  const auto parent = YGNodeGetOwner(paragraph);
  if (!parent || pointScaleFactor <= 0 || YGNodeStyleGetPositionType(paragraph) == YGPositionTypeAbsolute ||
      YGNodeStyleGetFlexWrap(parent) != YGWrapNoWrap) {
    return 0;
  }

  const auto direction = YGNodeStyleGetFlexDirection(parent);
  if (direction == YGFlexDirectionRow || direction == YGFlexDirectionRowReverse) {
    const auto align = YGNodeStyleGetAlignSelf(paragraph);
    if ((align == YGAlignAuto ? YGNodeStyleGetAlignItems(parent) : align) != YGAlignCenter) {
      return 0;
    }
  } else if (YGNodeStyleGetJustifyContent(parent) != YGJustifyCenter || YGNodeGetChildCount(parent) != 1) {
    // A column centers its children as a group, not each individual child.
    return 0;
  }

  // Yoga centers the entire margin box before rounding. Raw paragraph height already includes both insets.
  const auto inset = [&](YGEdge edge) {
    return YGNodeLayoutGetPadding(parent, edge) + YGNodeLayoutGetBorder(parent, edge) +
        YGNodeLayoutGetMargin(paragraph, edge);
  };
  const float topPx = (YGNodeLayoutGetRawHeight(parent) - YGNodeLayoutGetRawHeight(paragraph) + inset(YGEdgeTop) -
                       inset(YGEdgeBottom)) *
      pointScaleFactor / 2;
  const float mountedTopPx = std::round(YGNodeLayoutGetTop(paragraph) * pointScaleFactor);
  return std::floor(topPx) == mountedTopPx ? topPx - mountedTopPx : 0;
}

} // namespace Microsoft::ReactNative
