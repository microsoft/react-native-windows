// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#pragma once

#include <yoga/YGEnums.h>

struct YGConfig;
struct YGNode;

namespace ReactNativeIntegrationTests {

class ParagraphLayout {
 public:
  explicit ParagraphLayout(float scale);
  ~ParagraphLayout();
  ParagraphLayout(const ParagraphLayout &) = delete;
  ParagraphLayout &operator=(const ParagraphLayout &) = delete;

  void SetDirection(YGFlexDirection direction);
  void SetAlignSelf(YGAlign alignment);
  void SetPositionType(YGPositionType type);
  void SetPosition(YGEdge edge, float value);
  void SetPositionPercent(YGEdge edge, float value);
  void SetMarginAuto(YGEdge edge);
  void SetMargin(YGEdge edge, float value);
  void SetPadding(YGEdge edge, float value);
  void SetRowPadding(YGEdge edge, float value);
  float Layout(float rowHeight, float textHeight);
  float TextTop() const;
  float RowHeight() const;

 private:
  YGConfig *m_config;
  YGNode *m_root;
  YGNode *m_row;
  YGNode *m_text;
};

} // namespace ReactNativeIntegrationTests
