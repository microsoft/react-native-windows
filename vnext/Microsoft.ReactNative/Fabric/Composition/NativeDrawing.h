// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#pragma once

#include <Microsoft.ReactNative.Composition.interop.h>
#include <NativeSurfaceDraw.h>
#include <winrt/Microsoft.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <memory>
#include <mutex>
#include <vector>

namespace Microsoft::ReactNative::Composition {

struct NativeDrawingResources {
  explicit NativeDrawingResources(const winrt::Microsoft::UI::Composition::Compositor &compositor) noexcept
      : m_compositor(compositor) {}

  winrt::com_ptr<ID2D1Factory1> D2DFactory() noexcept {
    std::call_once(m_factoryOnce, [this] {
      winrt::check_hresult(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, m_factory.put()));
    });
    return m_factory;
  }

  winrt::Microsoft::UI::Composition::CompositionGraphicsDevice GraphicsDevice() noexcept {
    std::call_once(m_deviceOnce, [this] {
      constexpr D3D_FEATURE_LEVEL levels[] = {
          D3D_FEATURE_LEVEL_11_1,
          D3D_FEATURE_LEVEL_11_0,
          D3D_FEATURE_LEVEL_10_1,
          D3D_FEATURE_LEVEL_10_0,
          D3D_FEATURE_LEVEL_9_3,
          D3D_FEATURE_LEVEL_9_2,
          D3D_FEATURE_LEVEL_9_1};
      winrt::com_ptr<ID3D11Device> d3dDevice;
      winrt::check_hresult(D3D11CreateDevice(
          nullptr,
          D3D_DRIVER_TYPE_HARDWARE,
          nullptr,
          D3D11_CREATE_DEVICE_BGRA_SUPPORT,
          levels,
          ARRAYSIZE(levels),
          D3D11_SDK_VERSION,
          d3dDevice.put(),
          nullptr,
          nullptr));
      winrt::com_ptr<ID2D1Device> d2dDevice;
      winrt::check_hresult(D2DFactory()->CreateDevice(d3dDevice.as<IDXGIDevice>().get(), d2dDevice.put()));
      winrt::check_hresult(
          m_compositor.as<winrt::Microsoft::UI::Composition::ICompositorInterop>()->CreateGraphicsDevice(
              d2dDevice.get(), &m_device));
    });
    return m_device;
  }

  winrt::Windows::Foundation::IInspectable GraphicsInterop() noexcept {
    return winrt::make<FactoryInterop>(D2DFactory());
  }

  const winrt::Microsoft::UI::Composition::Compositor &Compositor() const noexcept {
    return m_compositor;
  }

 private:
  struct FactoryInterop
      : winrt::implements<FactoryInterop, winrt::Windows::Foundation::IInspectable, IGraphicsInterop> {
    explicit FactoryInterop(const winrt::com_ptr<ID2D1Factory1> &factory) noexcept : m_factory(factory) {}
    void D2DFactory(ID2D1Factory1 **factory) noexcept override {
      m_factory.copy_to(factory);
    }
    winrt::com_ptr<ID2D1Factory1> m_factory;
  };

  winrt::Microsoft::UI::Composition::Compositor m_compositor;
  std::once_flag m_factoryOnce;
  std::once_flag m_deviceOnce;
  winrt::com_ptr<ID2D1Factory1> m_factory;
  winrt::Microsoft::UI::Composition::CompositionGraphicsDevice m_device{nullptr};
};

// React instance settings own the resources. The registry lets a visual
// resolve that same device without retaining settings or extending its lifetime.
inline std::shared_ptr<NativeDrawingResources> GetDrawingResources(
    const winrt::Microsoft::UI::Composition::Compositor &compositor) noexcept {
  static std::mutex mutex;
  static std::vector<std::weak_ptr<NativeDrawingResources>> registry;
  std::scoped_lock lock(mutex);
  for (auto it = registry.begin(); it != registry.end();) {
    if (auto resource = it->lock()) {
      if (resource->Compositor() == compositor) {
        return resource;
      }
      ++it;
    } else {
      it = registry.erase(it);
    }
  }
  auto resource = std::make_shared<NativeDrawingResources>(compositor);
  registry.emplace_back(resource);
  return resource;
}

inline winrt::Microsoft::UI::Composition::CompositionSurfaceBrush CreateDrawingSurfaceBrush(
    const winrt::Microsoft::UI::Composition::Compositor &compositor,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Graphics::DirectX::DirectXPixelFormat format,
    winrt::Windows::Graphics::DirectX::DirectXAlphaMode alphaMode) noexcept {
  auto device = GetDrawingResources(compositor)->GraphicsDevice();
  return compositor.CreateSurfaceBrush(device.CreateDrawingSurface(
      size,
      static_cast<winrt::Microsoft::Graphics::DirectX::DirectXPixelFormat>(format),
      static_cast<winrt::Microsoft::Graphics::DirectX::DirectXAlphaMode>(alphaMode)));
}

} // namespace Microsoft::ReactNative::Composition
