// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#pragma once

#include <winrt/Microsoft.ReactNative.Composition.Input.h>
#include <winrt/Microsoft.UI.Composition.h>
#include <functional>
#include <memory>
#include <utility>

namespace Microsoft::ReactNative::Composition {

namespace num = winrt::Windows::Foundation::Numerics;

enum class ControlAnimation { None, ScrollBar, ScrollBarThumbHorizontal, ScrollBarThumbVertical, SwitchThumb };
void SetControlAnimation(const winrt::Microsoft::UI::Composition::Visual &visual, ControlAnimation animation);

// Keep the shape and its geometry in sync: composition doesn't automatically
// resize a shape when its containing ShapeVisual is resized.
template <typename ShapeVisual>
struct RoundedRectangle {
  using SpriteShape = decltype(std::declval<ShapeVisual>().Compositor().CreateSpriteShape());
  using BrushType = decltype(std::declval<SpriteShape>().FillBrush());
  ShapeVisual visual{nullptr};

  RoundedRectangle() = default;
  explicit RoundedRectangle(const ShapeVisual &shapeVisual)
      : visual(shapeVisual),
        m_geometry(visual.Compositor().CreateRoundedRectangleGeometry()),
        m_shape(visual.Compositor().CreateSpriteShape(m_geometry)) {
    visual.Shapes().Append(m_shape);
  }

  void Size(num::float2 size) {
    m_size = size;
    visual.Size(size);
    updateGeometry();
  }
  void CornerRadius(num::float2 radius) {
    m_radius = radius;
    updateGeometry();
  }
  void StrokeThickness(float thickness) {
    m_strokeThickness = thickness;
    m_shape.StrokeThickness(thickness);
    updateGeometry();
  }
  void StrokeBrush(const BrushType &brush) {
    m_shape.StrokeBrush(brush);
  }
  void Brush(const BrushType &brush) {
    m_shape.FillBrush(brush);
  }

 private:
  void updateGeometry() {
    m_geometry.Size({m_size.x - 2 * m_strokeThickness, m_size.y - 2 * m_strokeThickness});
    m_geometry.CornerRadius({m_radius.x - m_strokeThickness, m_radius.y - m_strokeThickness});
    m_geometry.Offset({m_strokeThickness, m_strokeThickness});
  }

  decltype(std::declval<ShapeVisual>().Compositor().CreateRoundedRectangleGeometry()) m_geometry{nullptr};
  SpriteShape m_shape{nullptr};
  num::float2 m_size{};
  num::float2 m_radius{};
  float m_strokeThickness{};
};

using RoundedRectangleVisual = RoundedRectangle<winrt::Microsoft::UI::Composition::ShapeVisual>;

template <typename SpriteVisual, typename BrushType>
struct ActivityVisualT {
  virtual ~ActivityVisualT() = default;
  virtual SpriteVisual Visual() const noexcept = 0;
  virtual void Brush(const BrushType &brush) noexcept = 0;
  virtual void Size(float radius) noexcept = 0;
  virtual void StartAnimation() noexcept = 0;
  virtual void StopAnimation() noexcept = 0;
};

using ActivityVisual = ActivityVisualT<
    winrt::Microsoft::UI::Composition::SpriteVisual,
    winrt::Microsoft::UI::Composition::CompositionBrush>;
std::shared_ptr<ActivityVisual> CreateActivityVisual(const winrt::Microsoft::UI::Composition::Compositor &compositor);

enum class ScrollEvent { PositionChanged, BeginDrag, EndDrag, MomentumBegin, MomentumEnd };
enum class SnapAlignment { Near, Center, Far };
using ScrollCallback = std::function<void(ScrollEvent, num::float2)>;

template <typename SpriteVisual>
struct ScrollVisualT {
  virtual ~ScrollVisualT() = default;
  virtual SpriteVisual Visual() const noexcept = 0;
  virtual SpriteVisual ContentVisual() const noexcept = 0;
  virtual void Size(const num::float2 &size) noexcept = 0;
  virtual void ContentSize(const num::float2 &size) noexcept = 0;
  virtual void ScrollEnabled(bool enabled) noexcept = 0;
  virtual bool Horizontal() const noexcept = 0;
  virtual void Horizontal(bool horizontal) noexcept = 0;
  virtual void OnPointerPressed(
      const winrt::Microsoft::ReactNative::Composition::Input::PointerRoutedEventArgs &args) noexcept = 0;
  virtual void SetDecelerationRate(const num::float3 &rate) noexcept = 0;
  virtual void SetMaximumZoomScale(float scale) const noexcept = 0;
  virtual void SetMinimumZoomScale(float scale) noexcept = 0;
  virtual void SetSnapPoints(
      bool start,
      bool end,
      const winrt::Windows::Foundation::Collections::IVectorView<float> &offsets) noexcept = 0;
  virtual void PagingEnabled(bool enabled) noexcept = 0;
  virtual void SnapToInterval(float interval) noexcept = 0;
  virtual void SnapToAlignment(SnapAlignment alignment) noexcept = 0;
  virtual num::float3 ScrollPosition() const noexcept = 0;
  virtual void ScrollBy(const num::float3 &offset, bool animate) noexcept = 0;
  virtual void TryUpdatePosition(const num::float3 &position, bool animate) noexcept = 0;
};

using ScrollVisual = ScrollVisualT<winrt::Microsoft::UI::Composition::SpriteVisual>;
std::shared_ptr<ScrollVisual> CreateScrollVisual(
    const winrt::Microsoft::UI::Composition::Compositor &compositor,
    ScrollCallback callback);

} // namespace Microsoft::ReactNative::Composition
