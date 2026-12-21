// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#pragma once

#include <d2d1_1.h>
#include <winrt/Microsoft.UI.Composition.h>
#include <winrt/Microsoft.UI.Composition.interop.h>

namespace Microsoft::ReactNative::Composition {

// EndDraw must be paired with a successful BeginDraw, even when the caller
// exits early. A failed BeginDraw (e.g. during device loss) has no target.
// A null surface or brush (the drawing surface couldn't be created because the
// graphics device was lost) also has no target.
class NativeSurfaceDraw {
 public:
  NativeSurfaceDraw(
      const winrt::Microsoft::UI::Composition::CompositionDrawingSurface &surface,
      float scaleFactor,
      POINT *offset) noexcept {
    if (!surface) {
      return;
    }
    m_surface = surface.as<winrt::Microsoft::UI::Composition::ICompositionDrawingSurfaceInterop>();
    if (SUCCEEDED(m_surface->BeginDraw(nullptr, __uuidof(ID2D1DeviceContext), m_target.put_void(), offset))) {
      m_target->SetDpi(scaleFactor * 96.0f, scaleFactor * 96.0f);
    }
  }

  NativeSurfaceDraw(
      const winrt::Microsoft::UI::Composition::CompositionSurfaceBrush &brush,
      float scaleFactor,
      POINT *offset) noexcept
      : NativeSurfaceDraw(
            brush ? brush.Surface().try_as<winrt::Microsoft::UI::Composition::CompositionDrawingSurface>() : nullptr,
            scaleFactor,
            offset) {}

  NativeSurfaceDraw(const NativeSurfaceDraw &) = delete;
  NativeSurfaceDraw &operator=(const NativeSurfaceDraw &) = delete;

  ~NativeSurfaceDraw() noexcept {
    if (m_target) {
      m_target = nullptr;
      m_surface->EndDraw();
    }
  }

  ID2D1DeviceContext *GetRenderTarget() const noexcept {
    return m_target.get();
  }

  operator ID2D1DeviceContext *() const noexcept {
    return GetRenderTarget();
  }

  bool IsValid() const noexcept {
    return m_target != nullptr;
  }

 private:
  winrt::com_ptr<winrt::Microsoft::UI::Composition::ICompositionDrawingSurfaceInterop> m_surface;
  winrt::com_ptr<ID2D1DeviceContext> m_target;
};

} // namespace Microsoft::ReactNative::Composition
