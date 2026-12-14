// Copyright (c) Microsoft Corporation.
// Licensed under the MIT License.

#include "pch.h"

#include <winrt/Microsoft.ReactNative.Composition.Experimental.h>
#include <winrt/Microsoft.ReactNative.Composition.h>
#include <winrt/Microsoft.ReactNative.h>

#include <winrt/Microsoft.UI.Composition.h>
#include <winrt/Microsoft.UI.Dispatching.h>

using namespace winrt;
using namespace Microsoft::ReactNative;

using namespace Microsoft::UI::Dispatching;

namespace ReactNativeIntegrationTests {

TEST_CLASS (ReactInstanceSettingsTests) {
  TEST_METHOD(CompositionVisual_SeesChildrenMountedByEitherApi) {
    auto queue = DispatcherQueueController::CreateOnDedicatedThread();
    TestCheck(queue.DispatcherQueue().TryEnqueue([] {
      using Helper = winrt::Microsoft::ReactNative::Composition::Experimental::MicrosoftCompositionContextHelper;
      winrt::Microsoft::UI::Composition::Compositor compositor;
      auto parent = compositor.CreateContainerVisual();
      auto wrappedParent = Helper::CreateVisual(parent);
      auto first = compositor.CreateSpriteVisual();
      parent.Children().InsertAtBottom(first);
      auto second = Helper::CreateContext(compositor).CreateSpriteVisual();
      wrappedParent.InsertAt(second, 1);
      TestCheck(Helper::InnerVisual(wrappedParent.GetAt(0)) == first);
      TestCheck(wrappedParent.GetAt(1) == second);
      parent.Children().Remove(first);
      TestCheck(wrappedParent.GetAt(0) == second);
    }));
    queue.ShutdownQueueAsync().get();
  }

  TEST_METHOD(DefaultUIDispatcher_NonUIThread) {
    // In case if current thread has no ThreadDispatcher, then the
    // ReactInstanceSettings::UIDispatcher is not initialized.
    ReactInstanceSettings settings;
    TestCheck(settings);
    TestCheck(!settings.UIDispatcher());
    // UIDispatcher() is a shortcut for getting property value.
    TestCheck(!settings.Properties().Get(ReactDispatcherHelper::UIDispatcherProperty()));
  }

  TEST_METHOD(DefaultUIDispatcher_UIThread) {
    // ReactInstanceSettings::UIDispatcher is set to a non-null value if it is
    // creates from a UI thread. We simulate the UI thread with DispatcherQueueController.
    auto queueController = DispatcherQueueController::CreateOnDedicatedThread();
    auto uiDispatcher = queueController.DispatcherQueue();
    TestCheck(uiDispatcher);
    uiDispatcher.TryEnqueue([]() noexcept {
      ReactInstanceSettings settings;
      TestCheck(settings);
      TestCheck(settings.UIDispatcher());
      // UIDispatcher() is a shortcut for getting property value.
      TestCheck(settings.Properties().Get(ReactDispatcherHelper::UIDispatcherProperty()));
      TestCheckEqual(ReactDispatcherHelper::UIThreadDispatcher(), settings.UIDispatcher());
      TestCheckEqual(
          ReactDispatcherHelper::UIThreadDispatcher(),
          settings.Properties().Get(ReactDispatcherHelper::UIDispatcherProperty()));
    });
    queueController.ShutdownQueueAsync().get();
  }
};

} // namespace ReactNativeIntegrationTests
