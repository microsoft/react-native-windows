// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#pragma once

#include <yoga/Yoga.h>
#include <cmath>

namespace Microsoft::ReactNative {

inline float GetCenteredLineOriginRemainderPx(YGNodeRef paragraph, float pointScaleFactor) noexcept {
  const auto parent = YGNodeGetOwner(paragraph);
  const auto positionType = YGNodeStyleGetPositionType(paragraph);
  if (!parent || pointScaleFactor <= 0 || positionType == YGPositionTypeAbsolute ||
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

  // Yoga's style getters return the specified edge, not the resolved shorthand.
  const auto verticalStyle = [paragraph](auto getter, YGEdge edge) {
    auto value = getter(paragraph, edge);
    if (value.unit == YGUnitUndefined) {
      value = getter(paragraph, YGEdgeVertical);
    }
    return value.unit == YGUnitUndefined ? getter(paragraph, YGEdgeAll) : value;
  };
  if (verticalStyle(YGNodeStyleGetMargin, YGEdgeTop).unit == YGUnitAuto ||
      verticalStyle(YGNodeStyleGetMargin, YGEdgeBottom).unit == YGUnitAuto) {
    return 0;
  }

  const auto inset = [parent](YGEdge edge) {
    return YGNodeLayoutGetPadding(parent, edge) + YGNodeLayoutGetBorder(parent, edge);
  };
  const float topInset = inset(YGEdgeTop);
  const float innerHeight = YGNodeLayoutGetRawHeight(parent) - topInset - inset(YGEdgeBottom);
  float offset = 0;
  if (positionType == YGPositionTypeRelative) {
    // Relative top takes precedence over bottom; percentages use the parent's inner height.
    const auto top = verticalStyle(YGNodeStyleGetPosition, YGEdgeTop);
    const bool useTop = top.unit != YGUnitUndefined && top.unit != YGUnitAuto;
    const auto position = useTop ? top : verticalStyle(YGNodeStyleGetPosition, YGEdgeBottom);
    if (position.unit == YGUnitPoint) {
      offset = position.value;
    } else if (position.unit == YGUnitPercent) {
      offset = position.value * 0.01f * innerHeight;
    }
    if (!useTop) {
      offset = -offset;
    }
    // In a reversed column Yoga positions the bottom edge first, then derives the top.
    if (direction == YGFlexDirectionColumnReverse) {
      offset = -offset;
    }
  }

  // Yoga centers the entire margin box before rounding. Raw paragraph height already includes both insets.
  const float topMargin = YGNodeLayoutGetMargin(paragraph, YGEdgeTop);
  const float bottomMargin = YGNodeLayoutGetMargin(paragraph, YGEdgeBottom);
  const float freeSpace = innerHeight - YGNodeLayoutGetRawHeight(paragraph) - topMargin - bottomMargin;
  const float topPx = (topInset + topMargin + offset + freeSpace / 2) * pointScaleFactor;
  const float mountedTopPx = std::round(YGNodeLayoutGetTop(paragraph) * pointScaleFactor);
  return std::floor(topPx) == mountedTopPx ? topPx - mountedTopPx : 0;
}

} // namespace Microsoft::ReactNative
