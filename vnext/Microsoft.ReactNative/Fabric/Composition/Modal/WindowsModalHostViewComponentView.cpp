// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#pragma once

#include "WindowsModalHostViewComponentView.h"

#include "../../../codegen/react/components/rnwcore/ModalHostView.g.h"
#include <ComponentView.Experimental.interop.h>
#include <dwmapi.h>
#include <winrt/Microsoft.UI.Content.h>
#include <winrt/Microsoft.UI.Input.h>
#include <winrt/Microsoft.UI.Windowing.h>
#include <winrt/Microsoft.UI.interop.h>

namespace winrt::Microsoft::ReactNative::Composition::implementation {

static winrt::Windows::UI::Color CompositeOverOpaqueBackground(
    const winrt::Windows::UI::Color &foreground,
    const winrt::Windows::UI::Color &background) noexcept {
  const uint32_t alpha = foreground.A;
  const uint32_t inverseAlpha = 0xFF - alpha;
  const auto compositeChannel = [alpha, inverseAlpha](uint8_t foregroundChannel, uint8_t backgroundChannel) {
    return static_cast<uint8_t>((foregroundChannel * alpha + backgroundChannel * inverseAlpha + 0x7F) / 0xFF);
  };

  return {
      0xFF,
      compositeChannel(foreground.R, background.R),
      compositeChannel(foreground.G, background.G),
      compositeChannel(foreground.B, background.B)};
}

struct ModalHostState
    : winrt::implements<ModalHostState, winrt::Microsoft::ReactNative::Composition::IPortalStateData> {
  ModalHostState(winrt::Microsoft::ReactNative::LayoutConstraints layoutConstraints, float scaleFactor)
      : m_layoutConstraints(layoutConstraints), m_pointScaleFactor(scaleFactor) {}

  winrt::Microsoft::ReactNative::LayoutConstraints LayoutConstraints() const noexcept {
    return m_layoutConstraints;
  }

  float PointScaleFactor() const noexcept {
    return m_pointScaleFactor;
  }

 private:
  float m_pointScaleFactor{1.0f};
  winrt::Microsoft::ReactNative::LayoutConstraints m_layoutConstraints;
};

struct ModalHostView : public winrt::implements<ModalHostView, winrt::Windows::Foundation::IInspectable>,
                       ::Microsoft::ReactNativeSpecs::BaseModalHostView<ModalHostView> {
  ~ModalHostView() {
    UnsubscribeFromThemeChanges();

    if (m_popUp) {
      // Unregister closing event handler
      if (m_appWindowClosingToken) {
        m_rnWindow.AppWindow().Closing(m_appWindowClosingToken);
        m_appWindowClosingToken = {};
      }

      // Reset topWindowID before destroying
      if (m_prevWindowID) {
        winrt::Microsoft::ReactNative::ReactCoreInjection::SetTopLevelWindowId(
            m_reactContext.Properties().Handle(), m_prevWindowID);
        m_prevWindowID = 0;
      }

      // Hide popup
      if (m_popUp.IsVisible()) {
        m_popUp.Hide();
      }

      // Destroy AppWindow this automatically resumes parent window to receive inputs
      if (m_rnWindow.AppWindow()) {
        m_rnWindow.Close();
        m_rnWindow = nullptr;
      }

      // Bring parent window to foreground
      if (m_parentHwnd) {
        SetForegroundWindow(m_parentHwnd);
        SetFocus(m_parentHwnd);
      }

      // Close bridge
      m_popUp.Close();
      m_popUp = nullptr;
    }
  }

  void InitializePortalViewComponent(
      const winrt::Microsoft::ReactNative::Composition::PortalComponentView &portalComponentView) noexcept {
    m_reactContext = portalComponentView.ReactContext();

    portalComponentView.Mounted([](const auto & /*sender*/, const auto &view) {
      view.UserData().template as<ModalHostView>()->OnMounted(view);
    });
    portalComponentView.Unmounted([](const auto & /*sender*/, const auto &view) {
      view.UserData().template as<ModalHostView>()->OnUnmounted(view);
    });
  }

  void UpdateProps(
      const winrt::Microsoft::ReactNative::ComponentView &view,
      const winrt::com_ptr<::Microsoft::ReactNativeSpecs::ModalHostViewProps> &newProps,
      const winrt::com_ptr<::Microsoft::ReactNativeSpecs::ModalHostViewProps> &oldProps) noexcept override {
    // Store the props locally
    m_localProps = newProps;

    const auto &oldViewProps = *oldProps;
    const auto &newViewProps = *newProps;

    if (!oldProps || newViewProps.visible != oldViewProps.visible) {
      if (newProps->visible.value_or(true)) {
        m_visible = true;
        // We do not immediately show the window, since we want to resize/position
        // the window based on the layout metrics before we show it
        QueueShow(view);
      } else {
        m_visible = false;
        HideWindow();
      }
    }

    // Update Title if changed and AppWindow exists
    if (m_rnWindow && (!oldProps || newViewProps.title != oldViewProps.title)) {
      // Use empty string if title is not set
      winrt::hstring titleValue =
          newViewProps.title.has_value() ? winrt::to_hstring(newViewProps.title.value()) : winrt::hstring();
      m_rnWindow.AppWindow().Title(titleValue);
    }

    if (m_rnWindow &&
        (newViewProps.hideTitleBar != oldViewProps.hideTitleBar ||
         newViewProps.hideBorder != oldViewProps.hideBorder)) {
      UpdateTitleBarAndBorder();
      // The maximum size leaves room for the title bar and borders
      UpdateConstraints();
      // The window keeps its outer size, so fit its client area to the content again
      AdjustWindowSizeToContent(view);
    }

    ::Microsoft::ReactNativeSpecs::BaseModalHostView<ModalHostView>::UpdateProps(view, newProps, oldProps);
  }

  void QueueShow(const winrt::Microsoft::ReactNative::ComponentView &view) noexcept {
    if (m_showQueued)
      return;
    m_showQueued = true;

    m_reactContext.UIDispatcher().Post([wkThis = get_weak(), wkView = winrt::weak_ref(view)]() {
      if (auto strongThis = wkThis.get()) {
        strongThis->m_showQueued = false;

        if (!strongThis->m_visible) {
          return;
        }
        if (auto v = wkView.get()) {
          strongThis->ShowOnUIThread(v);
        }
      }
    });
  }

  void UpdateState(
      const winrt::Microsoft::ReactNative::ComponentView & /*view*/,
      const winrt::Microsoft::ReactNative::IComponentState &newState) noexcept override {
    m_state = newState;
  }

  void MountChildComponentView(
      const winrt::Microsoft::ReactNative::ComponentView & /*view*/,
      const winrt::Microsoft::ReactNative::MountChildComponentViewArgs &args) noexcept override {
    AdjustWindowSize(args.Child().LayoutMetrics());
    assert(!m_childLayoutMetricsToken);
    m_childLayoutMetricsToken = args.Child().LayoutMetricsChanged(
        [wkThis = get_weak()](
            auto &sender, const winrt::Microsoft::ReactNative::LayoutMetricsChangedArgs &layoutMetricsChangedArgs) {
          if (auto strongThis = wkThis.get()) {
            strongThis->AdjustWindowSize(layoutMetricsChangedArgs.NewLayoutMetrics());
          }
        });
  }

  void UnmountChildComponentView(
      const winrt::Microsoft::ReactNative::ComponentView & /*view*/,
      const winrt::Microsoft::ReactNative::UnmountChildComponentViewArgs &args) noexcept override {
    assert(m_childLayoutMetricsToken);
    args.Child().LayoutMetricsChanged(m_childLayoutMetricsToken);
    m_childLayoutMetricsToken.value = 0;
  }

 private:
  void OnMounted(const winrt::Microsoft::ReactNative::ComponentView &view) noexcept {
    SubscribeToThemeChanges(view);
    m_mounted = true;
    if (m_visible) {
      QueueShow(view);
    }
  }

  void OnUnmounted(const winrt::Microsoft::ReactNative::ComponentView & /*view*/) noexcept {
    UnsubscribeFromThemeChanges();
    m_mounted = false;
  }

  void SubscribeToThemeChanges(const winrt::Microsoft::ReactNative::ComponentView &view) noexcept {
    UnsubscribeFromThemeChanges();

    auto themeSource = view.Parent().as<winrt::Microsoft::ReactNative::Composition::ComponentView>();
    m_themeSource = winrt::make_weak(themeSource);
    m_theme = themeSource.Theme();
    const auto themeSubscriptionGeneration = m_themeSubscriptionGeneration;
    m_themeChangedToken = themeSource.ThemeChanged([wkThis = get_weak(), themeSubscriptionGeneration](
                                                       const winrt::Windows::Foundation::IInspectable &sender,
                                                       const winrt::Windows::Foundation::IInspectable & /*args*/) {
      auto theme = sender.as<winrt::Microsoft::ReactNative::Composition::ComponentView>().Theme();
      if (auto strongThis = wkThis.get()) {
        strongThis->m_reactContext.UIDispatcher().Post([wkThis, theme, themeSubscriptionGeneration]() {
          if (auto strongThis = wkThis.get()) {
            if (strongThis->m_themeSubscriptionGeneration != themeSubscriptionGeneration) {
              return;
            }
            strongThis->m_theme = theme;
            strongThis->UpdateTitleBarColors();
          }
        });
      }
    });
  }

  void UnsubscribeFromThemeChanges() noexcept {
    if (m_themeChangedToken) {
      if (auto themeSource = m_themeSource.get()) {
        themeSource.ThemeChanged(m_themeChangedToken);
      }
      m_themeChangedToken = {};
    }
    m_themeSource = {};
    m_theme = nullptr;
    ++m_themeSubscriptionGeneration;
  }

  void AdjustWindowSizeToContent(const winrt::Microsoft::ReactNative::ComponentView &view) noexcept {
    auto children = view.as<winrt::Microsoft::ReactNative::Composition::PortalComponentView>().ContentRoot().Children();
    if (children.Size()) {
      AdjustWindowSize(children.GetAt(0).LayoutMetrics());
    }
  }

  void AdjustWindowSize(const winrt::Microsoft::ReactNative::LayoutMetrics &layoutMetrics) noexcept {
    if (!m_rnWindow) {
      return;
    }

    if (layoutMetrics.Frame.Width == 0 && layoutMetrics.Frame.Height == 0) {
      return;
    }

    // Calculate physical pixels from DIPs
    int32_t clientWidthPx = static_cast<int32_t>(layoutMetrics.Frame.Width * layoutMetrics.PointScaleFactor);
    int32_t clientHeightPx = static_cast<int32_t>(layoutMetrics.Frame.Height * layoutMetrics.PointScaleFactor);

    // Ensure minimum size for the window
    clientWidthPx = std::max(100, clientWidthPx);
    clientHeightPx = std::max(100, clientHeightPx);

    // Size the client area directly
    m_rnWindow.AppWindow().ResizeClient({clientWidthPx, clientHeightPx});

    // ResizeClient works out the frame from the window's styles, which keep the caption when the title bar is hidden,
    // so correct the outer size by whatever difference is left in the client area
    RECT clientRect{};
    if (GetClientRect(GetWindowFromWindowId(m_rnWindow.AppWindow().Id()), &clientRect) &&
        (clientRect.right != clientWidthPx || clientRect.bottom != clientHeightPx)) {
      const auto size = m_rnWindow.AppWindow().Size();
      m_rnWindow.AppWindow().Resize(
          {size.Width + clientWidthPx - clientRect.right, size.Height + clientHeightPx - clientRect.bottom});
    }

    // Center the window on its parent
    RECT parentRC;
    GetWindowRect(m_parentHwnd, &parentRC);
    auto outerSize = m_rnWindow.AppWindow().Size();

    int32_t xCor = parentRC.left + (parentRC.right - parentRC.left - outerSize.Width) / 2;
    int32_t yCor = parentRC.top + (parentRC.bottom - parentRC.top - outerSize.Height) / 2;

    // Keep the whole window, including its title bar, within the work area
    const RECT workArea = GetParentWorkArea();
    xCor = std::max<int32_t>(workArea.left, std::min<int32_t>(xCor, workArea.right - outerSize.Width));
    yCor = std::max<int32_t>(workArea.top, std::min<int32_t>(yCor, workArea.bottom - outerSize.Height));

    m_rnWindow.AppWindow().Move({xCor, yCor});
  };

  // The work area of the monitor that the parent window is on, in physical pixels
  RECT GetParentWorkArea() const noexcept {
    MONITORINFO monitorInfo{};
    monitorInfo.cbSize = sizeof(monitorInfo);
    GetMonitorInfo(MonitorFromWindow(m_parentHwnd, MONITOR_DEFAULTTONEAREST), &monitorInfo);
    return monitorInfo.rcWork;
  }

  // How much larger the modal's window is than its client area, in physical pixels. Measured, as the window's styles
  // are the same with and without a title bar.
  SIZE GetNonClientSize() const noexcept {
    const auto hwnd = GetWindowFromWindowId(m_rnWindow.AppWindow().Id());
    RECT windowRect{};
    RECT clientRect{};
    GetWindowRect(hwnd, &windowRect);
    GetClientRect(hwnd, &clientRect);
    if (clientRect.right > 0 && clientRect.bottom > 0) {
      return {
          windowRect.right - windowRect.left - clientRect.right,
          windowRect.bottom - windowRect.top - clientRect.bottom};
    }

    // Before the window is first sized there is nothing to measure, so derive it from the styles. With the title bar
    // hidden this includes the caption, which only leaves the content a little less room.
    RECT frame{};
    AdjustWindowRectExForDpi(
        &frame,
        static_cast<DWORD>(GetWindowLongPtr(hwnd, GWL_STYLE)),
        FALSE /*bMenu*/,
        static_cast<DWORD>(GetWindowLongPtr(hwnd, GWL_EXSTYLE)),
        GetDpiForWindow(hwnd));
    return {frame.right - frame.left, frame.bottom - frame.top};
  }

  void ShowOnUIThread(const winrt::Microsoft::ReactNative::ComponentView &view) {
    if (!m_mounted)
      return;

    EnsureModalCreated(view);

    if (m_popUp) {
      m_popUp.Show();

      // WASDK BUG: InputFocusNavigationHost::GetForSiteBridge fails on a DesktopPopupSiteBridge
      // https://github.com/microsoft/react-native-windows/issues/14604
      /*
      auto navHost = winrt::Microsoft::UI::Input::InputFocusNavigationHost::GetForSiteBridge(
          m_popUp.as<winrt::Microsoft::UI::Content::IContentSiteBridge>());
      auto result = navHost.NavigateFocus(winrt::Microsoft::UI::Input::FocusNavigationRequest::Create(
          winrt::Microsoft::UI::Input::FocusNavigationReason::First));
      */

      // dispatch onShow event
      if (auto eventEmitter = EventEmitter()) {
        eventEmitter->onShow({});
      }
    }
  }

  /*
  HideWindow called on visible=false
  unmounts the modal window using onDismiss event
  */
  void HideWindow() noexcept {
    // Hide popup
    if (m_popUp) {
      m_popUp.Hide();
    }

    // Restore message routing to parent
    if (m_prevWindowID) {
      winrt::Microsoft::ReactNative::ReactCoreInjection::SetTopLevelWindowId(
          m_reactContext.Properties().Handle(), m_prevWindowID);
    }

    // Bring parent window to foreground
    if (m_parentHwnd) {
      SetForegroundWindow(m_parentHwnd);
      SetFocus(m_parentHwnd);
    }

    // Dispatch onDismiss event
    if (auto eventEmitter = EventEmitter()) {
      eventEmitter->onDismiss({});
    }
  }

  void UpdateTitleBarAndBorder() noexcept {
    if (!m_rnWindow) {
      return;
    }

    auto overlappedPresenter = winrt::Microsoft::UI::Windowing::OverlappedPresenter::Create();

    // Configure presenter for modal behavior
    overlappedPresenter.IsModal(true);

    // modal should only have close button
    overlappedPresenter.IsMinimizable(false);
    overlappedPresenter.IsMaximizable(false);

    // Apply the presenter to the window
    m_rnWindow.AppWindow().SetPresenter(overlappedPresenter);

    // We only hide the borders if the titlebar is also hidden.
    const bool hideBorders = m_localProps->hideTitleBar.value_or(false) && m_localProps->hideBorder.value_or(false);

    auto titleBar = m_rnWindow.AppWindow().TitleBar();
    titleBar.ResetToDefault();
    overlappedPresenter.IsResizable(false);

    overlappedPresenter.SetBorderAndTitleBar(!hideBorders, !m_localProps->hideTitleBar.value_or(false));

    auto hwnd = GetWindowFromWindowId(m_rnWindow.AppWindow().Id());

    if (hideBorders) {
      const DWMNCRENDERINGPOLICY ncPolicy = DWMNCRP_DISABLED;
      ::DwmSetWindowAttribute(hwnd, DWMWA_NCRENDERING_POLICY, &ncPolicy, sizeof(ncPolicy));

      const DWM_WINDOW_CORNER_PREFERENCE cornerPref = DWMWCP_DEFAULT;
      ::DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &cornerPref, sizeof(cornerPref));

      const COLORREF zeroColor = 0;
      ::DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &zeroColor, sizeof(zeroColor));
      ::DwmSetWindowAttribute(hwnd, DWMWA_CAPTION_COLOR, &zeroColor, sizeof(zeroColor));
      ::DwmSetWindowAttribute(hwnd, DWMWA_TEXT_COLOR, &zeroColor, sizeof(zeroColor));
    } else {
      const DWMNCRENDERINGPOLICY ncPolicy = DWMNCRP_USEWINDOWSTYLE;
      ::DwmSetWindowAttribute(hwnd, DWMWA_NCRENDERING_POLICY, &ncPolicy, sizeof(ncPolicy));

      const DWM_WINDOW_CORNER_PREFERENCE cornerPref = DWMWCP_DEFAULT;
      ::DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &cornerPref, sizeof(cornerPref));

      const COLORREF zeroColor = DWMWA_COLOR_DEFAULT;
      ::DwmSetWindowAttribute(hwnd, DWMWA_BORDER_COLOR, &zeroColor, sizeof(zeroColor));
      ::DwmSetWindowAttribute(hwnd, DWMWA_CAPTION_COLOR, &zeroColor, sizeof(zeroColor));
      ::DwmSetWindowAttribute(hwnd, DWMWA_TEXT_COLOR, &zeroColor, sizeof(zeroColor));

      titleBar.IconShowOptions(winrt::Microsoft::UI::Windowing::IconShowOptions::HideIconAndSystemMenu);
    }

    UpdateTitleBarColors();
  }

  void UpdateTitleBarColors() noexcept {
    if (!m_rnWindow || !m_theme || !m_localProps || m_localProps->hideTitleBar.value_or(false) ||
        !winrt::Microsoft::UI::Windowing::AppWindowTitleBar::IsCustomizationSupported()) {
      return;
    }

    winrt::Windows::UI::Color background;
    winrt::Windows::UI::Color activeForeground;
    winrt::Windows::UI::Color inactiveForeground;
    winrt::Windows::UI::Color buttonHoverBackground;
    winrt::Windows::UI::Color buttonPressedBackground;
    winrt::Windows::UI::Color buttonPressedForeground;
    if (!m_theme.TryGetPlatformColor(L"SolidBackgroundFillColorBase", background) ||
        !m_theme.TryGetPlatformColor(L"TextFillColorPrimary", activeForeground) ||
        !m_theme.TryGetPlatformColor(L"TextFillColorSecondary", inactiveForeground) ||
        !m_theme.TryGetPlatformColor(L"ControlFillColorSecondary", buttonHoverBackground) ||
        !m_theme.TryGetPlatformColor(L"ControlFillColorTertiary", buttonPressedBackground) ||
        !m_theme.TryGetPlatformColor(L"ButtonForegroundPressed", buttonPressedForeground)) {
      return;
    }

    // AppWindowTitleBar ignores alpha, so resolve RNW's translucent semantic text colors to opaque colors first.
    background.A = 0xFF;
    activeForeground = CompositeOverOpaqueBackground(activeForeground, background);
    inactiveForeground = CompositeOverOpaqueBackground(inactiveForeground, background);
    buttonHoverBackground = CompositeOverOpaqueBackground(buttonHoverBackground, background);
    buttonPressedBackground = CompositeOverOpaqueBackground(buttonPressedBackground, background);
    buttonPressedForeground = CompositeOverOpaqueBackground(buttonPressedForeground, buttonPressedBackground);

    auto titleBar = m_rnWindow.AppWindow().TitleBar();
    titleBar.ForegroundColor(activeForeground);
    titleBar.BackgroundColor(background);
    titleBar.InactiveForegroundColor(inactiveForeground);
    titleBar.InactiveBackgroundColor(background);
    titleBar.ButtonForegroundColor(activeForeground);
    titleBar.ButtonBackgroundColor(background);
    titleBar.ButtonHoverForegroundColor(activeForeground);
    titleBar.ButtonHoverBackgroundColor(buttonHoverBackground);
    titleBar.ButtonPressedForegroundColor(buttonPressedForeground);
    titleBar.ButtonPressedBackgroundColor(buttonPressedBackground);
    titleBar.ButtonInactiveForegroundColor(inactiveForeground);
    titleBar.ButtonInactiveBackgroundColor(background);
  }

  // creates a new modal window
  void EnsureModalCreated(const winrt::Microsoft::ReactNative::ComponentView &view) {
    if (m_popUp) {
      return;
    }
    // get the root hwnd
    m_prevWindowID =
        winrt::Microsoft::ReactNative::ReactCoreInjection::GetTopLevelWindowId(view.ReactContext().Properties());

    m_parentHwnd =
        view.as<::Microsoft::ReactNative::Composition::Experimental::IComponentViewInterop>()->GetHwndForParenting();

    auto portal = view.as<winrt::Microsoft::ReactNative::Composition::PortalComponentView>();
    m_popUp = winrt::Microsoft::UI::Content::DesktopPopupSiteBridge::Create(
        portal.Parent()
            .as<winrt::Microsoft::ReactNative::Composition::ComponentView>()
            .Root()
            .ReactNativeIsland()
            .Island());

    // Get AppWindow and configure presenter
    m_rnWindow = winrt::Microsoft::ReactNative::ReactNativeWindow::CreateFromContentSiteBridgeAndIsland(
        m_popUp, winrt::Microsoft::ReactNative::ReactNativeIsland::CreatePortal(portal));
    m_rnWindow.ResizePolicy(winrt::Microsoft::ReactNative::ContentSizePolicy::None);

    UpdateTitleBarAndBorder();

    // Set initial title using the stored local props
    if (m_localProps && m_localProps->title.has_value()) {
      winrt::hstring titleValue = winrt::to_hstring(m_localProps->title.value());
      m_rnWindow.AppWindow().Title(titleValue);
    } else {
      m_rnWindow.AppWindow().Title(L""); // Empty title if not provided
    }

    // Handle close request ('X' button)
    m_appWindowClosingToken =
        m_rnWindow.AppWindow().Closing([wkThis = get_weak()](
                                           const winrt::Microsoft::UI::Windowing::AppWindow & /*sender*/,
                                           const winrt::Microsoft::UI::Windowing::AppWindowClosingEventArgs &args) {
          args.Cancel(true); // Prevent default close
          if (auto strongThis = wkThis.get()) {
            // Dispatch onRequestClose event
            if (auto eventEmitter = strongThis->EventEmitter()) {
              eventEmitter->onRequestClose({});
            }
          }
        });

    // set the top-level windows as the new hwnd
    winrt::Microsoft::ReactNative::ReactCoreInjection::SetTopLevelWindowId(
        view.ReactContext().Properties(),
        reinterpret_cast<uint64_t>(winrt::Microsoft::UI::GetWindowFromWindowId(m_popUp.WindowId())));

    // WASDK BUG: InputFocusNavigationHost::GetForSiteBridge fails on a DesktopPopupSiteBridge
    // https://github.com/microsoft/react-native-windows/issues/14604
    /*
    auto navHost = winrt::Microsoft::UI::Input::InputFocusNavigationHost::GetForSiteBridge(
        m_popUp.as<winrt::Microsoft::UI::Content::IContentSiteBridge>());
    m_departFocusToken = navHost.DepartFocusRequested(
        [wkView = winrt::make_weak(view)](
            const auto &sender, const winrt::Microsoft::UI::Input::FocusNavigationRequestEventArgs &args) {
          if (auto strongView = wkView.get()) {
            TrySetFocus(strongView.Parent());
          }
        });
        */

    m_islandStateChangedToken = m_rnWindow.ReactNativeIsland().Island().StateChanged(
        [weakThis = get_weak()](
            winrt::Microsoft::UI::Content::ContentIsland const &island,
            winrt::Microsoft::UI::Content::ContentIslandStateChangedEventArgs const &args) {
          if (auto pThis = weakThis.get()) {
            if (args.DidRasterizationScaleChange() || args.DidLayoutDirectionChange()) {
              pThis->UpdateConstraints();
            }
          }
        });

    UpdateConstraints();

    AdjustWindowSizeToContent(view);
  }

  void UpdateConstraints() noexcept {
    auto displayArea = winrt::Microsoft::UI::Windowing::DisplayArea::GetFromDisplayId(
        m_popUp.SiteView().EnvironmentView().DisplayId());
    auto workArea = displayArea.WorkArea();

    float scale = m_rnWindow.ReactNativeIsland().Island().RasterizationScale();

    winrt::Microsoft::ReactNative::LayoutConstraints constraints;
    constraints.MinimumSize = {0, 0};
    // Constrain the size of the modal to its parent window, so it never spills past the app, and to what fits in the
    // work area along with the modal's own title bar and borders. Without a parent window, fall back to 90% of the
    // screen size.
    RECT parentClientRect;
    if (m_parentHwnd && GetClientRect(m_parentHwnd, &parentClientRect) && parentClientRect.right > 0 &&
        parentClientRect.bottom > 0) {
      const RECT parentWorkArea = GetParentWorkArea();
      const SIZE nonClientSize = GetNonClientSize();
      constraints.MaximumSize = {
          std::min(parentClientRect.right, parentWorkArea.right - parentWorkArea.left - nonClientSize.cx) / scale,
          std::min(parentClientRect.bottom, parentWorkArea.bottom - parentWorkArea.top - nonClientSize.cy) / scale};
    } else {
      constraints.MaximumSize = {
          static_cast<float>((workArea.Width / scale) * 0.9), static_cast<float>((workArea.Height / scale) * 0.9)};
    }
    constraints.LayoutDirection = winrt::Microsoft::ReactNative::LayoutDirection::Undefined;

    auto layoutDirection = m_rnWindow.ReactNativeIsland().Island().LayoutDirection();
    if (layoutDirection == winrt::Microsoft::UI::Content::ContentLayoutDirection::LeftToRight)
      constraints.LayoutDirection = winrt::Microsoft::ReactNative::LayoutDirection::LeftToRight;
    else if (layoutDirection == winrt::Microsoft::UI::Content::ContentLayoutDirection::RightToLeft)
      constraints.LayoutDirection = winrt::Microsoft::ReactNative::LayoutDirection::RightToLeft;

    // By setting a custom contraint here the behavior of the modal slightly changes.
    // When no constraint is set (maxSize is std::numeric_limits<Float>::infinity()), yoga will layout the content to a
    // desired size If we provide a specific max size, then contents with a flex:1 will expand to fill that size. We
    // might want to provide a windows specific property to control this behavior.
    m_state.UpdateState(winrt::make<ModalHostState>(constraints, scale));
  }

  static void TrySetFocus(const winrt::Microsoft::ReactNative::ComponentView &view) {
    auto focusController = winrt::Microsoft::UI::Input::InputFocusController::GetForIsland(
        view.as<winrt::Microsoft::ReactNative::Composition::ComponentView>().Root().ReactNativeIsland().Island());
    focusController.TrySetFocus();
  }

  ReactContext m_reactContext{nullptr};
  HWND m_parentHwnd{nullptr};
  uint64_t m_prevWindowID;
  bool m_showQueued{false};
  bool m_visible{false};
  bool m_mounted{false};
  winrt::event_token m_islandStateChangedToken;
  winrt::Microsoft::UI::Input::InputFocusNavigationHost::DepartFocusRequested_revoker m_departFocusRevoker;
  winrt::event_token m_departFocusToken;
  winrt::event_token m_childLayoutMetricsToken;
  winrt::Microsoft::ReactNative::IComponentState m_state{nullptr};
  winrt::Microsoft::ReactNative::ReactNativeWindow m_rnWindow{nullptr};
  winrt::Microsoft::UI::Content::DesktopPopupSiteBridge m_popUp{nullptr};
  winrt::event_token m_appWindowClosingToken;
  winrt::weak_ref<winrt::Microsoft::ReactNative::Composition::ComponentView> m_themeSource;
  winrt::event_token m_themeChangedToken;
  uint64_t m_themeSubscriptionGeneration{0};
  winrt::Microsoft::ReactNative::Composition::Theme m_theme{nullptr};
  winrt::com_ptr<::Microsoft::ReactNativeSpecs::ModalHostViewProps> m_localProps{nullptr};
};

void RegisterWindowsModalHostNativeComponent(
    winrt::Microsoft::ReactNative::IReactPackageBuilder const &packageBuilder) noexcept {
  ::Microsoft::ReactNativeSpecs::RegisterModalHostViewNativeComponent<ModalHostView>(
      packageBuilder,
      [](const winrt::Microsoft::ReactNative::Composition::IReactCompositionViewComponentBuilder &builder) {
        builder.SetPortalComponentViewInitializer(
            [](const winrt::Microsoft::ReactNative::Composition::PortalComponentView &portalComponentView) noexcept {
              auto userData = winrt::make_self<ModalHostView>();
              userData->InitializePortalViewComponent(portalComponentView);
              portalComponentView.UserData(*userData);
            });
      });
}

} // namespace winrt::Microsoft::ReactNative::Composition::implementation
