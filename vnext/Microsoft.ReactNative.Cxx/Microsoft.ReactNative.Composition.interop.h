#pragma once

#include <d2d1_1.h>
#include <d3d11.h>
#include <d3d11_4.h>
#include <winrt/Microsoft.ReactNative.Composition.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>

namespace Microsoft::ReactNative::Composition {

struct __declspec(uuid("4742F122-3EE0-48AA-9EA9-44A00147B55F")) IGraphicsInterop : IUnknown {
  virtual void D2DFactory(ID2D1Factory1 **outD2DFactory) noexcept = 0;
};

winrt::com_ptr<IGraphicsInterop> GetGraphicsInterop(
    winrt::Microsoft::ReactNative::IReactPropertyBag const &context) noexcept;

}
