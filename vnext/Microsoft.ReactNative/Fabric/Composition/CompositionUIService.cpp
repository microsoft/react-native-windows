// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#include "pch.h"
#include "CompositionUIService.h"
#include "Composition.CompositionUIService.g.cpp"
#include <Fabric/FabricUIManagerModule.h>
#include "NativeDrawing.h"

#include <ReactPropertyBag.h>

namespace winrt::Microsoft::ReactNative::Composition::implementation {

namespace {
using DrawingResources = std::shared_ptr<::Microsoft::ReactNative::Composition::NativeDrawingResources>;

const ReactPropertyId<ReactNonAbiValue<DrawingResources>> &DrawingResourcesPropertyId() noexcept {
  static const ReactPropertyId<ReactNonAbiValue<DrawingResources>> prop{
      L"ReactNative.Composition", L"DrawingResources"};
  return prop;
}
} // namespace

void CompositionUIService::SetCompositor(
    const winrt::Microsoft::ReactNative::ReactInstanceSettings &settings,
    const winrt::Microsoft::UI::Composition::Compositor &compositor) noexcept {
  ReactPropertyBag properties(settings.Properties());
  if (compositor) {
    properties.Set(
        DrawingResourcesPropertyId(), ::Microsoft::ReactNative::Composition::GetDrawingResources(compositor));
  } else {
    properties.Remove(DrawingResourcesPropertyId());
  }
}

winrt::Microsoft::UI::Composition::Compositor CompositionUIService::GetCompositor(
    const IReactPropertyBag &properties) noexcept {
  auto resources = ReactPropertyBag(properties).Get(DrawingResourcesPropertyId());
  return resources ? resources.Value()->Compositor() : nullptr;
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
  auto resources = ReactPropertyBag(properties).Get(DrawingResourcesPropertyId());
  // Null when the graphics device can't be created (lost or being reset).
  return resources ? resources.Value()->TryGraphicsDevice() : nullptr;
}

winrt::Windows::Foundation::IInspectable CompositionUIService::GetGraphicsInterop(
    winrt::Microsoft::ReactNative::IReactPropertyBag const &properties) noexcept {
  auto resources = ReactPropertyBag(properties).Get(DrawingResourcesPropertyId());
  return resources ? resources.Value()->GraphicsInterop() : nullptr;
}

} // namespace winrt::Microsoft::ReactNative::Composition::implementation
