
// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#pragma once

#include "Composition.WindowsTextInputComponentView.g.h"
#include <ComponentView.Experimental.interop.h>
#include <Fabric/AbiTextInputShadowNode.h>
#include <ReactContext.h>
#include <Windows.Graphics.DirectX.Direct3D11.interop.h>
#include <richedit.h>
#include <textserv.h>
#include <windows.ui.composition.interop.h>
#include <winrt/Windows.UI.Composition.h>
#include <unordered_map>
#include "../ComponentView.h"
#include "../CompositionHelpers.h"
#include "../CompositionViewComponentView.h"
#include "WindowsTextInputProps.h"
#include "WindowsTextInputShadowNode.h"

namespace winrt::Microsoft::ReactNative::Composition::implementation {
struct CompTextHost;

struct WindowsTextInputComponentView
    : public WindowsTextInputComponentViewT<
          WindowsTextInputComponentView,
          ViewComponentView,
          ::Microsoft::ReactNative::Composition::Experimental::ITextInputComponentInterop> {
  friend CompTextHost;

  using Super = WindowsTextInputComponentViewT<
      WindowsTextInputComponentView,
      ViewComponentView,
      ::Microsoft::ReactNative::Composition::Experimental::ITextInputComponentInterop>;
  [[nodiscard]] static winrt::Microsoft::ReactNative::ComponentView Create(
      const winrt::Microsoft::ReactNative::Composition::Experimental::ICompositionContext &compContext,
      facebook::react::Tag tag,
      winrt::Microsoft::ReactNative::ReactContext const &reactContext) noexcept;

  void MountChildComponentView(
      const winrt::Microsoft::ReactNative::ComponentView &childComponentView,
      uint32_t index) noexcept override;
  void UnmountChildComponentView(
      const winrt::Microsoft::ReactNative::ComponentView &childComponentView,
      uint32_t index) noexcept override;
  void updateProps(facebook::react::Props::Shared const &props, facebook::react::Props::Shared const &oldProps) noexcept
      override;
  void updateState(facebook::react::State::Shared const &state, facebook::react::State::Shared const &oldState) noexcept
      override;
  void updateLayoutMetrics(
      facebook::react::LayoutMetrics const &layoutMetrics,
      facebook::react::LayoutMetrics const &oldLayoutMetrics) noexcept override;
  void FinalizeUpdates(winrt::Microsoft::ReactNative::ComponentViewUpdateMask updateMask) noexcept override;
  static facebook::react::SharedViewProps defaultProps() noexcept;
  const facebook::react::WindowsTextInputProps &windowsTextInputProps() const noexcept;
  void HandleCommand(const winrt::Microsoft::ReactNative::HandleCommandArgs &args) noexcept override;
  void OnRenderingDeviceLost() noexcept override;
  void onLostFocus(const winrt::Microsoft::ReactNative::Composition::Input::RoutedEventArgs &args) noexcept override;
  void onGotFocus(const winrt::Microsoft::ReactNative::Composition::Input::RoutedEventArgs &args) noexcept override;
  std::string DefaultControlType() const noexcept override;
  std::string DefaultAccessibleName() const noexcept override;
  std::string DefaultHelpText() const noexcept override;
  void onThemeChanged() noexcept override;
  void OnPointerPressed(
      const winrt::Microsoft::ReactNative::Composition::Input::PointerRoutedEventArgs &args) noexcept override;
  void OnPointerReleased(
      const winrt::Microsoft::ReactNative::Composition::Input::PointerRoutedEventArgs &args) noexcept override;
  void OnPointerMoved(
      const winrt::Microsoft::ReactNative::Composition::Input::PointerRoutedEventArgs &args) noexcept override;
  void OnPointerWheelChanged(
      const winrt::Microsoft::ReactNative::Composition::Input::PointerRoutedEventArgs &args) noexcept override;

  void OnKeyDown(const winrt::Microsoft::ReactNative::Composition::Input::KeyRoutedEventArgs &args) noexcept override;
  void OnKeyUp(const winrt::Microsoft::ReactNative::Composition::Input::KeyRoutedEventArgs &args) noexcept override;
  void OnCharacterReceived(const winrt::Microsoft::ReactNative::Composition::Input::CharacterReceivedRoutedEventArgs
                               &args) noexcept override;
  void OnContextMenuKey(
      const winrt::Microsoft::ReactNative::Composition::Input::ContextMenuKeyEventArgs &args) noexcept override;
  void onMounted() noexcept override;
  const winrt::Microsoft::ReactNative::IComponentProps userProps(
      facebook::react::Props::Shared const &props) noexcept override;
  winrt::Microsoft::ReactNative::ViewProps ViewPropsInner() noexcept override;

  std::optional<std::string> getAccessiblityValue() noexcept override;
  void setAcccessiblityValue(std::string &&value) noexcept override;
  bool getAcccessiblityIsReadOnly() noexcept override;
  bool IsDoubleClick(uint32_t pointerId);

  WindowsTextInputComponentView(
      const winrt::Microsoft::ReactNative::Composition::Experimental::ICompositionContext &compContext,
      facebook::react::Tag tag,
      winrt::Microsoft::ReactNative::ReactContext const &reactContext,
      winrt::Microsoft::ReactNative::Composition::ReactCompositionViewComponentBuilder *builder = nullptr);
  ~WindowsTextInputComponentView();

  winrt::Microsoft::ReactNative::Composition::Experimental::IVisual createVisual() noexcept;

  std::pair<facebook::react::Cursor, HCURSOR> cursor() const noexcept override;

  HRESULT GetTextDocument(ITextDocument2 **) noexcept;
  HRESULT GetTextServices(ITextServices2 **textServices) noexcept;
  HRESULT GetTextHost(ITextHost **textHost) noexcept;

  winrt::event_token TextChanged(winrt::Windows::Foundation::TypedEventHandler<
                                 winrt::Microsoft::ReactNative::Composition::WindowsTextInputComponentView,
                                 winrt::IInspectable> const &handler) noexcept;
  void TextChanged(winrt::event_token const &token) noexcept;

  winrt::event_token SelectionChanged(winrt::Windows::Foundation::TypedEventHandler<
                                      winrt::Microsoft::ReactNative::Composition::WindowsTextInputComponentView,
                                      winrt::IInspectable> const &handler) noexcept;
  void SelectionChanged(winrt::event_token const &token) noexcept;

  winrt::Windows::Foundation::Rect CaretRect() const noexcept;

 private:
  struct DrawBlock {
    DrawBlock(WindowsTextInputComponentView &view);
    ~DrawBlock();
    WindowsTextInputComponentView &m_view;
  };

  facebook::react::AttributedString getAttributedString() const;
  void ensureDrawingSurface() noexcept;
  void DrawText() noexcept;
  void ShowCaret(bool show) noexcept;
  winrt::com_ptr<::IDWriteTextLayout> CreatePlaceholderLayout();
  void UpdateCharFormat() noexcept;
  CHARFORMAT2W GetCharFormat(const facebook::react::TextAttributes &textAttributes) noexcept;
  void UpdateParaFormat() noexcept;
  void UpdateText(const facebook::react::AttributedString &attributedString) noexcept;
  void OnTextUpdated() noexcept;
  void EmitOnScrollEvent() noexcept;
  void OnSelectionChanged(LONG start, LONG end) noexcept;
  std::pair<float, float> GetContentSize() const noexcept;
  std::string GetTextFromRichEdit() const noexcept;
  void updateCursorColor(
      const facebook::react::SharedColor &cursorColor,
      const facebook::react::SharedColor &foregroundColor) noexcept;
  bool ShouldSubmit(
      uint32_t keyCode,
      const winrt::Microsoft::ReactNative::Composition::Input::KeyboardSource &keyboardSource) noexcept;
  void InternalFinalize() noexcept;
  void UpdatePropertyBits() noexcept;

  void autoCapitalizeOnUpdateProps(
      const std::string &previousCapitalizationType,
      const std::string &newcapitalizationType) noexcept;

  void updateAutoCorrect(bool value) noexcept;
  void updateSpellCheck(bool value) noexcept;
  void ShowContextMenu(const winrt::Windows::Foundation::Point &position) noexcept;
  void calculateContentVerticalOffset() noexcept;
  // Request the on-screen touch keyboard for this input (InputPane interop), called on
  // focus and on tap. See the .cpp for the windowing-model rationale.
  void ShowSoftKeyboard() noexcept;

  void ensureTextHost() noexcept;

  winrt::Windows::UI::Composition::CompositionSurfaceBrush m_brush{nullptr};
  winrt::Microsoft::ReactNative::Composition::Experimental::ICaretVisual m_caretVisual{nullptr};
  winrt::Microsoft::ReactNative::Composition::Experimental::IDrawingSurfaceBrush m_drawingSurface{nullptr};

  // Used by ITextHost impl
  CHARFORMAT2W m_cf;
  PARAFORMAT2 m_pf;

  winrt::com_ptr<ITextHost> m_textHost;
  winrt::com_ptr<ITextServices2> m_textServices;
  unsigned int m_imgWidth{0}, m_imgHeight{0};
  std::shared_ptr<facebook::react::WindowsTextInputShadowNode::ConcreteState const> m_state;
  std::shared_ptr<::Microsoft::ReactNative::AbiTextInputShadowNode::ConcreteState const> m_abistate;
  float m_fontSizeMultiplier{1.0};
  int64_t m_mostRecentEventCount{0};
  int m_nativeEventCount{0};
  bool m_comingFromJS{false};
  bool m_comingFromState{false};
  int m_cDrawBlock{0};
  bool m_needsRedraw{false};
  bool m_drawing{false};
  bool m_hasFocus{false};
  bool m_clearTextOnSubmit{false};
  bool m_multiline{false};
  LONG m_contentVerticalOffsetPx{0}; // Used to center single line text within the client rect
  bool m_recalculateContentVerticalOffset{true};
  POINT m_contentOffsetPx{0, 0};
  DWORD m_propBitsMask{0};
  DWORD m_propBits{0};
  HCURSOR m_hcursor{nullptr};
  POINT m_caretPosition{0, 0};
  winrt::Windows::Foundation::Size m_caretSize{0, 0};
  std::unordered_map<uint32_t, std::chrono::steady_clock::time_point> m_lastClickTimeByPointer;
  std::vector<facebook::react::CompWindowsTextInputSubmitKeyEventsStruct> m_submitKeyEvents;
  winrt::event<winrt::Windows::Foundation::TypedEventHandler<
      winrt::Microsoft::ReactNative::Composition::WindowsTextInputComponentView,
      winrt::IInspectable>>
      m_textChangedEvent;
  winrt::event<winrt::Windows::Foundation::TypedEventHandler<
      winrt::Microsoft::ReactNative::Composition::WindowsTextInputComponentView,
      winrt::IInspectable>>
      m_selectionChangedEvent;
};

} // namespace winrt::Microsoft::ReactNative::Composition::implementation
