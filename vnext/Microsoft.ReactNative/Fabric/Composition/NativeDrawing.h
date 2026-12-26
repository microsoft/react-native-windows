// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#pragma once

#include <Microsoft.ReactNative.Composition.interop.h>
#include <NativeSurfaceDraw.h>
#include <d3d11_4.h>
#include <winrt/Microsoft.Graphics.DirectX.h>
#include <winrt/Microsoft.UI.Dispatching.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <memory>
#include <mutex>
#include <vector>

namespace Microsoft::ReactNative::Composition {

struct NativeDrawingResources : std::enable_shared_from_this<NativeDrawingResources> {
  explicit NativeDrawingResources(const winrt::Microsoft::UI::Composition::Compositor &compositor) noexcept
      : m_compositor(compositor) {
    try {
      m_dispatcherQueue = compositor.DispatcherQueue();
    } catch (...) {
    }
  }

  ~NativeDrawingResources() noexcept {
    StopWatchingForDeviceRemoved();
    if (m_deviceRemovedWait) {
      CloseThreadpoolWait(m_deviceRemovedWait);
    }
  }

  NativeDrawingResources(const NativeDrawingResources &) = delete;
  NativeDrawingResources &operator=(const NativeDrawingResources &) = delete;

  winrt::com_ptr<ID2D1Factory1> D2DFactory() noexcept {
    std::call_once(m_factoryOnce, [this] {
      winrt::check_hresult(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, m_factory.put()));
    });
    return m_factory;
  }

  winrt::Microsoft::UI::Composition::CompositionGraphicsDevice GraphicsDevice() noexcept {
    winrt::Microsoft::UI::Composition::CompositionGraphicsDevice device{nullptr};
    winrt::com_ptr<ID3D11Device> newD3DDevice;
    winrt::com_ptr<ID2D1Device> newD2DDevice;
    {
      std::scoped_lock lock(m_deviceMutex);
      if (!m_device) {
        m_d3dDevice = CreateD3DDevice();
        winrt::check_hresult(
            m_compositor.as<winrt::Microsoft::UI::Composition::ICompositorInterop>()->CreateGraphicsDevice(
                CreateD2DDevice(m_d3dDevice).get(), &m_device));
        WatchForDeviceRemoved();
      } else if (!m_recovering && FAILED(m_d3dDevice->GetDeviceRemovedReason())) {
        // The D3D device was lost (GPU reset/TDR, driver update, adapter change). Give the existing
        // CompositionGraphicsDevice a new rendering device so it can keep creating surfaces, rather than
        // throwing DXGI_ERROR_DEVICE_REMOVED from every CreateDrawingSurface call.
        try {
          newD3DDevice = CreateD3DDevice();
          newD2DDevice = CreateD2DDevice(newD3DDevice);
          m_recovering = true;
        } catch (...) {
          // The GPU may still be resetting; try again on the next call.
        }
      }
      device = m_device;
    }

    if (newD2DDevice) {
      // SetRenderingDevice synchronously raises CompositionGraphicsDevice::RenderingDeviceReplaced, whose handlers
      // (including app code, since the device is exposed publicly) may call back into GraphicsDevice(). So it is
      // called without holding the lock; m_recovering makes any nested or concurrent call just return the device.
      bool replaced = false;
      try {
        replaced = SUCCEEDED(
            device.as<winrt::Microsoft::UI::Composition::ICompositionGraphicsDeviceInterop>()->SetRenderingDevice(
                newD2DDevice.get()));
      } catch (...) {
      }

      std::scoped_lock lock(m_deviceMutex);
      if (replaced) {
        m_d3dDevice = std::move(newD3DDevice);
        WatchForDeviceRemoved();
      }
      m_recovering = false;
    }
    return device;
  }

  winrt::Windows::Foundation::IInspectable GraphicsInterop() noexcept {
    return winrt::make<FactoryInterop>(D2DFactory());
  }

  const winrt::Microsoft::UI::Composition::Compositor &Compositor() const noexcept {
    return m_compositor;
  }

 private:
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

  // Recover as soon as the device is removed, rather than waiting for the next surface to be created,
  // so that visible content gets redrawn. Best effort: if any of this fails, recovery still happens
  // lazily in GraphicsDevice(). Must be called with m_deviceMutex held.
  void WatchForDeviceRemoved() noexcept {
    StopWatchingForDeviceRemoved();
    if (!m_dispatcherQueue) {
      return;
    }
    auto device4 = m_d3dDevice.try_as<ID3D11Device4>();
    if (!device4) {
      return;
    }
    if (!m_deviceRemovedWait) {
      m_deviceRemovedWait = CreateThreadpoolWait(&NativeDrawingResources::OnDeviceRemoved, this, nullptr);
      if (!m_deviceRemovedWait) {
        return;
      }
    }
    winrt::handle event{CreateEventW(nullptr, FALSE, FALSE, nullptr)};
    if (!event) {
      return;
    }
    DWORD cookie = 0;
    if (FAILED(device4->RegisterDeviceRemovedEvent(event.get(), &cookie))) {
      return;
    }
    m_deviceRemovedEvent = std::move(event);
    m_deviceRemovedCookie = cookie;
    m_watchedDevice = std::move(device4);
    SetThreadpoolWait(m_deviceRemovedWait, m_deviceRemovedEvent.get(), nullptr);
  }

  void StopWatchingForDeviceRemoved() noexcept {
    if (!m_watchedDevice) {
      return;
    }
    SetThreadpoolWait(m_deviceRemovedWait, nullptr, nullptr);
    // Waits for an in-flight OnDeviceRemoved; the callback never takes m_deviceMutex so this cannot deadlock.
    WaitForThreadpoolWaitCallbacks(m_deviceRemovedWait, TRUE);
    m_watchedDevice->UnregisterDeviceRemoved(m_deviceRemovedCookie);
    m_watchedDevice = nullptr;
    m_deviceRemovedEvent.close();
    m_deviceRemovedCookie = 0;
  }

  static void CALLBACK OnDeviceRemoved(PTP_CALLBACK_INSTANCE, PVOID context, PTP_WAIT, TP_WAIT_RESULT) noexcept {
    auto self = static_cast<NativeDrawingResources *>(context);
    // Recover on the compositor's thread; GraphicsDevice() does the actual work.
    try {
      self->m_dispatcherQueue.TryEnqueue([weakThis = self->weak_from_this()]() noexcept {
        if (auto strongThis = weakThis.lock()) {
          strongThis->RecoverFromDeviceRemoved(0);
        }
      });
    } catch (...) {
    }
  }

  // Runs on the compositor's thread. If the GPU is still resetting, device creation can fail, so retry a few
  // times so that content is redrawn even if nothing else calls GraphicsDevice() in the meantime.
  void RecoverFromDeviceRemoved(uint32_t attempt) noexcept {
    constexpr uint32_t maxRetries = 10;
    m_recoveryRetryTimer = nullptr;
    GraphicsDevice();

    bool stillRemoved = false;
    {
      std::scoped_lock lock(m_deviceMutex);
      stillRemoved = !m_recovering && m_d3dDevice && FAILED(m_d3dDevice->GetDeviceRemovedReason());
    }
    if (!stillRemoved || attempt >= maxRetries) {
      return;
    }

    try {
      auto timer = m_dispatcherQueue.CreateTimer();
      timer.Interval(std::chrono::milliseconds(500));
      timer.IsRepeating(false);
      timer.Tick([weakThis = weak_from_this(), attempt](
                     const winrt::Microsoft::UI::Dispatching::DispatcherQueueTimer &,
                     const winrt::Windows::Foundation::IInspectable &) noexcept {
        if (auto strongThis = weakThis.lock()) {
          strongThis->RecoverFromDeviceRemoved(attempt + 1);
        }
      });
      timer.Start();
      m_recoveryRetryTimer = std::move(timer);
    } catch (...) {
    }
  }

  struct FactoryInterop
      : winrt::implements<FactoryInterop, winrt::Windows::Foundation::IInspectable, IGraphicsInterop> {
    explicit FactoryInterop(const winrt::com_ptr<ID2D1Factory1> &factory) noexcept : m_factory(factory) {}
    void D2DFactory(ID2D1Factory1 **factory) noexcept override {
      m_factory.copy_to(factory);
    }
    winrt::com_ptr<ID2D1Factory1> m_factory;
  };

  winrt::Microsoft::UI::Composition::Compositor m_compositor;
  winrt::Microsoft::UI::Dispatching::DispatcherQueue m_dispatcherQueue{nullptr};
  std::once_flag m_factoryOnce;
  std::mutex m_deviceMutex;
  winrt::com_ptr<ID2D1Factory1> m_factory;
  winrt::com_ptr<ID3D11Device> m_d3dDevice;
  bool m_recovering{false};
  winrt::Microsoft::UI::Composition::CompositionGraphicsDevice m_device{nullptr};
  PTP_WAIT m_deviceRemovedWait{nullptr};
  winrt::handle m_deviceRemovedEvent;
  winrt::com_ptr<ID3D11Device4> m_watchedDevice;
  DWORD m_deviceRemovedCookie{0};
  // Only accessed on the compositor's thread.
  winrt::Microsoft::UI::Dispatching::DispatcherQueueTimer m_recoveryRetryTimer{nullptr};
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
