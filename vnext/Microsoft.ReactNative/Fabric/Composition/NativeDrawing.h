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

  // Throws when the device can't be created: the graphics device is lost or being reset (display change,
  // remote session, driver reset). Use TryGraphicsDevice or TryCreateDrawingSurface from noexcept code.
  winrt::Microsoft::UI::Composition::CompositionGraphicsDevice GraphicsDevice() {
    std::scoped_lock lock(m_deviceMutex);
    if (!m_device) {
      auto d3dDevice = CreateD3DDevice();
      auto d2dDevice = CreateD2DDevice(d3dDevice);
      winrt::Microsoft::UI::Composition::CompositionGraphicsDevice device{nullptr};
      winrt::check_hresult(
          m_compositor.as<winrt::Microsoft::UI::Composition::ICompositorInterop>()->CreateGraphicsDevice(
              d2dDevice.get(), &device));
      m_d3dDevice = std::move(d3dDevice);
      m_device = std::move(device);
    }
    return m_device;
  }

  // Null when the graphics device can't be created; the next call tries again.
  winrt::Microsoft::UI::Composition::CompositionGraphicsDevice TryGraphicsDevice() noexcept {
    try {
      return GraphicsDevice();
    } catch (winrt::hresult_error const &) {
      return nullptr;
    }
  }

  // Null when the graphics device is lost. Callers skip drawing and create the surface again on their
  // next update. If the failure was a removed device, it is replaced and creation is tried once more.
  winrt::Microsoft::UI::Composition::CompositionDrawingSurface TryCreateDrawingSurface(
      winrt::Windows::Foundation::Size size,
      winrt::Windows::Graphics::DirectX::DirectXPixelFormat format,
      winrt::Windows::Graphics::DirectX::DirectXAlphaMode alphaMode) noexcept {
    for (int attempt = 0; attempt < 2; ++attempt) {
      try {
        return GraphicsDevice().CreateDrawingSurface(
            size,
            static_cast<winrt::Microsoft::Graphics::DirectX::DirectXPixelFormat>(format),
            static_cast<winrt::Microsoft::Graphics::DirectX::DirectXAlphaMode>(alphaMode));
      } catch (winrt::hresult_error const &) {
        if (attempt > 0 || !ReplaceRemovedDevice()) {
          break;
        }
      }
    }
    return nullptr;
  }

  // A removed D3D device (driver reset, adapter change) never works again, so creating surfaces on it would
  // keep failing after the adapter is back. If the current device was removed and a new one can be created,
  // switch to it and return true. The existing graphics device is pointed at the new D2D device, so surfaces
  // created before the loss can be drawn to again. Their old content is gone, and nothing here redraws them.
  bool ReplaceRemovedDevice() noexcept {
    std::scoped_lock lock(m_deviceMutex);
    if (!m_d3dDevice || SUCCEEDED(m_d3dDevice->GetDeviceRemovedReason())) {
      return false;
    }

    try {
      // Build the replacements before touching the members: creation fails while the adapter is still gone.
      auto d3dDevice = CreateD3DDevice();
      auto d2dDevice = CreateD2DDevice(d3dDevice);

      if (m_device) {
        auto graphicsDeviceInterop =
            m_device.try_as<winrt::Microsoft::UI::Composition::ICompositionGraphicsDeviceInterop>();
        if (!graphicsDeviceInterop || FAILED(graphicsDeviceInterop->SetRenderingDevice(d2dDevice.get()))) {
          // Can't move the existing graphics device over; make a new one on next use instead.
          m_device = nullptr;
          m_d3dDevice = nullptr;
          return true;
        }
      }

      m_d3dDevice = std::move(d3dDevice);
      return true;
    } catch (winrt::hresult_error const &) {
      return false;
    }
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

  static winrt::com_ptr<ID3D11Device> CreateD3DDevice() {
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
    return d3dDevice;
  }

  winrt::com_ptr<ID2D1Device> CreateD2DDevice(const winrt::com_ptr<ID3D11Device> &d3dDevice) {
    winrt::com_ptr<ID2D1Device> d2dDevice;
    winrt::check_hresult(D2DFactory()->CreateDevice(d3dDevice.as<IDXGIDevice>().get(), d2dDevice.put()));
    return d2dDevice;
  }

  winrt::Microsoft::UI::Composition::Compositor m_compositor;
  std::once_flag m_factoryOnce;
  std::mutex m_deviceMutex;
  winrt::com_ptr<ID2D1Factory1> m_factory;
  winrt::com_ptr<ID3D11Device> m_d3dDevice;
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
  // Null when the graphics device is lost; see NativeDrawingResources::TryCreateDrawingSurface.
  auto surface = GetDrawingResources(compositor)->TryCreateDrawingSurface(size, format, alphaMode);
  if (!surface) {
    return nullptr;
  }
  return compositor.CreateSurfaceBrush(surface);
}

} // namespace Microsoft::ReactNative::Composition
