
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#pragma once

#include "CompositionViewComponentView.h"

#include <cmath>
#include <limits>
#include <vector>

#include <Fabric/AbiState.h>
#include <Fabric/AbiViewProps.h>
#include <Fabric/Composition/ReactNativeIsland.h>
#include <Fabric/FabricUIManagerModule.h>
#include <Utils/KeyboardUtils.h>
#include <Utils/ValueUtils.h>
#include <atlcomcli.h>
#include <winrt/Microsoft.ReactNative.Composition.Experimental.h>
#include <winrt/Microsoft.UI.Input.h>
#include "CompositionContextHelper.h"
#include "CompositionDynamicAutomationProvider.h"
#include "CompositionHelpers.h"
#include "RootComponentView.h"
#include "SelectionItemAutomationEvent.h"
#include "Theme.h"
#include "TooltipService.h"
#include "UiaHelpers.h"
#include "d2d1helper.h"

#include "Composition.ComponentView.g.cpp"
#include "Composition.ViewComponentView.g.cpp"

namespace winrt::Microsoft::ReactNative::Composition::implementation {

using ::Microsoft::ReactNative::Composition::InsertVisualAt;
using ::Microsoft::ReactNative::Composition::SetClippingPath;

constexpr float FOCUS_VISUAL_WIDTH = 2.0f;
constexpr float FOCUS_VISUAL_RADIUS = 3.0f;

// m_outerVisual
//   |
//   ----- m_visual - Can be a custom visual depending on Component type
//            |
//            ----- m_backgroundVisual <-- Background / clip  (ComponentViewFeatures::Background)
//            ----- Border Visuals x N (BorderPrimitive attached to m_visual) (ComponentViewFeatures::NativeBorder)
//            ----- Outline Visuals x N(BorderPrimitive) (ComponentViewFeatures::NativeBorder)
//            ----- <children> (default: directly in m_visual after border visuals)
//            ----- m_childrenContainer (created on demand when overflow:hidden, children moved here)
//   ------Focus Visual Container (created when hosting focus visuals)
//           |
//           |------Inner Focus Visual
//                     |
//                     ------ Border Visuals x N (BorderPrimitive)
//           |------Outer Focus Visual
//                     |
//                     ------ Border Visuals x N (BorderPrimitive)

ComponentView::ComponentView(
    const comp::Compositor &compositor,
    facebook::react::Tag tag,
    winrt::Microsoft::ReactNative::ReactContext const &reactContext,
    ComponentViewFeatures flags,
    winrt::Microsoft::ReactNative::Composition::ReactCompositionViewComponentBuilder *builder)
    : base_type(tag, reactContext, builder), m_compositor(compositor), m_flags(flags) {
  m_outerVisual = compositor.CreateSpriteVisual();
}

ComponentView::~ComponentView() {
  if (m_tooltipTracked) {
    TooltipService::GetCurrent(m_reactContext.Properties())->StopTracking(*this);
    m_tooltipTracked = false;
  }
}

facebook::react::Tag ComponentView::Tag() const noexcept {
  return m_tag;
}

facebook::react::Props::Shared ComponentView::props() noexcept {
  return viewProps();
}

void ComponentView::onThemeChanged() noexcept {
  if (m_backgroundVisual)
    m_backgroundVisual.Brush(theme()->Brush(*viewProps()->backgroundColor));

  redrawBorderPrimitives();

  if ((m_flags & ComponentViewFeatures::ShadowProps) == ComponentViewFeatures::ShadowProps) {
    applyShadowProps(*viewProps());
  }

  base_type::onThemeChanged();

  if (m_themeChangedEvent) {
    m_themeChangedEvent(*this, *this);
  }
}

void ComponentView::redrawBorderPrimitives() noexcept {
  if (m_borderPrimitive) {
    m_borderPrimitive->onThemeChanged(
        m_layoutMetrics, BorderPrimitive::resolveAndAlignBorderMetrics(m_layoutMetrics, *viewProps()));
  }
  if (m_outlinePrimitive) {
    m_outlinePrimitive->onThemeChanged(outlineLayoutMetrics(), outlineBorderMetrics());
  }
  if (m_componentHostingFocusVisual) {
    if (m_componentHostingFocusVisual->m_focusPrimitive->m_focusInnerPrimitive) {
      auto innerFocusMetrics = focusLayoutMetrics(true /*inner*/);
      m_componentHostingFocusVisual->m_focusPrimitive->m_focusInnerPrimitive->onThemeChanged(
          innerFocusMetrics, focusBorderMetrics(true /*inner*/, innerFocusMetrics));
    }
    if (m_componentHostingFocusVisual->m_focusPrimitive->m_focusOuterPrimitive) {
      auto outerFocusMetrics = focusLayoutMetrics(true /*inner*/);
      m_componentHostingFocusVisual->m_focusPrimitive->m_focusOuterPrimitive->onThemeChanged(
          outerFocusMetrics, focusBorderMetrics(false /*inner*/, outerFocusMetrics));
    }
  }
}

winrt::event_token ComponentView::ThemeChanged(
    winrt::Windows::Foundation::EventHandler<winrt::IInspectable> const &handler) noexcept {
  return m_themeChangedEvent.add(handler);
}
void ComponentView::ThemeChanged(winrt::event_token const &token) noexcept {
  m_themeChangedEvent.remove(token);
}

void ComponentView::Theme(const winrt::Microsoft::ReactNative::Composition::Theme &value) noexcept {
  theme(winrt::get_self<winrt::Microsoft::ReactNative::Composition::implementation::Theme>(value));
}

winrt::Microsoft::ReactNative::Composition::Theme ComponentView::Theme() const noexcept {
  return theme()->get_strong().as<winrt::Microsoft::ReactNative::Composition::Theme>();
}

winrt::Microsoft::ReactNative::Composition::RootComponentView ComponentView::Root() noexcept {
  return *rootComponentView();
}

winrt::Microsoft::UI::Composition::Compositor ComponentView::Compositor() const noexcept {
  return m_compositor;
}

winrt::Microsoft::ReactNative::Composition::Experimental::ICompositionContext ComponentView::CompositionContext()
    const noexcept {
  return Experimental::MicrosoftCompositionContextHelper::CreateContext(m_compositor);
}

void ComponentView::updateProps(
    facebook::react::Props::Shared const &props,
    facebook::react::Props::Shared const &oldProps) noexcept {
  const auto &oldViewProps =
      oldProps ? (*std::static_pointer_cast<const facebook::react::ViewProps>(oldProps)) : (*viewProps());
  const auto &newViewProps = *std::static_pointer_cast<const facebook::react::ViewProps>(props);

  if ((m_flags & ComponentViewFeatures::Background) == ComponentViewFeatures::Background) {
    if (oldViewProps.backgroundColor != newViewProps.backgroundColor) {
      if (facebook::react::isColorMeaningful(newViewProps.backgroundColor)) {
        if (!m_backgroundVisual) {
          m_backgroundVisual = m_compositor.CreateSpriteVisual();
          m_backgroundVisual.RelativeSizeAdjustment({1.0f, 1.0f});
          Visual().as<comp::ContainerVisual>().Children().InsertAtBottom(m_backgroundVisual);
        }
        m_backgroundVisual.Brush(theme()->Brush(*newViewProps.backgroundColor));
        updateClippingPath(m_layoutMetrics, *viewProps());
      } else {
        if (m_backgroundVisual) {
          m_backgroundVisual.Brush(nullptr);
        }
      }
    }
  }

  if (m_borderPrimitive) {
    m_borderPrimitive->updateProps(oldViewProps, newViewProps);
  }

  if (m_outlinePrimitive) {
    if (oldViewProps.outlineOffset != newViewProps.outlineOffset ||
        oldViewProps.outlineWidth != newViewProps.outlineWidth ||
        oldViewProps.borderRadii != newViewProps.borderRadii ||
        oldViewProps.outlineColor != newViewProps.outlineColor ||
        oldViewProps.outlineStyle != newViewProps.outlineStyle) {
      m_outlinePrimitive->markNeedsUpdate();
    }
  }

  if (m_componentHostingFocusVisual) {
    if (!newViewProps.enableFocusRing) {
      m_componentHostingFocusVisual->hostFocusVisual(false, get_strong());
    }

    // We have to check m_componentHostingFocusVisual again, as it can be set to null by above hostFocusVisual call
    if (m_componentHostingFocusVisual) {
      if (m_componentHostingFocusVisual->m_focusPrimitive->m_focusInnerPrimitive) {
        m_componentHostingFocusVisual->m_focusPrimitive->m_focusInnerPrimitive->updateProps(oldViewProps, newViewProps);
      }
      if (m_componentHostingFocusVisual->m_focusPrimitive->m_focusOuterPrimitive) {
        m_componentHostingFocusVisual->m_focusPrimitive->m_focusOuterPrimitive->updateProps(oldViewProps, newViewProps);
      }
    }
  }
  if ((m_flags & ComponentViewFeatures::ShadowProps) == ComponentViewFeatures::ShadowProps) {
    updateShadowProps(oldViewProps, newViewProps);
  }
  if (oldViewProps.tooltip != newViewProps.tooltip) {
    if (!m_tooltipTracked && newViewProps.tooltip && !newViewProps.tooltip->empty()) {
      TooltipService::GetCurrent(m_reactContext.Properties())->StartTracking(*this);
      m_tooltipTracked = true;
    } else if (m_tooltipTracked && !newViewProps.tooltip) {
      TooltipService::GetCurrent(m_reactContext.Properties())->StopTracking(*this);
      m_tooltipTracked = false;
    }
  }

  base_type::updateProps(props, oldProps);
}

void ComponentView::updateLayoutMetrics(
    facebook::react::LayoutMetrics const &layoutMetrics,
    facebook::react::LayoutMetrics const &oldLayoutMetrics) noexcept {
  updateClippingPath(layoutMetrics, *viewProps());

  if ((m_flags & ComponentViewFeatures::NativeBorder) == ComponentViewFeatures::NativeBorder) {
    OuterVisual().Size(
        {layoutMetrics.frame.size.width * layoutMetrics.pointScaleFactor,
         layoutMetrics.frame.size.height * layoutMetrics.pointScaleFactor});
    OuterVisual().Offset({
        layoutMetrics.frame.origin.x * layoutMetrics.pointScaleFactor,
        layoutMetrics.frame.origin.y * layoutMetrics.pointScaleFactor,
        0.0f,
    });
  }

  base_type::updateLayoutMetrics(layoutMetrics, oldLayoutMetrics);

  if (layoutMetrics != oldLayoutMetrics) {
    if (m_borderPrimitive) {
      m_borderPrimitive->markNeedsUpdate();
    }
    if (m_outlinePrimitive) {
      m_outlinePrimitive->markNeedsUpdate();
    }

    if (m_componentHostingFocusVisual) {
      m_componentHostingFocusVisual->updateFocusLayoutMetrics();
    }
  }

  UpdateCenterPropertySet();
}

void ComponentView::updateFocusLayoutMetrics() noexcept {
  facebook::react::RectangleEdges<bool> nudgeEdges;
  auto scaleFactor = m_focusPrimitive->m_focusVisualComponent->m_layoutMetrics.pointScaleFactor;
  if (m_focusPrimitive) {
    auto nudgeEdges = m_focusPrimitive->m_focusVisualComponent->focusNudges();
    if (m_focusPrimitive->m_focusOuterPrimitive) {
      auto outerFocusMetrics = m_focusPrimitive->m_focusVisualComponent->focusLayoutMetrics(false /*inner*/);
      m_focusPrimitive->m_focusOuterPrimitive->RootVisual().Size(
          {outerFocusMetrics.frame.size.width * scaleFactor, outerFocusMetrics.frame.size.height * scaleFactor});
      m_focusPrimitive->m_focusOuterPrimitive->RootVisual().Offset(
          {nudgeEdges.left ? 0 : -(FOCUS_VISUAL_WIDTH * 2 * scaleFactor),
           nudgeEdges.top ? 0 : -(FOCUS_VISUAL_WIDTH * 2 * scaleFactor),
           0.0f});
      m_focusPrimitive->m_focusOuterPrimitive->markNeedsUpdate();
    }

    if (m_focusPrimitive->m_focusInnerPrimitive) {
      auto innerFocusMetrics = m_focusPrimitive->m_focusVisualComponent->focusLayoutMetrics(true /*inner*/);
      m_focusPrimitive->m_focusInnerPrimitive->RootVisual().Size(
          {innerFocusMetrics.frame.size.width * scaleFactor, innerFocusMetrics.frame.size.height * scaleFactor});
      m_focusPrimitive->m_focusInnerPrimitive->RootVisual().Offset(
          {nudgeEdges.left ? (FOCUS_VISUAL_WIDTH * scaleFactor) : (-FOCUS_VISUAL_WIDTH * scaleFactor),
           nudgeEdges.top ? (FOCUS_VISUAL_WIDTH * scaleFactor) : (-FOCUS_VISUAL_WIDTH * scaleFactor),
           0.0f});
      m_focusPrimitive->m_focusInnerPrimitive->markNeedsUpdate();
    }
  }
}

const facebook::react::LayoutMetrics &ComponentView::layoutMetrics() const noexcept {
  return m_layoutMetrics;
}

void ComponentView::FinalizeTransform(
    facebook::react::LayoutMetrics const &layoutMetrics,
    const facebook::react::ViewProps &viewProps) noexcept {
  const auto resolveTransformMatrix = viewProps.resolveTransform(layoutMetrics);
  winrt::Windows::Foundation::Numerics::float4x4 transformMatrix;
  transformMatrix.m11 = resolveTransformMatrix.matrix[0];
  transformMatrix.m12 = resolveTransformMatrix.matrix[1];
  transformMatrix.m13 = resolveTransformMatrix.matrix[2];
  transformMatrix.m14 = resolveTransformMatrix.matrix[3];
  transformMatrix.m21 = resolveTransformMatrix.matrix[4];
  transformMatrix.m22 = resolveTransformMatrix.matrix[5];
  transformMatrix.m23 = resolveTransformMatrix.matrix[6];
  transformMatrix.m24 = resolveTransformMatrix.matrix[7];
  transformMatrix.m31 = resolveTransformMatrix.matrix[8];
  transformMatrix.m32 = resolveTransformMatrix.matrix[9];
  transformMatrix.m33 = resolveTransformMatrix.matrix[10];
  transformMatrix.m34 = resolveTransformMatrix.matrix[11];
  transformMatrix.m41 = resolveTransformMatrix.matrix[12];
  transformMatrix.m42 = resolveTransformMatrix.matrix[13];
  transformMatrix.m43 = resolveTransformMatrix.matrix[14];
  transformMatrix.m44 = resolveTransformMatrix.matrix[15];

  auto centerPointPropSet = EnsureCenterPointPropertySet();
  if (centerPointPropSet) {
    centerPointPropSet.InsertMatrix4x4(L"transform", transformMatrix);
  }
  if (mapsByDepth(transformMatrix) != mapsByDepth(m_drawnTransform)) {
    ++s_depthMappingGeneration;
  }
  m_drawnTransform = transformMatrix;

  EnsureTransformMatrixFacade();
  m_FinalizeTransform = false;
}

void ComponentView::FinalizeUpdates(winrt::Microsoft::ReactNative::ComponentViewUpdateMask updateMask) noexcept {
  if ((m_flags & ComponentViewFeatures::NativeBorder) == ComponentViewFeatures::NativeBorder) {
    auto borderMetrics = BorderPrimitive::resolveAndAlignBorderMetrics(m_layoutMetrics, *viewProps());
    if (!m_borderPrimitive && BorderPrimitive::requiresBorder(borderMetrics, theme())) {
      m_borderPrimitive = std::make_shared<BorderPrimitive>(*this, Visual());
    }

    if (m_borderPrimitive) {
      m_borderPrimitive->finalize(m_layoutMetrics, borderMetrics);
    }

    auto outlineMetrics = outlineBorderMetrics();
    if (!m_outlinePrimitive && BorderPrimitive::requiresBorder(outlineMetrics, theme())) {
      m_outlinePrimitive = std::make_shared<BorderPrimitive>(*this);
      InsertVisualAt(
          Visual(),
          m_outlinePrimitive->RootVisual(),
          (m_backgroundVisual ? 1 : 0) + (m_borderPrimitive ? m_borderPrimitive->numberOfVisuals() : 0));
    }

    if (m_outlinePrimitive) {
      auto offset = pixelRoundAndScaleBorderWidth(viewProps()->outlineWidth, m_layoutMetrics.pointScaleFactor) +
          std::round(viewProps()->outlineOffset * m_layoutMetrics.pointScaleFactor);
      m_outlinePrimitive->RootVisual().Offset({-offset, -offset, 0.0f});
      m_outlinePrimitive->RootVisual().Size({offset * 2, offset * 2});
      m_outlinePrimitive->RootVisual().RelativeSizeAdjustment({1.0f, 1.0f});

      m_outlinePrimitive->finalize(outlineLayoutMetrics(), outlineMetrics);
    }
  }

  if (m_componentHostingFocusVisual) {
    if (m_componentHostingFocusVisual->m_focusPrimitive->m_focusInnerPrimitive) {
      auto innerFocusMetrics = focusLayoutMetrics(true /*inner*/);
      m_componentHostingFocusVisual->m_focusPrimitive->m_focusInnerPrimitive->finalize(
          innerFocusMetrics, focusBorderMetrics(true /*inner*/, innerFocusMetrics));
    }
    if (m_componentHostingFocusVisual->m_focusPrimitive->m_focusOuterPrimitive) {
      auto outerFocusMetrics = focusLayoutMetrics(false /*inner*/);
      m_componentHostingFocusVisual->m_focusPrimitive->m_focusOuterPrimitive->finalize(
          outerFocusMetrics, focusBorderMetrics(false /*inner*/, outerFocusMetrics));
    }
  }

  if (m_FinalizeTransform) {
    FinalizeTransform(m_layoutMetrics, *viewProps());
  }

  base_type::FinalizeUpdates(updateMask);
}

void ComponentView::onLostFocus(
    const winrt::Microsoft::ReactNative::Composition::Input::RoutedEventArgs &args) noexcept {
  if (args.OriginalSource() == Tag()) {
    if (m_eventEmitter)
      m_eventEmitter->onBlur();

    if (m_componentHostingFocusVisual) {
      auto s = get_strong();

      m_componentHostingFocusVisual->hostFocusVisual(false, get_strong());
    }
    if (UiaClientsAreListening()) {
      winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
          EnsureUiaProvider(), UIA_HasKeyboardFocusPropertyId, true, false);
    }
  }
  base_type::onLostFocus(args);
}

comp::Visual ComponentView::visualToHostFocus() noexcept {
  return OuterVisual();
}

// We want to host focus visuals as close to the focused component as possible.  However since the focus visuals extend
// past the bounds of the component, in cases where additional components are positioned directly next to this one, we'd
// get zorder issues causing most of the focus rect to be obscured. So we go up the tree until we find a component who's
// bounds will fix the entire focus rect.
winrt::com_ptr<ComponentView> ComponentView::focusVisualRoot(const facebook::react::Rect &focusRect) noexcept {
  if (facebook::react::Rect::intersect(focusRect, m_layoutMetrics.frame) == focusRect) {
    return get_strong();
  }

  if (!m_parent) {
    return get_strong();
  }

  return m_parent.as<ComponentView>()->focusVisualRoot(
      {{focusRect.origin.x + m_layoutMetrics.frame.origin.x, focusRect.origin.y + m_layoutMetrics.frame.origin.y},
       focusRect.size});
}

void ComponentView::onGotFocus(
    const winrt::Microsoft::ReactNative::Composition::Input::RoutedEventArgs &args) noexcept {
  if (args.OriginalSource() == Tag()) {
    if (m_eventEmitter)
      m_eventEmitter->onFocus();
    if (viewProps()->enableFocusRing &&
        rootComponentView()->focusState() == winrt::Microsoft::ReactNative::FocusState::Keyboard) {
      facebook::react::Rect focusRect = m_layoutMetrics.frame;
      focusRect.origin.x -= (FOCUS_VISUAL_WIDTH * 2);
      focusRect.origin.y -= (FOCUS_VISUAL_WIDTH * 2);
      focusRect.size.width += (FOCUS_VISUAL_WIDTH * 2);
      focusRect.size.height += (FOCUS_VISUAL_WIDTH * 2);
      focusVisualRoot(focusRect)->hostFocusVisual(true, get_strong());
    }
    if (UiaClientsAreListening()) {
      auto spProviderSimple = EnsureUiaProvider().try_as<IRawElementProviderSimple>();
      if (spProviderSimple != nullptr) {
        winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
            m_uiaProvider, UIA_HasKeyboardFocusPropertyId, false, true);
        UiaRaiseAutomationEvent(spProviderSimple.get(), UIA_AutomationFocusChangedEventId);
      }
    }

    StartBringIntoView({});
  }
  base_type::onGotFocus(args);
}

void ComponentView::StartBringIntoView(
    winrt::Microsoft::ReactNative::implementation::BringIntoViewOptions &&options) noexcept {
  if (!options.TargetRect) {
    // Default to bring the entire of this component into view
    options.TargetRect = {
        {0, 0},
        {m_layoutMetrics.frame.size.width * m_layoutMetrics.pointScaleFactor,
         m_layoutMetrics.frame.size.height * m_layoutMetrics.pointScaleFactor}};
  }

  if (m_parent) {
    options.TargetRect->origin.y += m_layoutMetrics.frame.origin.y * m_layoutMetrics.pointScaleFactor;
    options.TargetRect->origin.x += m_layoutMetrics.frame.origin.x * m_layoutMetrics.pointScaleFactor;
    winrt::get_self<winrt::Microsoft::ReactNative::implementation::ComponentView>(m_parent)->StartBringIntoView(
        std::move(options));
  }
}

void ComponentView::updateEventEmitter(facebook::react::EventEmitter::Shared const &eventEmitter) noexcept {
  m_eventEmitter = std::static_pointer_cast<facebook::react::ViewEventEmitter const>(eventEmitter);
  base_type::updateEventEmitter(eventEmitter);
}

void ComponentView::HandleCommand(const winrt::Microsoft::ReactNative::HandleCommandArgs &args) noexcept {
  base_type::HandleCommand(args);
  if (args.Handled())
    return;

  auto commandName = args.CommandName();
  if (commandName == L"focus") {
    if (auto root = rootComponentView()) {
      root->TrySetFocusedComponent(
          *get_strong(),
          winrt::Microsoft::ReactNative::FocusNavigationDirection::None,
          winrt::Microsoft::ReactNative::FocusState::Programmatic);
    }
    return;
  }
  if (commandName == L"blur") {
    if (auto root = rootComponentView()) {
      root->TrySetFocusedComponent(
          nullptr,
          winrt::Microsoft::ReactNative::FocusNavigationDirection::None,
          winrt::Microsoft::ReactNative::FocusState::Programmatic); // Todo store this component as
                                                                    // previously focused element
    }
    return;
  }
}

bool ComponentView::CapturePointer(const winrt::Microsoft::ReactNative::Composition::Input::Pointer &pointer) noexcept {
  auto uiManager = ::Microsoft::ReactNative::FabricUIManager::FromProperties(m_reactContext.Properties());
  if (uiManager == nullptr)
    return false;

  auto root = rootComponentView();
  if (!root)
    return false;

  auto rootView{root->ReactNativeIsland()};
  if (!rootView) {
    return false;
  }

  return winrt::get_self<winrt::Microsoft::ReactNative::implementation::ReactNativeIsland>(rootView)->CapturePointer(
      pointer, static_cast<facebook::react::Tag>(Tag()));
}

void ComponentView::ReleasePointerCapture(
    const winrt::Microsoft::ReactNative::Composition::Input::Pointer &pointer) noexcept {
  auto uiManager = ::Microsoft::ReactNative::FabricUIManager::FromProperties(m_reactContext.Properties());
  if (uiManager == nullptr)
    return;

  auto root = rootComponentView();
  if (!root)
    return;

  auto rootView{root->ReactNativeIsland()};
  if (!rootView) {
    return;
  }

  return winrt::get_self<winrt::Microsoft::ReactNative::implementation::ReactNativeIsland>(rootView)
      ->ReleasePointerCapture(pointer, static_cast<facebook::react::Tag>(Tag()));
}

void ComponentView::SetViewFeatures(ComponentViewFeatures viewFeatures) noexcept {
  m_flags = viewFeatures;
}

RECT ComponentView::getClientRect() const noexcept {
  RECT rc{0};
  facebook::react::Point parentOffset{0};
  if (m_parent) {
    parentOffset =
        winrt::get_self<winrt::Microsoft::ReactNative::implementation::ComponentView>(m_parent)->getClientOffset();
  }

  rc.left = static_cast<LONG>((m_layoutMetrics.frame.origin.x * m_layoutMetrics.pointScaleFactor) + parentOffset.x);
  rc.top += static_cast<LONG>((m_layoutMetrics.frame.origin.y * m_layoutMetrics.pointScaleFactor) + parentOffset.y);
  rc.right = rc.left + static_cast<LONG>(m_layoutMetrics.frame.size.width * m_layoutMetrics.pointScaleFactor);
  rc.bottom = rc.top + static_cast<LONG>(m_layoutMetrics.frame.size.height * m_layoutMetrics.pointScaleFactor);
  return rc;
}

facebook::react::Point ComponentView::getClientOffset() const noexcept {
  facebook::react::Point parentOffset{0};
  if (m_parent) {
    parentOffset =
        winrt::get_self<winrt::Microsoft::ReactNative::implementation::ComponentView>(m_parent)->getClientOffset();
  }

  return {
      (m_layoutMetrics.frame.origin.x * m_layoutMetrics.pointScaleFactor) + parentOffset.x,
      (m_layoutMetrics.frame.origin.y * m_layoutMetrics.pointScaleFactor) + parentOffset.y};
}

const facebook::react::SharedViewEventEmitter &ComponentView::GetEventEmitter() const noexcept {
  return m_eventEmitter;
}

comp::Visual ComponentView::OuterVisual() const noexcept {
  return m_outerVisual ? m_outerVisual : Visual();
}

// If the focus visual would extend past the bounds of the hosting visual,
// then we will nudge the focus visual back inside the hosting visuals bounds.
facebook::react::RectangleEdges<bool> ComponentView::focusNudges() const noexcept {
  facebook::react::RectangleEdges<bool> nudgeEdges;

  // Always use outer focus metrics to determine if we need to nudge the focus rect over to fit
  facebook::react::LayoutMetrics layoutMetrics = focusLayoutMetricsNoNudge(false /*inner*/);

  Assert(m_componentHostingFocusVisual);

  if (layoutMetrics.frame.origin.x < m_componentHostingFocusVisual->m_layoutMetrics.frame.origin.x) {
    nudgeEdges.left = true;
  }
  if (layoutMetrics.frame.origin.y < m_componentHostingFocusVisual->m_layoutMetrics.frame.origin.y) {
    nudgeEdges.top = true;
  }
  if (layoutMetrics.frame.getMaxX() > m_componentHostingFocusVisual->m_layoutMetrics.frame.getMaxX()) {
    nudgeEdges.right = true;
  }
  if (layoutMetrics.frame.getMaxY() > m_componentHostingFocusVisual->m_layoutMetrics.frame.getMaxY()) {
    nudgeEdges.bottom = true;
  }

  return nudgeEdges;
}

facebook::react::LayoutMetrics ComponentView::focusLayoutMetricsNoNudge(bool inner) const noexcept {
  facebook::react::LayoutMetrics layoutMetrics = m_layoutMetrics;
  layoutMetrics.frame.origin.x -= FOCUS_VISUAL_WIDTH * (inner ? 1 : 2);
  layoutMetrics.frame.origin.y -= FOCUS_VISUAL_WIDTH * (inner ? 1 : 2);
  layoutMetrics.frame.size.height += FOCUS_VISUAL_WIDTH * (inner ? 2 : 4);
  layoutMetrics.frame.size.width += FOCUS_VISUAL_WIDTH * (inner ? 2 : 4);
  return layoutMetrics;
}

facebook::react::LayoutMetrics ComponentView::focusLayoutMetrics(bool inner) const noexcept {
  auto nudgeEdges = focusNudges();
  auto layoutMetrics = focusLayoutMetricsNoNudge(inner);

  if (nudgeEdges.left) {
    layoutMetrics.frame.origin.x += FOCUS_VISUAL_WIDTH * 2;
    layoutMetrics.frame.size.width -= FOCUS_VISUAL_WIDTH * 2;
  }
  if (nudgeEdges.top) {
    layoutMetrics.frame.origin.y += FOCUS_VISUAL_WIDTH * 2;
    layoutMetrics.frame.size.height -= FOCUS_VISUAL_WIDTH * 2;
  }
  if (nudgeEdges.right) {
    layoutMetrics.frame.size.width -= FOCUS_VISUAL_WIDTH * 2;
  }
  if (nudgeEdges.bottom) {
    layoutMetrics.frame.size.height -= FOCUS_VISUAL_WIDTH * 2;
  }

  return layoutMetrics;
}

facebook::react::LayoutMetrics ComponentView::outlineLayoutMetrics() const noexcept {
  auto &props = *viewProps();
  auto offset = (pixelRoundAndScaleBorderWidth(viewProps()->outlineWidth, m_layoutMetrics.pointScaleFactor) +
                 std::round(viewProps()->outlineOffset * m_layoutMetrics.pointScaleFactor)) /
      m_layoutMetrics.pointScaleFactor;
  facebook::react::LayoutMetrics layoutMetrics = m_layoutMetrics;
  layoutMetrics.frame.origin.x -= offset;
  layoutMetrics.frame.origin.y -= offset;
  layoutMetrics.frame.size.height += offset * 2;
  layoutMetrics.frame.size.width += offset * 2;
  return layoutMetrics;
}

facebook::react::BorderMetrics ComponentView::outlineBorderMetrics() const noexcept {
  auto &props = *viewProps();

  facebook::react::BorderMetrics metrics = BorderPrimitive::resolveAndAlignBorderMetrics(m_layoutMetrics, props);
  metrics.borderColors.bottom = metrics.borderColors.left = metrics.borderColors.right = metrics.borderColors.top =
      props.outlineColor;

  auto offset = pixelRoundAndScaleBorderWidth(viewProps()->outlineWidth, m_layoutMetrics.pointScaleFactor) +
      std::round(viewProps()->outlineOffset * m_layoutMetrics.pointScaleFactor);

  if (metrics.borderRadii.bottomLeft.horizontal)
    metrics.borderRadii.bottomLeft.horizontal = std::max(0.0f, metrics.borderRadii.bottomLeft.horizontal + offset);
  if (metrics.borderRadii.bottomLeft.vertical)
    metrics.borderRadii.bottomLeft.vertical = std::max(0.0f, metrics.borderRadii.bottomLeft.vertical + offset);
  if (metrics.borderRadii.bottomRight.horizontal)
    metrics.borderRadii.bottomRight.horizontal = std::max(0.0f, metrics.borderRadii.bottomRight.horizontal + offset);
  if (metrics.borderRadii.bottomRight.vertical)
    metrics.borderRadii.bottomRight.vertical = std::max(0.0f, metrics.borderRadii.bottomRight.vertical + offset);
  if (metrics.borderRadii.topLeft.horizontal)
    metrics.borderRadii.topLeft.horizontal = std::max(0.0f, metrics.borderRadii.topLeft.horizontal + offset);
  if (metrics.borderRadii.topLeft.vertical)
    metrics.borderRadii.topLeft.vertical = std::max(0.0f, metrics.borderRadii.topLeft.vertical + offset);
  if (metrics.borderRadii.topRight.horizontal)
    metrics.borderRadii.topRight.horizontal = std::max(0.0f, metrics.borderRadii.topRight.horizontal + offset);
  if (metrics.borderRadii.topRight.vertical)
    metrics.borderRadii.topRight.vertical = std::max(0.0f, metrics.borderRadii.topRight.vertical + offset);

  static_assert(
      facebook::react::BorderStyle::Solid ==
      static_cast<facebook::react::BorderStyle>(facebook::react::OutlineStyle::Solid));
  static_assert(
      facebook::react::BorderStyle::Dotted ==
      static_cast<facebook::react::BorderStyle>(facebook::react::OutlineStyle::Dotted));
  static_assert(
      facebook::react::BorderStyle::Dashed ==
      static_cast<facebook::react::BorderStyle>(facebook::react::OutlineStyle::Dashed));
  assert(
      props.outlineStyle == facebook::react::OutlineStyle::Solid ||
      props.outlineStyle == facebook::react::OutlineStyle::Dotted ||
      props.outlineStyle == facebook::react::OutlineStyle::Dashed);
  metrics.borderStyles.bottom = metrics.borderStyles.left = metrics.borderStyles.right = metrics.borderStyles.top =
      static_cast<facebook::react::BorderStyle>(props.outlineStyle);

  metrics.borderWidths.bottom = metrics.borderWidths.left = metrics.borderWidths.right = metrics.borderWidths.top =
      pixelRoundAndScaleBorderWidth(viewProps()->outlineWidth, m_layoutMetrics.pointScaleFactor);
  return metrics;
}

facebook::react::BorderMetrics ComponentView::focusBorderMetrics(
    bool inner,
    const facebook::react::LayoutMetrics &layoutMetrics) const noexcept {
  facebook::react::BorderMetrics metrics = BorderPrimitive::resolveAndAlignBorderMetrics(layoutMetrics, *viewProps());
  facebook::react::Color innerColor;
  innerColor.m_color = {1, 0, 0, 0};
  innerColor.m_platformColor.push_back(inner ? "FocusVisualSecondary" : "FocusVisualPrimary");
  metrics.borderColors.bottom = metrics.borderColors.left = metrics.borderColors.right = metrics.borderColors.top =
      innerColor;

  metrics.borderRadii.bottomLeft.horizontal =
      (metrics.borderRadii.bottomLeft.horizontal ? metrics.borderRadii.bottomLeft.horizontal : FOCUS_VISUAL_RADIUS) +
      FOCUS_VISUAL_WIDTH * (inner ? 1 : 2);
  metrics.borderRadii.bottomLeft.vertical =
      (metrics.borderRadii.bottomLeft.vertical ? metrics.borderRadii.bottomLeft.vertical : FOCUS_VISUAL_RADIUS) +
      FOCUS_VISUAL_WIDTH * (inner ? 1 : 2);
  metrics.borderRadii.bottomRight.horizontal =
      (metrics.borderRadii.bottomRight.horizontal ? metrics.borderRadii.bottomRight.horizontal : FOCUS_VISUAL_RADIUS) +
      FOCUS_VISUAL_WIDTH * (inner ? 1 : 2);
  metrics.borderRadii.bottomRight.vertical =
      (metrics.borderRadii.bottomRight.vertical ? metrics.borderRadii.bottomRight.vertical : FOCUS_VISUAL_RADIUS) +
      FOCUS_VISUAL_WIDTH * (inner ? 1 : 2);
  metrics.borderRadii.topLeft.horizontal =
      (metrics.borderRadii.topLeft.horizontal ? metrics.borderRadii.topLeft.horizontal : FOCUS_VISUAL_RADIUS) +
      FOCUS_VISUAL_WIDTH * (inner ? 1 : 2);
  metrics.borderRadii.topLeft.vertical =
      (metrics.borderRadii.topLeft.vertical ? metrics.borderRadii.topLeft.vertical : FOCUS_VISUAL_RADIUS) +
      FOCUS_VISUAL_WIDTH * (inner ? 1 : 2);
  metrics.borderRadii.topRight.horizontal =
      (metrics.borderRadii.topRight.horizontal ? metrics.borderRadii.topRight.horizontal : FOCUS_VISUAL_RADIUS) +
      FOCUS_VISUAL_WIDTH * (inner ? 1 : 2);
  metrics.borderRadii.topRight.vertical =
      (metrics.borderRadii.topRight.vertical ? metrics.borderRadii.topRight.vertical : FOCUS_VISUAL_RADIUS) +
      FOCUS_VISUAL_WIDTH * (inner ? 1 : 2);

  metrics.borderStyles.bottom = metrics.borderStyles.left = metrics.borderStyles.right = metrics.borderStyles.top =
      facebook::react::BorderStyle::Solid;
  metrics.borderWidths.bottom = metrics.borderWidths.left = metrics.borderWidths.right = metrics.borderWidths.top =
      FOCUS_VISUAL_WIDTH * layoutMetrics.pointScaleFactor;
  return metrics;
}

void ComponentView::hostFocusVisual(bool show, winrt::com_ptr<ComponentView> view) noexcept {
  if ((view->m_flags & ComponentViewFeatures::FocusVisual) == ComponentViewFeatures::FocusVisual) {
    // Any previous view showing focus visuals should have removed them before another shows it
    assert(
        !m_focusPrimitive || !m_focusPrimitive->m_focusVisualComponent ||
        m_focusPrimitive->m_focusVisualComponent == view);
    assert(
        !m_focusPrimitive || !m_focusPrimitive->m_focusVisualComponent ||
        view->m_componentHostingFocusVisual.get() == this);
    if (show && !view->m_componentHostingFocusVisual) {
      view->m_componentHostingFocusVisual = get_strong();

      if (!m_focusPrimitive) {
        m_focusPrimitive = std::make_unique<FocusPrimitive>();
      }
      m_focusPrimitive->m_focusVisualComponent = view;

      if (!m_focusPrimitive->m_focusVisual) {
        m_focusPrimitive->m_focusVisual = m_compositor.CreateContainerVisual();
#if DEBUG
        m_focusPrimitive->m_focusVisual.Comment(L"FocusVisual");
#endif
        visualToHostFocus().as<comp::ContainerVisual>().Children().InsertAtTop(m_focusPrimitive->m_focusVisual);
      }

      m_focusPrimitive->m_focusVisual.IsVisible(true);
      assert(view->viewProps()->enableFocusRing);
      if (!m_focusPrimitive->m_focusInnerPrimitive) {
        m_focusPrimitive->m_focusInnerPrimitive = std::make_shared<BorderPrimitive>(*this);
        m_focusPrimitive->m_focusVisual.Children().InsertAtBottom(
            m_focusPrimitive->m_focusInnerPrimitive->RootVisual());
      }
      if (!m_focusPrimitive->m_focusOuterPrimitive) {
        m_focusPrimitive->m_focusOuterPrimitive = std::make_shared<BorderPrimitive>(*this);
        m_focusPrimitive->m_focusVisual.Children().InsertAtBottom(
            m_focusPrimitive->m_focusOuterPrimitive->RootVisual());
      }
      m_focusPrimitive->m_focusVisual.ParentForTransform(view->OuterVisual());
      updateFocusLayoutMetrics();
      auto innerFocusMetrics = view->focusLayoutMetrics(true /*inner*/);
      m_focusPrimitive->m_focusInnerPrimitive->finalize(
          innerFocusMetrics, view->focusBorderMetrics(true /*inner*/, innerFocusMetrics));
      auto outerFocusMetrics = view->focusLayoutMetrics(false /*inner*/);
      m_focusPrimitive->m_focusOuterPrimitive->finalize(
          outerFocusMetrics, view->focusBorderMetrics(false /*inner*/, outerFocusMetrics));
    } else if (!show && view->m_componentHostingFocusVisual && m_focusPrimitive) {
      m_focusPrimitive->m_focusVisualComponent = nullptr;
      m_focusPrimitive->m_focusVisual.IsVisible(false);
      view->m_componentHostingFocusVisual = nullptr;
    }
  }
}

void ComponentView::updateShadowProps(
    const facebook::react::ViewProps &oldViewProps,
    const facebook::react::ViewProps &newViewProps) noexcept {
  // Shadow Properties
  if (oldViewProps.shadowOffset != newViewProps.shadowOffset || oldViewProps.shadowColor != newViewProps.shadowColor ||
      oldViewProps.shadowOpacity != newViewProps.shadowOpacity ||
      oldViewProps.shadowRadius != newViewProps.shadowRadius || oldViewProps.boxShadow != newViewProps.boxShadow) {
    applyShadowProps(newViewProps);
  }
}

void ComponentView::applyShadowProps(const facebook::react::ViewProps &viewProps) noexcept {
  auto shadow = m_compositor.CreateDropShadow();
  if (!viewProps.boxShadow.empty()) {
    shadow.Offset({viewProps.boxShadow[0].offsetX, viewProps.boxShadow[0].offsetY, 0});
    shadow.Opacity(1);
    shadow.BlurRadius(viewProps.boxShadow[0].blurRadius);
    shadow.Color(theme()->Color(*viewProps.boxShadow[0].color));
  } else {
    shadow.Offset({viewProps.shadowOffset.width, viewProps.shadowOffset.height, 0});
    shadow.Opacity(viewProps.shadowOpacity);
    shadow.BlurRadius(viewProps.shadowRadius);
    if (viewProps.shadowColor)
      shadow.Color(theme()->Color(*viewProps.shadowColor));
  }

  // Apply shadow to OuterVisual (not Visual) because Visual may have a rounded-corner clip
  // from updateClippingPath, which would clip the shadow. OuterVisual is not clipped.
  m_outerVisual.Shadow(shadow);
}

void ComponentView::updateTransformProps(
    const facebook::react::ViewProps &oldViewProps,
    const facebook::react::ViewProps &newViewProps,
    comp::Visual visual) noexcept {
  // check for backfaceVisibility prop
  if (oldViewProps.backfaceVisibility != newViewProps.backfaceVisibility) {
    static_assert(
        static_cast<facebook::react::BackfaceVisibility>(comp::CompositionBackfaceVisibility::Inherit) ==
        facebook::react::BackfaceVisibility::Auto);
    static_assert(
        static_cast<facebook::react::BackfaceVisibility>(comp::CompositionBackfaceVisibility::Visible) ==
        facebook::react::BackfaceVisibility::Visible);
    static_assert(
        static_cast<facebook::react::BackfaceVisibility>(comp::CompositionBackfaceVisibility::Hidden) ==
        facebook::react::BackfaceVisibility::Hidden);
    visual.BackfaceVisibility(static_cast<comp::CompositionBackfaceVisibility>(newViewProps.backfaceVisibility));
  }

  // Transform - TODO doesn't handle multiple of the same kind of transform -- Doesn't handle hittesting updates
  if (oldViewProps.transform != newViewProps.transform) {
    m_FinalizeTransform = true;
  }
}

void ComponentView::updateAccessibilityProps(
    const facebook::react::ViewProps &oldViewProps,
    const facebook::react::ViewProps &newViewProps) noexcept {
  if (!UiaClientsAreListening())
    return;

  winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
      EnsureUiaProvider(), UIA_IsKeyboardFocusablePropertyId, oldViewProps.focusable, newViewProps.focusable);

  winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
      EnsureUiaProvider(),
      UIA_NamePropertyId,
      oldViewProps.accessibilityLabel,
      newViewProps.accessibilityLabel.empty() ? DefaultAccessibleName() : newViewProps.accessibilityLabel);

  winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
      EnsureUiaProvider(),
      UIA_IsContentElementPropertyId,
      (oldViewProps.accessible && oldViewProps.accessibilityRole != "none"),
      (newViewProps.accessible && newViewProps.accessibilityRole != "none"));

  winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
      EnsureUiaProvider(),
      UIA_IsControlElementPropertyId,
      (oldViewProps.accessible && oldViewProps.accessibilityRole != "none"),
      (newViewProps.accessible && newViewProps.accessibilityRole != "none"));

  winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
      EnsureUiaProvider(),
      UIA_IsEnabledPropertyId,
      !(oldViewProps.accessibilityState && oldViewProps.accessibilityState->disabled),
      !(newViewProps.accessibilityState && newViewProps.accessibilityState->disabled));

  winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
      EnsureUiaProvider(),
      UIA_IsEnabledPropertyId,
      !(oldViewProps.accessibilityState && oldViewProps.accessibilityState->busy),
      !(newViewProps.accessibilityState && newViewProps.accessibilityState->busy));

  winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
      EnsureUiaProvider(), UIA_ControlTypePropertyId, oldViewProps.accessibilityRole, newViewProps.accessibilityRole);

  winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
      EnsureUiaProvider(), UIA_HelpTextPropertyId, oldViewProps.accessibilityHint, newViewProps.accessibilityHint);

  winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
      EnsureUiaProvider(),
      UIA_PositionInSetPropertyId,
      oldViewProps.accessibilityPosInSet,
      newViewProps.accessibilityPosInSet);

  winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
      EnsureUiaProvider(),
      UIA_SizeOfSetPropertyId,
      oldViewProps.accessibilitySetSize,
      newViewProps.accessibilitySetSize);

  winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
      EnsureUiaProvider(),
      UIA_LiveSettingPropertyId,
      winrt::Microsoft::ReactNative::implementation::GetLiveSetting(oldViewProps.accessibilityLiveRegion),
      winrt::Microsoft::ReactNative::implementation::GetLiveSetting(newViewProps.accessibilityLiveRegion));

  winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
      EnsureUiaProvider(), UIA_LevelPropertyId, oldViewProps.accessibilityLevel, newViewProps.accessibilityLevel);

  winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
      EnsureUiaProvider(),
      UIA_AccessKeyPropertyId,
      oldViewProps.accessibilityAccessKey,
      newViewProps.accessibilityAccessKey);

  winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
      EnsureUiaProvider(),
      UIA_ItemTypePropertyId,
      oldViewProps.accessibilityItemType,
      newViewProps.accessibilityItemType);

  winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
      EnsureUiaProvider(),
      UIA_FullDescriptionPropertyId,
      oldViewProps.accessibilityDescription,
      newViewProps.accessibilityDescription);

  winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
      EnsureUiaProvider(),
      UIA_ValueValuePropertyId,
      oldViewProps.accessibilityValue.text,
      newViewProps.accessibilityValue.text);

  // Handle annotation properties with single call
  winrt::Microsoft::ReactNative::implementation::UpdateUiaPropertiesForAnnotation(
      EnsureUiaProvider(), oldViewProps.accessibilityAnnotation, newViewProps.accessibilityAnnotation);

  // Handle expand/collapse state changes
  if (oldViewProps.accessibilityState.has_value() != newViewProps.accessibilityState.has_value() ||
      (oldViewProps.accessibilityState.has_value() && newViewProps.accessibilityState.has_value() &&
       oldViewProps.accessibilityState->expanded != newViewProps.accessibilityState->expanded)) {
    auto oldExpanded =
        oldViewProps.accessibilityState.has_value() && oldViewProps.accessibilityState->expanded.has_value()
        ? oldViewProps.accessibilityState->expanded.value()
        : false;
    auto newExpanded =
        newViewProps.accessibilityState.has_value() && newViewProps.accessibilityState->expanded.has_value()
        ? newViewProps.accessibilityState->expanded.value()
        : false;

    winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
        EnsureUiaProvider(),
        UIA_ExpandCollapseExpandCollapseStatePropertyId,
        static_cast<int>(winrt::Microsoft::ReactNative::implementation::GetExpandCollapseState(oldExpanded)),
        static_cast<int>(winrt::Microsoft::ReactNative::implementation::GetExpandCollapseState(newExpanded)));
  }
}

std::optional<std::string> ComponentView::getAccessiblityValue() noexcept {
  return std::static_pointer_cast<const facebook::react::ViewProps>(props())->accessibilityValue.text.value();
}

void ComponentView::setAcccessiblityValue(std::string &&value) noexcept {
  // no-op
}

bool ComponentView::getAcccessiblityIsReadOnly() noexcept {
  return true;
}

ToggleState ComponentView::getToggleState() noexcept {
  return ToggleState::ToggleState_Off;
}

void ComponentView::Toggle() noexcept {
  // no-op
}

// This offset ensures that the m_borderPrimitive inserts its layers above the background
int32_t ComponentView::borderInsertAtIndex() const noexcept {
  return m_backgroundVisual ? 1 : 0;
}

comp::Visual ComponentView::VisualToApplyBackgroundClipTo() const noexcept {
  return m_backgroundVisual;
}

void ComponentView::updateClippingPath(
    facebook::react::LayoutMetrics const &layoutMetrics,
    const facebook::react::ViewProps &viewProps) noexcept {
  auto clipTarget = VisualToApplyBackgroundClipTo();
  if (!clipTarget)
    return;

  auto borderMetrics = BorderPrimitive::resolveAndAlignBorderMetrics(layoutMetrics, viewProps);

  bool hasRoundedCorners = borderMetrics.borderRadii.topLeft.horizontal != 0 ||
      borderMetrics.borderRadii.topRight.horizontal != 0 || borderMetrics.borderRadii.bottomLeft.horizontal != 0 ||
      borderMetrics.borderRadii.bottomRight.horizontal != 0 || borderMetrics.borderRadii.topLeft.vertical != 0 ||
      borderMetrics.borderRadii.topRight.vertical != 0 || borderMetrics.borderRadii.bottomLeft.vertical != 0 ||
      borderMetrics.borderRadii.bottomRight.vertical != 0;

  const float scale = layoutMetrics.pointScaleFactor;
  const float viewWidth = layoutMetrics.frame.size.width * scale;
  const float viewHeight = layoutMetrics.frame.size.height * scale;

  // Apply clipping to m_visual only for rounded corners
  // overflow:hidden clipping is handled separately via m_childrenContainer in ViewComponentView
  if (hasRoundedCorners) {
    winrt::com_ptr<ID2D1PathGeometry> pathGeometry = BorderPrimitive::GenerateRoundedRectPathGeometry(
        m_compositor, borderMetrics.borderRadii, {0, 0, 0, 0}, {0, 0, viewWidth, viewHeight});

    SetClippingPath(clipTarget, pathGeometry.get());
  } else {
    clipTarget.Clip(nullptr);
  }
}

std::pair<facebook::react::Cursor, HCURSOR> ComponentView::cursor() const noexcept {
  return {viewProps()->cursor, nullptr};
}

void ComponentView::indexOffsetForBorder(uint32_t &index) const noexcept {
  if (m_borderPrimitive) {
    index += m_borderPrimitive->numberOfVisuals();
  }
  if (m_outlinePrimitive) {
    index += 1;
  }
}

void ComponentView::OnRenderingDeviceLost() noexcept {
  redrawBorderPrimitives();
}

std::vector<facebook::react::ComponentDescriptorProvider>
ComponentView::supplementalComponentDescriptorProviders() noexcept {
  return {};
}

comp::CompositionPropertySet ComponentView::EnsureCenterPointPropertySet() noexcept {
  if (m_centerPropSet == nullptr) {
    m_centerPropSet = m_compositor.CreatePropertySet();
    UpdateCenterPropertySet();
    m_centerPropSet.InsertMatrix4x4(L"transform", winrt::Windows::Foundation::Numerics::float4x4::identity());
    m_centerPropSet.InsertVector3(L"translation", {0, 0, 0});
  }

  return m_centerPropSet;
}

// Create a PropertySet that will hold properties used for animation facades:
//   "center":      This is the center of the Visual, which is used by animations and transforms to rotate around the
//                  correct center
//   "dpiScale3":   This is a vector3 containing the scale factor for this view, used in expressions to convert from
//                  dips to px
//   "dpiScale3":   This is a vector3 containing the inverse scale factor for this view, used in expressions to
//                  convert from px to dips "translation": An additional translation to apply to the to the visual in
//                  addition to Offset.  This is used to apply any translation properties set, or animated
//   "transform":   A transform to apply to the visual.  This transform is in dips.
void ComponentView::UpdateCenterPropertySet() noexcept {
  if (m_centerPropSet != nullptr) {
    m_centerPropSet.InsertVector3(
        L"center",
        {m_layoutMetrics.frame.size.width * m_layoutMetrics.pointScaleFactor / 2,
         m_layoutMetrics.frame.size.height * m_layoutMetrics.pointScaleFactor / 2,
         0});
    m_centerPropSet.InsertVector3(
        L"dpiScale3",
        {m_layoutMetrics.pointScaleFactor, m_layoutMetrics.pointScaleFactor, m_layoutMetrics.pointScaleFactor});
    m_centerPropSet.InsertVector3(
        L"dpiScale3Inv",
        {1 / m_layoutMetrics.pointScaleFactor,
         1 / m_layoutMetrics.pointScaleFactor,
         1 / m_layoutMetrics.pointScaleFactor});
  }
}

void ComponentView::EnsureTransformMatrixFacade() noexcept {
  if (m_hasTransformMatrixFacade)
    return;
  m_hasTransformMatrixFacade = true;

  auto centerPointPropSet = EnsureCenterPointPropertySet();
  // TODO cache expression instead of creating new ones all the time
  auto expression = m_compositor.CreateExpressionAnimation(
      L"Matrix4x4.CreateFromScale(PS.dpiScale3Inv) * Matrix4x4.CreateFromTranslation(PS.translation) * PS.transform * Matrix4x4.CreateFromScale(PS.dpiScale3)");
  expression.SetReferenceParameter(L"PS", centerPointPropSet);
  OuterVisual().StartAnimation(L"TransformMatrix", expression);
}

facebook::react::SharedViewEventEmitter ComponentView::eventEmitter() noexcept {
  return m_eventEmitter;
}

facebook::react::SharedViewEventEmitter ComponentView::eventEmitterAtPoint(facebook::react::Point /*pt*/) noexcept {
  return m_eventEmitter;
}

namespace {

using float4x4 = winrt::Windows::Foundation::Numerics::float4x4;

// The point of a transformed plane (z = 0) that is drawn at pt, or nullopt if no part of the plane is drawn there.
std::optional<facebook::react::Point> pointOnPlane(const float4x4 &transform, facebook::react::Point pt) noexcept {
  // A point {x, y} of the plane is drawn at {X / W, Y / W}, where
  //                           | a b c |
  //   {X, Y, W} = {x, y, 1} * | d e f |
  //                           | g h i |
  // is the transform of the plane. Invert that, including the perspective divide.
  const double a = transform.m11, b = transform.m12, c = transform.m14;
  const double d = transform.m21, e = transform.m22, f = transform.m24;
  const double g = transform.m41, h = transform.m42, i = transform.m44;

  const auto determinant = a * (e * i - f * h) + b * (f * g - d * i) + c * (d * h - e * g);
  if (std::abs(determinant) < std::numeric_limits<float>::epsilon()) {
    // Scaled to nothing, or turned edge-on
    return std::nullopt;
  }

  const auto x = (pt.x * (e * i - f * h) + pt.y * (f * g - d * i) + (d * h - e * g)) / determinant;
  const auto y = (pt.x * (c * h - b * i) + pt.y * (a * i - c * g) + (b * g - a * h)) / determinant;
  const auto w = (pt.x * (b * f - c * e) + pt.y * (c * d - a * f) + (a * e - b * d)) / determinant;
  if (w <= 0) {
    // Only the part of the plane that is behind the viewer projects to this point
    return std::nullopt;
  }

  return facebook::react::Point{static_cast<facebook::react::Float>(x / w), static_cast<facebook::react::Float>(y / w)};
}

// Where the point pt of a transformed plane (z = 0) is drawn
facebook::react::Point drawnPoint(const float4x4 &transform, facebook::react::Point pt) noexcept {
  const double w = pt.x * transform.m14 + pt.y * transform.m24 + transform.m44;
  return {
      static_cast<facebook::react::Float>((pt.x * transform.m11 + pt.y * transform.m21 + transform.m41) / w),
      static_cast<facebook::react::Float>((pt.x * transform.m12 + pt.y * transform.m22 + transform.m42) / w)};
}

} // namespace

float4x4 ComponentView::drawnTransform() const noexcept {
  return m_drawnTransform;
}

std::optional<facebook::react::Point> ComponentView::localPointFromParent(facebook::react::Point pt) const noexcept {
  if (m_parent) {
    const auto parent = winrt::get_self<winrt::Microsoft::ReactNative::implementation::ComponentView>(m_parent);
    if (parent->mapsDepthForChildren()) {
      // This view may be drawn off its parent's plane, which may even be edge-on, so mapping the point one view at a
      // time would miss it. pt is the root point here (see pointForChildren): map it through everything this view is
      // drawn with.
      return pointOnPlane(
          drawnTransform() *
              winrt::Windows::Foundation::Numerics::make_float4x4_translation(
                  m_layoutMetrics.frame.origin.x, m_layoutMetrics.frame.origin.y, 0) *
              parent->contentToRootTransform(),
          pt);
    }
  }

  const facebook::react::Point ptLocal{pt.x - m_layoutMetrics.frame.origin.x, pt.y - m_layoutMetrics.frame.origin.y};

  // Use the matrix the visual is drawn with, so that what is hit is what is on screen.
  if (winrt::Windows::Foundation::Numerics::is_identity(m_drawnTransform)) {
    return ptLocal;
  }
  return pointOnPlane(m_drawnTransform, ptLocal);
}

facebook::react::Point ComponentView::pointForChildren(facebook::react::Point pt, facebook::react::Point ptContent)
    const noexcept {
  if (!mapsDepthForChildren()) {
    return ptContent;
  }
  // Children under depth are hit with the root point, which pt already is if the parent maps depth too. Otherwise the
  // parent's chain is flat, so pt maps to the root exactly.
  if (!m_parent) {
    return pt;
  }
  const auto parent = winrt::get_self<winrt::Microsoft::ReactNative::implementation::ComponentView>(m_parent);
  return parent->mapsDepthForChildren() ? pt : drawnPoint(parent->contentToRootTransform(), pt);
}

float4x4 ComponentView::contentToRootTransform() const noexcept {
  const auto localToParent = drawnTransform() *
      winrt::Windows::Foundation::Numerics::make_float4x4_translation(
                                 m_layoutMetrics.frame.origin.x, m_layoutMetrics.frame.origin.y, 0);
  if (!m_parent) {
    return localToParent;
  }
  return localToParent *
      winrt::get_self<winrt::Microsoft::ReactNative::implementation::ComponentView>(m_parent)->contentToRootTransform();
}

bool ComponentView::mapsByDepth(const float4x4 &transform) noexcept {
  // Depth reaches X, Y or W of where a point is drawn through the third row
  return transform.m31 != 0 || transform.m32 != 0 || transform.m34 != 0;
}

bool ComponentView::mapsDepthForChildren() const noexcept {
  // Hit testing asks this of every view it visits, so remember the answer until a transform or the tree changes
  const auto generation = s_depthMappingGeneration.load();
  if (m_depthMappingGeneration != generation) {
    m_mapsDepthForChildren = mapsByDepth(m_drawnTransform) ||
        (m_parent &&
         winrt::get_self<winrt::Microsoft::ReactNative::implementation::ComponentView>(m_parent)
             ->mapsDepthForChildren());
    m_depthMappingGeneration = generation;
  }
  return m_mapsDepthForChildren;
}

facebook::react::Point ComponentView::localPointFromRoot(facebook::react::Point pt) const noexcept {
  if (m_parent) {
    const auto parent = winrt::get_self<winrt::Microsoft::ReactNative::implementation::ComponentView>(m_parent);
    // Under depth, map the root point directly: the parent's plane may be edge-on and have no point for it
    if (!parent->mapsDepthForChildren()) {
      pt = parent->contentPointFromRoot(pt);
    }
  }

  if (const auto ptLocal = localPointFromParent(pt)) {
    return *ptLocal;
  }
  return {pt.x - m_layoutMetrics.frame.origin.x, pt.y - m_layoutMetrics.frame.origin.y};
}

bool ComponentView::anyHitTestHelper(
    facebook::react::Tag &targetTag,
    facebook::react::Point &ptContent,
    facebook::react::Point &localPt) const noexcept {
  auto size = m_children.Size();
  if (size == 0) {
    return false;
  }

  // m_children is backed by single_threaded_vector (std::vector), so GetAt is O(1)
  for (uint32_t i = size; i > 0; --i) {
    targetTag = winrt::get_self<winrt::Microsoft::ReactNative::implementation::ComponentView>(m_children.GetAt(i - 1))
                    ->hitTest(ptContent, localPt);
    if (targetTag != -1) {
      return true;
    }
  }

  return false;
}

std::string ComponentView::DefaultControlType() const noexcept {
  return "group";
}

std::string ComponentView::DefaultAccessibleName() const noexcept {
  return "";
}

std::string ComponentView::DefaultHelpText() const noexcept {
  return "";
}

facebook::react::SharedViewProps ViewComponentView::defaultProps() noexcept {
  static auto const defaultViewProps = std::make_shared<facebook::react::ViewProps const>();
  return defaultViewProps;
}

ViewComponentView::ViewComponentView(
    const facebook::react::SharedViewProps &defaultProps,
    const comp::Compositor &compositor,
    facebook::react::Tag tag,
    winrt::Microsoft::ReactNative::ReactContext const &reactContext,
    ComponentViewFeatures flags,
    winrt::Microsoft::ReactNative::Composition::ReactCompositionViewComponentBuilder *builder)
    : base_type(compositor, tag, reactContext, flags, builder),
      m_props(defaultProps ? defaultProps : ViewComponentView::defaultProps()) {}

comp::Visual ViewComponentView::createVisual() noexcept {
  return m_compositor.CreateSpriteVisual();
}

void ViewComponentView::CreateInternalVisualHandler(
    const winrt::Microsoft::ReactNative::Composition::Experimental::CreateInternalVisualDelegate &handler) {
  m_createInternalVisualHandler = handler;
}

winrt::Microsoft::ReactNative::Composition::Experimental::CreateInternalVisualDelegate
ViewComponentView::CreateInternalVisualHandler() const noexcept {
  return m_createInternalVisualHandler;
}

void ViewComponentView::ensureVisual() noexcept {
  if (!m_visual) {
    if (m_createInternalVisualHandler) {
      m_visual = Experimental::MicrosoftCompositionContextHelper::InnerVisual(m_createInternalVisualHandler(*this));
    } else if (m_builder && m_builder->CreateVisualHandler()) {
      m_visual = m_builder->CreateVisualHandler()(*this);
    } else {
      m_visual = createVisual();
    }
    InsertVisualAt(OuterVisual(), m_visual, m_backgroundVisual ? 1 : 0);
  }
}

winrt::Microsoft::ReactNative::ComponentView ViewComponentView::Create(
    const comp::Compositor &compositor,
    facebook::react::Tag tag,
    winrt::Microsoft::ReactNative::ReactContext const &reactContext) noexcept {
  return winrt::make<ViewComponentView>(
      ViewComponentView::defaultProps(), compositor, tag, reactContext, ComponentViewFeatures::Default);
}

comp::Visual ViewComponentView::VisualToMountChildrenInto() noexcept {
  if (m_builder && m_builder->VisualToMountChildrenIntoHandler())
    return m_builder->VisualToMountChildrenIntoHandler()(*this);
  // When overflow:hidden, children are hosted in m_childrenContainer (child of m_visual)
  // so we can apply clipping without affecting borders/background.
  // Otherwise children go directly into Visual() (the original behavior).
  if (m_childrenContainer)
    return m_childrenContainer;
  return Visual();
}

void ViewComponentView::MountChildComponentView(
    const winrt::Microsoft::ReactNative::ComponentView &childComponentView,
    uint32_t index) noexcept {
  auto viewProps = this->viewProps();
  if (viewProps && viewProps->getClipsContentToBounds() && m_children.Size() == 0) {
    updateChildrenClippingPath(m_layoutMetrics, *viewProps, true);
  }

  base_type::MountChildComponentView(childComponentView, index);

  ensureVisual();

  // When children are in Visual() directly, offset past the background and border visuals.
  // When children are in m_childrenContainer, no offset needed.
  uint32_t visualOffset = 0;
  if (!m_childrenContainer) {
    const bool mountsIntoVisual = !(m_builder && m_builder->VisualToMountChildrenIntoHandler());
    if (mountsIntoVisual && m_backgroundVisual) {
      visualOffset += 1;
    }
    indexOffsetForBorder(visualOffset);
  }

  if (auto compositionChild = childComponentView.try_as<ComponentView>()) {
    auto visualIndex = index;
    // Most of the time child index will align with visual index.
    // But if we have non-visual children, we need to account for that.
    if (m_hasNonVisualChildren) {
      for (uint32_t i = 0; i <= index; i++) {
        if (!m_children.GetAt(i).try_as<ComponentView>()) {
          visualIndex--;
        }
      }
    }

    InsertVisualAt(VisualToMountChildrenInto(), compositionChild->OuterVisual(), visualIndex + visualOffset);
  } else {
    m_hasNonVisualChildren = true;
  }
}

void ViewComponentView::UnmountChildComponentView(
    const winrt::Microsoft::ReactNative::ComponentView &childComponentView,
    uint32_t index) noexcept {
  base_type::UnmountChildComponentView(childComponentView, index);

  if (auto compositionChild = childComponentView.try_as<ComponentView>()) {
    VisualToMountChildrenInto().as<comp::ContainerVisual>().Children().Remove(compositionChild->OuterVisual());
  }
}

void ViewComponentView::updateProps(
    facebook::react::Props::Shared const &props,
    facebook::react::Props::Shared const &oldProps) noexcept {
  const auto &oldViewProps = *std::static_pointer_cast<const facebook::react::ViewProps>(oldProps ? oldProps : m_props);
  const auto &newViewProps = *std::static_pointer_cast<const facebook::react::ViewProps>(props);
  const auto oldSelected =
      oldViewProps.accessibilityState.has_value() ? oldViewProps.accessibilityState->selected : std::nullopt;
  const auto newSelected =
      newViewProps.accessibilityState.has_value() ? newViewProps.accessibilityState->selected : std::nullopt;

  ensureVisual();
  if (oldViewProps.opacity != newViewProps.opacity) {
    Visual().Opacity(newViewProps.opacity);
  }
  if (oldViewProps.testId != newViewProps.testId) {
    Visual().Comment(winrt::to_hstring(newViewProps.testId));
  }

  // update BaseComponentView props
  updateAccessibilityProps(oldViewProps, newViewProps);
  updateTransformProps(oldViewProps, newViewProps, Visual());
  base_type::updateProps(props, oldProps);

  m_props = std::static_pointer_cast<facebook::react::ViewProps const>(props);

  if (UiaClientsAreListening() &&
      winrt::Microsoft::ReactNative::implementation::ShouldRaiseSelectionItemStateChanged(
          isMounted(), oldSelected, newSelected)) {
    auto provider = EnsureUiaProvider();
    winrt::Microsoft::ReactNative::implementation::UpdateUiaProperty(
        provider, UIA_SelectionItemIsSelectedPropertyId, oldSelected.value_or(false), newSelected.value_or(false));

    if (m_innerAutomationProvider) {
      auto root = rootComponentView();
      winrt::Microsoft::ReactNative::implementation::RaiseSelectionItemAutomationEvent(
          m_innerAutomationProvider.get(), newSelected.value_or(false), root && root->GetFocusedComponent() == *this);
    }
  }
}

const winrt::Microsoft::ReactNative::IComponentProps ViewComponentView::userProps(
    facebook::react::Props::Shared const &props) noexcept {
  const auto &abiViewProps = *std::static_pointer_cast<const ::Microsoft::ReactNative::AbiViewProps>(props);
  return abiViewProps.UserProps();
}

facebook::react::Tag ViewComponentView::hitTest(
    facebook::react::Point pt,
    facebook::react::Point &localPt,
    bool ignorePointerEvents) const noexcept {
  const auto ptLocalOrNone = localPointFromParent(pt);
  // Children under depth don't need a point on this view's plane, so they can still be hit when it is edge-on
  if (!ptLocalOrNone && !mapsDepthForChildren())
    return -1;
  const facebook::react::Point ptLocal = ptLocalOrNone.value_or(facebook::react::Point{});

  facebook::react::Tag targetTag = -1;

  bool isPointInside = ptLocalOrNone && ptLocal.x >= 0 && ptLocal.x <= m_layoutMetrics.frame.size.width &&
      ptLocal.y >= 0 && ptLocal.y <= m_layoutMetrics.frame.size.height;

  auto ptForChildren = pointForChildren(pt, ptLocal);
  if ((ignorePointerEvents || m_props->pointerEvents == facebook::react::PointerEventsMode::Auto ||
       m_props->pointerEvents == facebook::react::PointerEventsMode::BoxNone) &&
      (isPointInside || !viewProps()->getClipsContentToBounds()) && anyHitTestHelper(targetTag, ptForChildren, localPt))
    return targetTag;

  if ((ignorePointerEvents || m_props->pointerEvents == facebook::react::PointerEventsMode::Auto ||
       m_props->pointerEvents == facebook::react::PointerEventsMode::BoxOnly) &&
      isPointInside) {
    localPt = ptLocal;
    return Tag();
  }

  return -1;
}

inline winrt::Windows::System::VirtualKey GetLeftOrRightModifiedKey(
    const winrt::Microsoft::ReactNative::Composition::Input::KeyboardSource &source,
    winrt::Windows::System::VirtualKey leftKey,
    winrt::Windows::System::VirtualKey rightKey) {
  return ((source.GetKeyState(leftKey) & winrt::Microsoft::UI::Input::VirtualKeyStates::Down) ==
          winrt::Microsoft::UI::Input::VirtualKeyStates::Down)
      ? leftKey
      : rightKey;
}

std::string CodeFromVirtualKey(
    const winrt::Microsoft::ReactNative::Composition::Input::KeyboardSource &source,
    winrt::Windows::System::VirtualKey virtualKey) {
  int key = static_cast<int>(virtualKey);

  if (isdigit(key)) {
    return "Digit" + std::string(1, static_cast<char>(key));
  } else if (isupper(key)) {
    return "Key" + std::string(1, static_cast<char>(key));
  } else {
    // Override the virtual key if it's modified key of Control, Shift or Menu
    if (virtualKey == winrt::Windows::System::VirtualKey::Control) {
      virtualKey = GetLeftOrRightModifiedKey(
          source, winrt::Windows::System::VirtualKey::LeftControl, winrt::Windows::System::VirtualKey::RightControl);
    } else if (virtualKey == winrt::Windows::System::VirtualKey::Shift) {
      virtualKey = GetLeftOrRightModifiedKey(
          source, winrt::Windows::System::VirtualKey::LeftShift, winrt::Windows::System::VirtualKey::RightShift);
    } else if (virtualKey == winrt::Windows::System::VirtualKey::Menu) {
      virtualKey = GetLeftOrRightModifiedKey(
          source, winrt::Windows::System::VirtualKey::LeftMenu, winrt::Windows::System::VirtualKey::RightMenu);
    }
  }

  return ::Microsoft::ReactNative::GetOrUnidentifiedCode(virtualKey);
}

void ViewComponentView::OnKeyDown(
    const winrt::Microsoft::ReactNative::Composition::Input::KeyRoutedEventArgs &args) noexcept {
  auto eventCode = CodeFromVirtualKey(args.KeyboardSource(), args.Key());
  bool fShift =
      (args.KeyboardSource().GetKeyState(winrt::Windows::System::VirtualKey::Shift) &
       winrt::Microsoft::UI::Input::VirtualKeyStates::Down) == winrt::Microsoft::UI::Input::VirtualKeyStates::Down;
  bool fAlt =
      (args.KeyboardSource().GetKeyState(winrt::Windows::System::VirtualKey::Menu) &
       winrt::Microsoft::UI::Input::VirtualKeyStates::Down) == winrt::Microsoft::UI::Input::VirtualKeyStates::Down;
  bool fCtrl =
      (args.KeyboardSource().GetKeyState(winrt::Windows::System::VirtualKey::Control) &
       winrt::Microsoft::UI::Input::VirtualKeyStates::Down) == winrt::Microsoft::UI::Input::VirtualKeyStates::Down;
  bool fMeta =
      ((args.KeyboardSource().GetKeyState(winrt::Windows::System::VirtualKey::LeftWindows) &
        winrt::Microsoft::UI::Input::VirtualKeyStates::Down) == winrt::Microsoft::UI::Input::VirtualKeyStates::Down) ||
      ((args.KeyboardSource().GetKeyState(winrt::Windows::System::VirtualKey::RightWindows) &
        winrt::Microsoft::UI::Input::VirtualKeyStates::Down) == winrt::Microsoft::UI::Input::VirtualKeyStates::Down);

  if (m_eventEmitter && args.OriginalSource() == Tag() && !args.Handled()) {
    facebook::react::KeyEvent event;
    event.shiftKey = fShift;
    event.ctrlKey = fCtrl;
    event.altKey = fAlt;
    event.metaKey = fMeta;

    event.key = ::Microsoft::ReactNative::FromVirtualKey(
        args.Key(),
        event.shiftKey,
        !!((args.KeyboardSource().GetKeyState(winrt::Windows::System::VirtualKey::CapitalLock) &
            winrt::Microsoft::UI::Input::VirtualKeyStates::Locked) ==
           winrt::Microsoft::UI::Input::VirtualKeyStates::Locked));
    event.code = eventCode;
    m_eventEmitter->onKeyDown(event);
  }

  for (const auto &handledKey : m_props->keyDownEvents) {
    if (handledKey.code == eventCode && handledKey.altKey == fAlt && handledKey.ctrlKey == fCtrl &&
        handledKey.metaKey == fMeta && handledKey.shiftKey == fShift &&
        handledKey.handledEventPhase == facebook::react::HandledEventPhase::Bubbling) {
      // Stop bubbling event if marked as handled from JS
      args.Handled(true);
    }
  }

  base_type::OnKeyDown(args);
}

void ViewComponentView::OnKeyUp(
    const winrt::Microsoft::ReactNative::Composition::Input::KeyRoutedEventArgs &args) noexcept {
  auto eventCode = CodeFromVirtualKey(args.KeyboardSource(), args.Key());
  bool fShift =
      (args.KeyboardSource().GetKeyState(winrt::Windows::System::VirtualKey::Shift) &
       winrt::Microsoft::UI::Input::VirtualKeyStates::Down) == winrt::Microsoft::UI::Input::VirtualKeyStates::Down;
  bool fAlt =
      (args.KeyboardSource().GetKeyState(winrt::Windows::System::VirtualKey::Menu) &
       winrt::Microsoft::UI::Input::VirtualKeyStates::Down) == winrt::Microsoft::UI::Input::VirtualKeyStates::Down;
  bool fCtrl =
      (args.KeyboardSource().GetKeyState(winrt::Windows::System::VirtualKey::Control) &
       winrt::Microsoft::UI::Input::VirtualKeyStates::Down) == winrt::Microsoft::UI::Input::VirtualKeyStates::Down;
  bool fMeta =
      ((args.KeyboardSource().GetKeyState(winrt::Windows::System::VirtualKey::LeftWindows) &
        winrt::Microsoft::UI::Input::VirtualKeyStates::Down) == winrt::Microsoft::UI::Input::VirtualKeyStates::Down) ||
      ((args.KeyboardSource().GetKeyState(winrt::Windows::System::VirtualKey::RightWindows) &
        winrt::Microsoft::UI::Input::VirtualKeyStates::Down) == winrt::Microsoft::UI::Input::VirtualKeyStates::Down);

  if (m_eventEmitter && args.OriginalSource() == Tag()) {
    facebook::react::KeyEvent event;
    event.shiftKey = fShift;
    event.ctrlKey = fCtrl;
    event.altKey = fAlt;
    event.metaKey = fMeta;

    event.key = ::Microsoft::ReactNative::FromVirtualKey(
        args.Key(),
        event.shiftKey,
        !!((args.KeyboardSource().GetKeyState(winrt::Windows::System::VirtualKey::CapitalLock) &
            winrt::Microsoft::UI::Input::VirtualKeyStates::Down) ==
           winrt::Microsoft::UI::Input::VirtualKeyStates::Down));
    event.code = eventCode;
    m_eventEmitter->onKeyUp(event);
  }

  for (const auto &handledKey : m_props->keyUpEvents) {
    if (handledKey.code == eventCode && handledKey.altKey == fAlt && handledKey.ctrlKey == fCtrl &&
        handledKey.metaKey == fMeta && handledKey.shiftKey == fShift &&
        handledKey.handledEventPhase == facebook::react::HandledEventPhase::Bubbling) {
      // Stop bubbling event if marked as handled from JS
      args.Handled(true);
    }
  }

  base_type::OnKeyUp(args);
}

void ViewComponentView::updateLayoutMetrics(
    facebook::react::LayoutMetrics const &layoutMetrics,
    facebook::react::LayoutMetrics const &oldLayoutMetrics) noexcept {
  // Set Position & Size Properties
  if ((layoutMetrics.displayType != m_layoutMetrics.displayType)) {
    OuterVisual().IsVisible(layoutMetrics.displayType != facebook::react::DisplayType::None);
  }
  ensureVisual();
  base_type::updateLayoutMetrics(layoutMetrics, oldLayoutMetrics);
  Visual().Size(
      {layoutMetrics.frame.size.width * layoutMetrics.pointScaleFactor,
       layoutMetrics.frame.size.height * layoutMetrics.pointScaleFactor});

  // Update children container clipping for overflow:hidden
  updateChildrenClippingPath(layoutMetrics, *viewProps(), false);
}

void ViewComponentView::updateChildrenClippingPath(
    facebook::react::LayoutMetrics const &layoutMetrics,
    const facebook::react::ViewProps &viewProps,
    bool addingChildren) noexcept {
  // Views with a custom visual to mount children into should to do their own handling of children clipping path
  if (m_builder && m_builder->VisualToMountChildrenIntoHandler())
    return;

  if (viewProps.getClipsContentToBounds() && (addingChildren || m_children.Size() != 0)) {
    // Create m_childrenContainer on demand (like iOS _containerView pattern)
    // m_childrenContainer is a child of m_visual, placed after border visuals.
    if (!m_childrenContainer) {
      m_childrenContainer = m_compositor.CreateContainerVisual();
#if DEBUG
      m_childrenContainer.Comment(L"ChildrenContainer");
#endif

      // Insert at the end of m_visual's children (after border visuals + existing children)
      // Then move existing children from m_visual into m_childrenContainer
      uint32_t borderCount = 0;
      indexOffsetForBorder(borderCount);

      // Move existing child visuals from m_visual to m_childrenContainer
      for (auto it = m_children.begin(); it != m_children.end(); ++it) {
        if (auto compositionChild = (*it).try_as<ComponentView>()) {
          Visual().as<comp::ContainerVisual>().Children().Remove(compositionChild->OuterVisual());
          m_childrenContainer.Children().InsertAtTop(compositionChild->OuterVisual());
        }
      }

      // Insert m_childrenContainer after border visuals in m_visual
      InsertVisualAt(Visual(), m_childrenContainer, (m_backgroundVisual ? 1 : 0) + borderCount);

      // Use relative sizing so container automatically tracks parent's size
      m_childrenContainer.RelativeSizeAdjustment({1, 1});
    }

    const float scale = layoutMetrics.pointScaleFactor;
    const float viewWidth = layoutMetrics.frame.size.width * scale;
    const float viewHeight = layoutMetrics.frame.size.height * scale;

    // Clip children to view bounds using outer border radii (matches iOS default behavior)
    auto borderMetrics = BorderPrimitive::resolveAndAlignBorderMetrics(layoutMetrics, viewProps);
    winrt::com_ptr<ID2D1PathGeometry> pathGeometry = BorderPrimitive::GenerateRoundedRectPathGeometry(
        m_compositor, borderMetrics.borderRadii, {0, 0, 0, 0}, {0, 0, viewWidth, viewHeight});

    SetClippingPath(m_childrenContainer, pathGeometry.get());
  } else if (m_childrenContainer) {
    // overflow changed from hidden to visible. Keep container, just remove clip.
    m_childrenContainer.Clip(nullptr);
  }
}

void ViewComponentView::prepareForRecycle() noexcept {}

const facebook::react::SharedViewProps &ViewComponentView::viewProps() const noexcept {
  return m_props;
}

winrt::Microsoft::ReactNative::ViewProps ViewComponentView::ViewProps() noexcept {
  return ViewPropsInner();
}

winrt::Microsoft::ReactNative::ViewProps ViewComponentView::ViewPropsInner() noexcept {
  // If we have AbiViewProps, then we dont need to new up a props wrapper
  if (m_builder) {
    const auto &abiViewProps = *std::static_pointer_cast<const ::Microsoft::ReactNative::AbiViewProps>(m_props);
    return abiViewProps.ViewProps();
  }

  return winrt::make<winrt::Microsoft::ReactNative::implementation::ViewProps>(m_props);
}

comp::Visual ViewComponentView::Visual() const noexcept {
  assert(m_visual);
  return m_visual;
}

bool ViewComponentView::focusable() const noexcept {
  return m_props->focusable;
}

std::string ViewComponentView::DefaultControlType() const noexcept {
  return "group";
}

winrt::Windows::Foundation::IInspectable ComponentView::CreateAutomationProvider() noexcept {
  Assert(!m_innerAutomationProvider);
  m_innerAutomationProvider =
      winrt::make_self<winrt::Microsoft::ReactNative::implementation::CompositionDynamicAutomationProvider>(
          *get_strong());
  return *m_innerAutomationProvider;
}

const winrt::com_ptr<winrt::Microsoft::ReactNative::implementation::CompositionDynamicAutomationProvider>
    &ComponentView::InnerAutomationProvider() const noexcept {
  return m_innerAutomationProvider;
}

bool IntersectRect(RECT *prcDst, const RECT &prcSrc1, const RECT &prcSrc2) {
  prcDst->left = std::max(prcSrc1.left, prcSrc2.left);
  prcDst->right = std::min(prcSrc1.right, prcSrc2.right);

  if (prcDst->left < prcDst->right) {
    prcDst->top = std::max(prcSrc1.top, prcSrc2.top);
    prcDst->bottom = std::min(prcSrc1.bottom, prcSrc2.bottom);

    if (prcDst->top < prcDst->bottom) {
      return true;
    }
  }

  prcDst->left = prcDst->top = prcDst->right = prcDst->bottom = 0;
  return false;
}

winrt::Microsoft::ReactNative::implementation::ClipState ComponentView::getClipState() noexcept {
  if (!m_parent) {
    return winrt::Microsoft::ReactNative::implementation::ClipState::FullyClipped;
  }

  RECT intersection;
  const auto parentRect =
      winrt::get_self<winrt::Microsoft::ReactNative::implementation::ComponentView>(m_parent)->getClientRect();
  const auto clientRect = getClientRect();

  IntersectRect(&intersection, parentRect, clientRect);

  if (intersection == clientRect) {
    return m_parent.as<winrt::Microsoft::ReactNative::Composition::implementation::ComponentView>()->getClipState();
  }

  if (((intersection.right - intersection.left) == 0) && ((intersection.bottom - intersection.top) == 0)) {
    return winrt::Microsoft::ReactNative::implementation::ClipState::FullyClipped;
  }

  if (m_parent.as<winrt::Microsoft::ReactNative::Composition::implementation::ComponentView>()->getClipState() ==
      winrt::Microsoft::ReactNative::implementation::ClipState::FullyClipped) {
    return winrt::Microsoft::ReactNative::implementation::ClipState::FullyClipped;
  }

  return winrt::Microsoft::ReactNative::implementation::ClipState::PartialClip;
}

} // namespace winrt::Microsoft::ReactNative::Composition::implementation

namespace winrt::Microsoft::ReactNative::implementation {

winrt::Microsoft::ReactNative::ComponentView lastDeepChild(
    const winrt::Microsoft::ReactNative::ComponentView &view) noexcept {
  auto current = view;
  while (current) {
    auto children = current.Children();
    if (children.Size() == 0)
      break;
    current = children.GetAt(children.Size() - 1);
  }
  return current;
}

// Walks the tree calling the function fn on each node.
// If fn returns true, then walkTree stops iterating over the tree, and returns true.
// If the tree walk completes without fn returning true, then walkTree returns false.
bool walkTree(
    const winrt::Microsoft::ReactNative::ComponentView &view,
    bool forward,
    Mso::Functor<bool(const winrt::Microsoft::ReactNative::ComponentView &)> &fn) noexcept {
  if (forward) {
    if (fn(view)) {
      return true;
    }

    auto children = view.Children();
    for (auto it = children.begin(); it != children.end(); ++it) {
      return walkTree(*it, forward, fn);
    }

    auto current = view;
    auto parent = current.Parent();
    while (parent) {
      auto parentsChildren = parent.Children();
      auto itNextView = std::find(parentsChildren.begin(), parentsChildren.end(), current);
      assert(itNextView != parentsChildren.end());
      ++itNextView;
      if (itNextView != parentsChildren.end()) {
        return walkTree(*itNextView, true, fn);
      }
      current = parent;
      parent = current.Parent();
    }

  } else {
    auto current = view;
    auto parent = current.Parent();
    while (parent) {
      auto parentsChildren = parent.Children();
      uint32_t index;
      bool success = parent.Children().IndexOf(current, index);
      assert(success);
      if (index > 0) {
        auto lastChild = lastDeepChild(parent.Children().GetAt(index - 1));
        if (fn(lastChild))
          return true;
        return walkTree(lastChild, false, fn);
      }

      if (fn(parent)) {
        return true;
      }
      current = parent;
      parent = current.Parent();
    }
  }
  return false;
}

} // namespace winrt::Microsoft::ReactNative::implementation
