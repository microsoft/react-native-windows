// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#include "ParagraphLayout.h"
#include "../Microsoft.ReactNative/Fabric/platform/react/renderer/components/text/ParagraphLineOrigin.h"

namespace ReactNativeIntegrationTests {

ParagraphLayout::ParagraphLayout(float scale)
    : m_config(YGConfigNew()),
      m_root(YGNodeNewWithConfig(m_config)),
      m_row(YGNodeNewWithConfig(m_config)),
      m_text(YGNodeNewWithConfig(m_config)) {
  YGConfigSetPointScaleFactor(m_config, scale);
  YGNodeInsertChild(m_root, m_row, 0);
  YGNodeInsertChild(m_row, m_text, 0);
  YGNodeStyleSetFlexDirection(m_row, YGFlexDirectionRow);
  YGNodeStyleSetAlignItems(m_row, YGAlignCenter);
  YGNodeStyleSetJustifyContent(m_row, YGJustifyCenter);
  YGNodeSetNodeType(m_text, YGNodeTypeText);
  YGNodeStyleSetWidth(m_text, 100);
}

ParagraphLayout::~ParagraphLayout() {
  YGNodeFreeRecursive(m_root);
  YGConfigFree(m_config);
}

void ParagraphLayout::SetDirection(YGFlexDirection direction) {
  YGNodeStyleSetFlexDirection(m_row, direction);
}

void ParagraphLayout::SetAlignSelf(YGAlign alignment) {
  YGNodeStyleSetAlignSelf(m_text, alignment);
}

void ParagraphLayout::SetPositionType(YGPositionType type) {
  YGNodeStyleSetPositionType(m_text, type);
}

void ParagraphLayout::SetPosition(YGEdge edge, float value) {
  YGNodeStyleSetPosition(m_text, edge, value);
}

void ParagraphLayout::SetPositionPercent(YGEdge edge, float value) {
  YGNodeStyleSetPositionPercent(m_text, edge, value);
}

void ParagraphLayout::SetMarginAuto(YGEdge edge) {
  YGNodeStyleSetMarginAuto(m_text, edge);
}

void ParagraphLayout::SetMargin(YGEdge edge, float value) {
  YGNodeStyleSetMargin(m_text, edge, value);
}

void ParagraphLayout::SetPadding(YGEdge edge, float value) {
  YGNodeStyleSetPadding(m_text, edge, value);
}

void ParagraphLayout::SetRowPadding(YGEdge edge, float value) {
  YGNodeStyleSetPadding(m_row, edge, value);
}

float ParagraphLayout::Layout(float rowHeight, float textHeight) {
  YGNodeStyleSetHeight(m_row, rowHeight);
  YGNodeStyleSetHeight(m_text, textHeight);
  YGNodeCalculateLayout(m_root, 200, 120, YGDirectionLTR);
  return Microsoft::ReactNative::GetCenteredLineOriginRemainderPx(m_text, YGConfigGetPointScaleFactor(m_config));
}

float ParagraphLayout::TextTop() const {
  return YGNodeLayoutGetTop(m_text);
}

float ParagraphLayout::RowHeight() const {
  return YGNodeLayoutGetHeight(m_row);
}

} // namespace ReactNativeIntegrationTests
