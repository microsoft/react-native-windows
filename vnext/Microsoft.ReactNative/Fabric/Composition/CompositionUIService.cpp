// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#include "pch.h"
#include "CompositionUIService.h"
#include "Composition.CompositionUIService.g.cpp"
#include <CompositionSwitcher.Experimental.interop.h>
#include <Fabric/FabricUIManagerModule.h>
#include <QuirkSettings.h>
#include "CompositionContextHelper.h"

#include <ReactPropertyBag.h>

namespace winrt::Microsoft::ReactNative::Composition::implementation {

static const ReactPropertyId<Experimental::ICompositionContext> &CompositionContextPropertyId() noexcept {
  static const ReactPropertyId<Experimental::ICompositionContext> prop{
      L"ReactNative.Composition", L"CompositionContext"};
  return prop;
}

void CompositionUIService::SetCompositor(
    const winrt::Microsoft::ReactNative::ReactInstanceSettings &settings,
    const winrt::Microsoft::UI::Composition::Compositor &compositor) noexcept {
  ReactPropertyBag properties(settings.Properties());
  properties.Set(
      CompositionContextPropertyId(),
      winrt::Microsoft::ReactNative::Composition::Experimental::MicrosoftCompositionContextHelper::CreateContext(
          compositor));
}

winrt::Microsoft::UI::Composition::Compositor CompositionUIService::GetCompositor(
    const IReactPropertyBag &properties) noexcept {
  return winrt::Microsoft::ReactNative::Composition::Experimental::MicrosoftCompositionContextHelper::InnerCompositor(
      GetCompositionContext(properties));
}

Experimental::ICompositionContext CompositionUIService::GetCompositionContext(
    const IReactPropertyBag &properties) noexcept {
  return ReactPropertyBag(properties).Get(CompositionContextPropertyId());
}

winrt::Microsoft::ReactNative::ComponentView CompositionUIService::ComponentFromReactTag(
    const winrt::Microsoft::ReactNative::IReactContext &context,
    int64_t reactTag) noexcept {
  if (std::shared_ptr<::Microsoft::ReactNative::FabricUIManager> fabricuiManager =
          ::Microsoft::ReactNative::FabricUIManager::FromProperties(ReactPropertyBag(context.Properties()))) {
    return fabricuiManager->GetViewRegistry().findComponentViewWithTag(static_cast<facebook::react::Tag>(reactTag));
  }

  return nullptr;
}

winrt::Microsoft::UI::Composition::CompositionGraphicsDevice CompositionUIService::GetCompositionGraphicsDevice(
    const IReactPropertyBag &properties) noexcept {
  auto context = GetCompositionContext(properties);
  auto compositor = context.try_as<::Microsoft::ReactNative::Composition::IMicrosoftCompositionCompositor>();
  return compositor ? compositor->CompositionGraphicsDevice() : nullptr;
}

} // namespace winrt::Microsoft::ReactNative::Composition::implementation

namespace Microsoft::ReactNative::Composition {

winrt::com_ptr<IGraphicsInterop> GetGraphicsInterop(
    winrt::Microsoft::ReactNative::IReactPropertyBag const &properties) noexcept {
  return winrt::Microsoft::ReactNative::Composition::implementation::CompositionUIService::GetCompositionContext(
             properties)
      .as<IGraphicsInterop>();
}

} // namespace Microsoft::ReactNative::Composition
