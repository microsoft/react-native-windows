# Change Log - react-native-windows

<!-- This log was last generated on Tue, 29 Dec 2026 23:46:57 GMT and should not be manually modified. -->

<!-- Start content -->

## 0.0.0-canary.1067

Tue, 29 Dec 2026 23:46:57 GMT

### Changes

- Fix ReactNativeIsland starting the surface twice when loading finishes during InitRootView, and SetProperties crash after UninitRootView (anuagra@microsoft.com)
- Preserve Windows TouchableHighlight accessibility states and align disabled-state precedence with Pressability (anuagra@microsoft.com)
- Fix image events for image change during image load (30809111+acoates-ms@users.noreply.github.com)
- Pass onPointerDown and onPointerUp through TouchableOpacity, TouchableHighlight and TouchableWithoutFeedback (bron@brontech.com)
- Remove C++ PackageReference workarounds in favor of native VS 18.7+ support (EnableNativePackageReferenceSupport) (julio.rocha@microsoft.com)
- Fix TextInput dropping text set from JS while it loses focus (bron@brontech.com)
- Fabric: mount child visuals above a View's background visual, so children mounted after the background exists are no longer drawn underneath it (27441618+FaithfulAudio@users.noreply.github.com)
- Recover from GPU device loss (TDR/driver reset) in Fabric instead of crashing on the next surface creation, and redraw existing content (anuagra@microsoft.com)
- Expose native TextChanged, SelectedChanged events and get CaretRect on WindowsTextInputComponentView (30809111+acoates-ms@users.noreply.github.com)
- Fix crash when unmounting a loaded Image on Fabric (vmorozov@microsoft.com)
- Upgrade to V8-JSI 0.79.59 (julio.rocha@microsoft.com)
- Integrate React Native November 30, 2026 nightly (0.90.0-nightly-20261130-868828f0d). (anuagra@microsoft.com)
- Expose access to RNWs CompositionGraphicsDevice (30809111+acoates-ms@users.noreply.github.com)
- Prevent lazy TurboModules from being created without a runtime during shutdown (khosany@microsoft.com)
- Keep aborts silent when the timeout expires during client replacement (julio.rocha@microsoft.com)
- Fix crash when a pointer-capturing view is unmounted mid-gesture, and honor scrollEnabled={false} for scrollbar thumb drag (anuagra@microsoft.com)
- Align custom TextInput helper declarations with current autoComplete and textAlign props (223556219+Copilot@users.noreply.github.com)
- Fix crash after removing the tooltip from a view that stays mounted (bron@brontech.com)
- Apply origin policy checks when a same-origin request is redirected to another origin (anuagra@microsoft.com)
- Integrate React Native November 23, 2026 nightly (0.90.0-nightly-20261123-3f00329b5). (anuagra@microsoft.com)
- Optimization: dont create clipping visual if there are no children (30809111+acoates-ms@users.noreply.github.com)
- Export JS helpers to override TextInput component (30809111+acoates-ms@users.noreply.github.com)
- Fail the load when a queue drops ReactInstanceWin's initialization task (tiagoma@microsoft.com)
- Migrate internal composition usage off of the CompositionSwitcher APIs (30809111+acoates-ms@users.noreply.github.com)
- Add opt-in HTTP client recovery for transient network errors (julio.rocha@microsoft.com)
- Center Fabric text within an explicit lineHeight using DirectWrite font metrics instead of a fixed baseline ratio. (35609178+JasonVMo@users.noreply.github.com)
- Fix crash in Fabric TextInput when typing with the Japanese IME over selected text (TxDrawD2D failure during composition no longer terminates the app) (anuagra@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.298
- Bump @react-native-windows/codegen to v0.0.0-canary.136
- Bump @react-native-windows/find-dotnet-tools to v0.0.0-canary.5
- Bump react-native-platform-override to v0.0.0-canary.1026

## 0.0.0-canary.1066

Thu, 19 Nov 2026 22:06:43 GMT

### Changes

- Integrate React Native November 10, 2026 nightly (0.90.0-nightly-20261110-9a3047391). (anuagra@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.297

## 0.0.0-canary.1065

Tue, 17 Nov 2026 00:19:48 GMT

### Changes

- Fix a use-after-free when a dispatch queue is destroyed while a task is being posted to it (tiagoma@microsoft.com)

## 0.0.0-canary.1064

Thu, 12 Nov 2026 22:36:45 GMT

### Changes

- Return false for unsupported Show Borders accessibility queries on Windows and win32. (anuagra@microsoft.com)
- Fix the build with MSVC 14.52: add template keywords flagged by C4864 and work around an ARM64 internal compiler error in folly AtFork.cpp (vmorozov@microsoft.com)
- Update node-api-jsi to pick up the BigInt::toString fix for values larger than 64 bits (anuagra@microsoft.com)
- Include ArrayBuffer bridging and transitive Debug and CallInvoker umbrella headers in the C++ NuGet package. (anuagra@microsoft.com)
- Protect against null eventemitters (30809111+acoates-ms@users.noreply.github.com)
- Restrict RichEdit library load to the system folder and validate dev server bundle header length (anuagra@microsoft.com)
- Fix crash when rendering zero sized text (30809111+acoates-ms@users.noreply.github.com)
- Integrate React Native 0.89.0-nightly-20261102-47a9917ac (November 2, 2026)
- Return redirect responses without Location as final and skip rebuilding dropped request bodies (anuagra@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.296

## 0.0.0-canary.1063

Thu, 05 Nov 2026 22:12:49 GMT

### Changes

- Use C++20 standard coroutines without the legacy /await flag (vmorozov@microsoft.com)

## 0.0.0-canary.1062

Wed, 04 Nov 2026 19:50:01 GMT

### Changes

- Follow the Fetch standard when handling HTTP redirects (anuagra@microsoft.com)
- Store the Hermes bytecode cache in an app-specific folder (anuagra@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.295
- Bump @react-native-windows/codegen to v0.0.0-canary.135
- Bump @react-native-windows/find-dotnet-tools to v0.0.0-canary.4
- Bump react-native-platform-override to v0.0.0-canary.1025

## 0.0.0-canary.1061

Thu, 29 Oct 2026 05:31:43 GMT

### Changes

- Integrate RN nightly 0.88.0-nightly-20260805-f2188610c (Aug 5th)
- Integrate React Native 0.86.0-nightly-20260325-d1809f0aa
- Enable apps to create custom TextInput native components, support richtext in textinput (30809111+acoates-ms@users.noreply.github.com)
- Integrate React Native 0.87.0-nightly-20260604-63683f091 (June 4th)
- Fix use-after-free crash when an Image is destroyed while its download is still in flight (gordomacmaster@gmail.com)
- Clamp Tooltip Position To Monitor (66076509+vineethkuttan@users.noreply.github.com)
- Fix intrinsic measurement of custom TextInput formatted text, including large text in single-line inputs. (30809111+acoates-ms@users.noreply.github.com)
- Use the generator-supported bootstrap for nightly library scaffolding. (vmorozov@microsoft.com)
- 0.81 to main pipelines sync (vmorozov@microsoft.com)
- Integrate React Native 0.89.0-nightly-20261002-cd2de187e (Oct 2nd)
- Upgrade to V8/JSI 0.79.5
- Fix single-line TextInput text drawn below center by measuring content with an unconstrained height (ryan.fowler@singlewire.com)
- Route repository and CI package restores through PackageFeedProxy (vmorozov@microsoft.com)
- Integrate React Native 0.86.0-nightly-20260408-8bac1df5a
- Ensure that our CLI lib tests use Yarn v4 (vmorozov@microsoft.com)
- Integrate RN nightly 0.88.0-nightly-20260908-3e897cfdf (Sep 8th)
- Integrate React Native 0.87.0-nightly-20260704-e04ff69ab (July 4th)
- Raise UI Automation selection events when accessibilityState.selected changes. (anuagra@microsoft.com)
- Integrate React Native 0.87.0-nightly-20260519-58cd1bf58
- Integrate React Native 0.86.0-nightly-20260430-118198599
- Integrate React Native 0.86.0-nightly-20260310-621592d1f
- Fix Modal title bar contrast when the native window is inactive (anuagra@microsoft.com)
- Fix touch timestamps so PanResponder handles every move (ryan.fowler@singlewire.com)
- Bump @react-native-windows/cli to v0.0.0-canary.294
- Bump @react-native-windows/codegen to v0.0.0-canary.134
- Bump @react-native-windows/find-dotnet-tools to v0.0.0-canary.3
- Bump react-native-platform-override to v0.0.0-canary.1024

## 0.0.0-canary.1060

Fri, 21 Aug 2026 23:17:42 GMT

### Changes

- Fix crash modifying outline property (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.1059

Fri, 21 Aug 2026 16:35:17 GMT

### Changes

- Fix CI pipeline and add warm-feed (vmorozov@microsoft.com)
- Release/CI pipeline updates + feed warm-up (vmorozov@microsoft.com)
- Null-check the capturing component view before notifying OnPointerCaptureLost (crash when the capturing component was unmounted) (collindanielschneide@gmail.com)
- Fix(fabric): dispatch touch/pen contacts with the W3C primary button (button 0, buttons 1) instead of button -1 / buttons 0, so pointer-event-driven press handling responds to finger taps the same as mouse left-clicks (collindanielschneide@gmail.com)
- Bump @react-native-windows/cli to v0.0.0-canary.293

## 0.0.0-canary.1058

Thu, 06 Aug 2026 21:42:42 GMT

### Changes

- Move CI pipeline to office/ISS ADO project (vmorozov@microsoft.com)
- Fix placeholder layout constraints fed physical px instead of DIPs; fix no-op NaN fontSize guard in CreatePlaceholderLayout (collindanielschneide@gmail.com)
- Honor programmatic scrollTo when scrollEnabled={false}, matching iOS/Android (collindanielschneide@gmail.com)

## 0.0.0-canary.1057

Mon, 20 Jul 2026 21:19:48 GMT

### Changes

- Upgrade build agents to Windows Server 2025, Visual Studio 2026 (julio.rocha@microsoft.com)
- fix: Unicode Text length Calculation (66076509+vineethkuttan@users.noreply.github.com)
- Upgrade to Microsoft.WindowsAppSDK 1.8.260508005 (julio.rocha@microsoft.com)
- Integrate RN 0.85.0-nightly-20260210-4535df4f6 (email not defined)
- Upgrade to GoogleTest adapter 1.8.1.8 (julio.rocha@microsoft.com)
- Drop in-process HTTP test server (julio.rocha@microsoft.com)
- Fixes misalginment with TextInput on different display scales (dlucas@seabird.com)
- Fix WebSocket binaryType handling — stop unconditional Blob interception of binary messages (gordomacmaster@gmail.com)
- Fix a crash calling CallInvoker during shutdown (30809111+acoates-ms@users.noreply.github.com)
- Drop old WinRTWebSocketResource implementation (julio.rocha@microsoft.com)
- Re-introduce WebSocket JS integration tests (julio.rocha@microsoft.com)
- Expose ReactNativeWindow from ReactNativeWin32App (30809111+acoates-ms@users.noreply.github.com)
- Fix crash attempting to get runtime when shutting down instance (30809111+acoates-ms@users.noreply.github.com)
- Upgrade projects to .NET 10 (julio.rocha@microsoft.com)
- Integrate RN 0.85.0-nightly-20260224-42cd0f041 (email not defined)
- Integrate RN 0.85.0-nightly-20260128-36f07a1b2 (email not defined)
- Integrate RN 0.85.0-nightly-20260303-c26dbe286 (email not defined)
- Upgrade to Visual Studio 2026 (julio.rocha@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.292
- Bump react-native-platform-override to v0.0.0-canary.1023

## 0.0.0-canary.1056

Tue, 26 May 2026 20:10:43 GMT

### Changes

- Template should import Microsoft.Cpp.Default.props before setting  ReactNativeWindowsDir (30809111+acoates-ms@users.noreply.github.com)
- Race condition can cause the callinvoker to get a null runtime during shutdown.  Which should just skip the invoke. (30809111+acoates-ms@users.noreply.github.com)
- Update template to have more consistent config between ship/debug (30809111+acoates-ms@users.noreply.github.com)
- Defer findPowershell to layoutMSRNCxx (julio.rocha@microsoft.com)
- Enable RCT_REMOVE_LEGACY_ARCH (30809111+acoates-ms@users.noreply.github.com)
- Fix assert in x86 when using custom align (30809111+acoates-ms@users.noreply.github.com)
- Remove JSBigStringResourceDll, and unify WebsocketResource (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.291

## 0.0.0-canary.1055

Wed, 13 May 2026 18:22:07 GMT

### Changes

- Show tooltip on keyboard focus, enforce single visible tooltip (74712637+iamAbhi-916@users.noreply.github.com)
- Fix #16047: Pressables inside ScrollView remained stuck in the pressed state after a touch-driven scroll, and on non-100% Windows display scales the next tap on a row would not register `press`. Two underlying causes were addressed: (1) VisualInteractionSource::TryRedirectForManipulation does not deliver PointerCaptureLost for the redirected pointer, leaving a zombie entry in CompositionEventHandler::m_activeTouches — now resolved by synthesizing a touchcancel from the InputPointerSource.PointerRoutedAway event, which fires reliably on the redirect path; and (2) ScrollViewComponentView::updateStateWithContentOffset wrote the raw physical-pixel ScrollPosition into ScrollViewShadowNode state's contentOffset, which Fabric layout treats as DIPs, so JS UIManager.measure() over-subtracted the offset by pointScaleFactor after any scroll on a >100% display, causing Pressability to fire LEAVE_PRESS_RECT synchronously and suppress press — now divides by pointScaleFactor to match the JS event-emitter paths in the same file. (gordomacmaster@gmail.com)
- Bump @react-native-windows/cli to v0.0.0-canary.290

## 0.0.0-canary.1054

Mon, 11 May 2026 14:34:27 GMT

### Changes

- Add hideTitleBar and hideBorder to Modal (30809111+acoates-ms@users.noreply.github.com)
- fix: use IsPrimary() for touch pointer isPrimary instead of hardcoded pointer ID check (gordomacmaster@gmail.com)

## 0.0.0-canary.1053

Sun, 10 May 2026 18:20:42 GMT

### Changes

- Fix touch event handling, improve reliability, and optimize performance (gordomacmaster@gmail.com)
- fix: cancel active touches in onPointerCaptureLost to prevent zombie touch state (gordomacmaster@gmail.com)
- Upgrade to PowerShell 7 (julio.rocha@microsoft.com)
- Image does not consistently rerender on image source change (30809111+acoates-ms@users.noreply.github.com)
- fix: null dereference in get_SelectionContainer when no container found (66076509+vineethkuttan@users.noreply.github.com)
- Use hermes-windows 0.0.0-2605.6002-2279da22 (vmorozov@microsoft.com)
- Implement outline properties on view (30809111+acoates-ms@users.noreply.github.com)
- fix: map Windows touch pointer IDs to small JS-safe identifiers in CompositionEventHandler (gordomacmaster@gmail.com)
- Add ability to register modules as eager init (30809111+acoates-ms@users.noreply.github.com)
- Some fixes for rounded borders (30809111+acoates-ms@users.noreply.github.com)
- Minor text rendering perf improvement (30809111+acoates-ms@users.noreply.github.com)
- Remove CORE_ABI and bring rnwin32 and MS.RN much closer in functionality (30809111+acoates-ms@users.noreply.github.com)
- fix: cancel zombie touch state when ScrollView redirects pointer for manipulation, scope per-pointer events to the changed pointer, and remove always-true IsPointerWithinInitialTree fallback (gordomacmaster@gmail.com)
- Bump @react-native-windows/cli to v0.0.0-canary.289
- Bump @react-native-windows/find-dotnet-tools to v0.0.0-canary.2

## 0.0.0-canary.1052

Wed, 22 Apr 2026 16:40:25 GMT

### Changes

- Use hermes-windows version 0.0.0-2604.21001-94aa5e1d (vmorozov@microsoft.com)

## 0.0.0-canary.1051

Wed, 22 Apr 2026 02:49:04 GMT

### Changes

- Re-introduce Desktop integration tests (julio.rocha@microsoft.com)

## 0.0.0-canary.1050

Tue, 21 Apr 2026 02:54:29 GMT

### Changes

- Fix project compilation (vmorozov@microsoft.com)
- Fix ScrollView keyboard scroll drift on long key press (74712637+iamAbhi-916@users.noreply.github.com)
- Add folly and fast-float to fork-sync (vmorozov@microsoft.com)
- Fix multiline TextInput crash from TxDrawD2D reentrancy (74712637+iamAbhi-916@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.288

## 0.0.0-canary.1049

Wed, 08 Apr 2026 13:25:17 GMT

### Changes

- Upgrade to Boost 1.84 (julio.rocha@microsoft.com)

## 0.0.0-canary.1048

Tue, 07 Apr 2026 23:42:38 GMT

### Changes

- Fix unused function warning (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.1047

Tue, 07 Apr 2026 05:29:55 GMT

### Changes

- fix: respect track mode in compare-results to avoid false regression failures (74712637+iamAbhi-916@users.noreply.github.com)
- Fork fmt lib locally (vmorozov@microsoft.com)
- fix: auto-discover native perf results in compare report (74712637+iamAbhi-916@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.287
- Bump @react-native-windows/codegen to v0.0.0-canary.133
- Bump react-native-platform-override to v0.0.0-canary.1022

## 0.0.0-canary.1046

Sat, 04 Apr 2026 10:40:19 GMT

### Changes

- Add onAuxClick event (30809111+acoates-ms@users.noreply.github.com)
- Fix NativeModule templates to work with clang (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.1045

Tue, 31 Mar 2026 21:09:16 GMT

### Changes

- Implement onClick (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.1044

Tue, 31 Mar 2026 16:27:46 GMT

### Changes

- Do not create m_childrenContainer when using a custom visual to mount children into (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.1043

Tue, 31 Mar 2026 03:37:03 GMT

### Changes

- Default text color should be theme aware (30809111+acoates-ms@users.noreply.github.com)
- Only show focus visuals when using keyboard to move focus (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.1042

Mon, 30 Mar 2026 03:55:34 GMT

### Changes

- Fix view.focus function (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.1041

Sat, 28 Mar 2026 02:02:45 GMT

### Changes

- overflow: hidden should prevent hittesting (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.1040

Fri, 27 Mar 2026 03:00:07 GMT

### Changes

- Integrate 0.84.0-nightly-20260107-58bc6c3e3 (66076509+vineethkuttan@users.noreply.github.com)

## 0.0.0-canary.1039

Wed, 25 Mar 2026 02:08:12 GMT

### Changes

- Integrate 0.84.0-nightly-20251212-dd390dbbe (66076509+vineethkuttan@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.286
- Bump @react-native-windows/codegen to v0.0.0-canary.132
- Bump react-native-platform-override to v0.0.0-canary.1021

## 0.0.0-canary.1038

Sat, 21 Mar 2026 09:44:24 GMT

### Changes

- Delete member facebook::react::DevSettings::useWebSocketTurboModule (julio.rocha@microsoft.com)

## 0.0.0-canary.1037

Tue, 17 Mar 2026 18:21:32 GMT

### Changes

- Speed up the publish pipeline (vmorozov@microsoft.com)
- Fix unhandled synchronous throw from ConnectAsync (julio.rocha@microsoft.com)
- Try fixing the circular dependency error (66076509+vineethkuttan@users.noreply.github.com)

## 0.0.0-canary.1036

Thu, 12 Mar 2026 03:10:14 GMT

### Changes

- Fix BinSkim issues (vmorozov@microsoft.com)

## 0.0.0-canary.1035

Wed, 11 Mar 2026 03:08:37 GMT

### Changes

- Performance tests for react native windows(Fabric) (74712637+iamAbhi-916@users.noreply.github.com)
- Update performance test results markdown header (74712637+iamAbhi-916@users.noreply.github.com)
- Center single line textinputs (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.1034

Sat, 07 Mar 2026 04:06:59 GMT

### Changes

- Integrate 0.83.0-nightly-20251104-502efe1cc (66076509+vineethkuttan@users.noreply.github.com)
- Fix images not showing in test app (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.285
- Bump @react-native-windows/codegen to v0.0.0-canary.131
- Bump react-native-platform-override to v0.0.0-canary.1020

## 0.0.0-canary.1033

Wed, 04 Mar 2026 22:34:20 GMT

### Changes

- Implement ReactNativeWindow (30809111+acoates-ms@users.noreply.github.com)
- Update canary version (66076509+vineethkuttan@users.noreply.github.com)
- fix: typo in AdditionalDependencies MSBuild metadata reference (PHILLIPS71@users.noreply.github.com)
- Generate fields to notify native if a JS event is being listened to (30809111+acoates-ms@users.noreply.github.com)
- Fix TextInput selection crash and feedback loop (74712637+iamAbhi-916@users.noreply.github.com)
- Fix issue when creating a ContentIslandComponentView when the root ReactNativeIsland is not connected (30809111+acoates-ms@users.noreply.github.com)
- Update WinAppSdk to 1.8.260209005 (66076509+vineethkuttan@users.noreply.github.com)
- Fix issue when creating a ContentIslandComponentView when the root ReactNativeIsland is not connected (30809111+acoates-ms@users.noreply.github.com)
- Expose AutomationOption Setter for ChildSite (66076509+vineethkuttan@users.noreply.github.com)
- Integrate 0.83.0-nightly-20251012-6f482708b (66076509+vineethkuttan@users.noreply.github.com)
- Use automationoption as frameworkbased for childsite (66076509+vineethkuttan@users.noreply.github.com)
- Fix XAML popup positioning and light dismiss in ScrollView (#15557) (nitchaudhary@microsoft.com)
- Integrate 0.83.0-nightly-20250917-18cb4edfa (66076509+vineethkuttan@users.noreply.github.com)
- Implement overflow property support for Fabric architecture (nitchaudhary@microsoft.com)
- adding defensive check to ensure device contetxt is valid before performing D2D operation (protikbiswas@microsoft.com)
- Fix SHIFT+F10 keyboard shortcut for context menu in TextInput (nitchaudhary@microsoft.com)
- Remove dependency ReactWindows.OpenSSL.StdCall.Static (julio.rocha@microsoft.com)
- Fix lifetime issue with codegen'd eventemitter args (30809111+acoates-ms@users.noreply.github.com)
- Fix selectable text not working inside ScrollView (74712637+iamAbhi-916@users.noreply.github.com)
- implements selectionColor (74712637+iamAbhi-916@users.noreply.github.com)
- enables word-extension during drag after a double-click selection (74712637+iamAbhi-916@users.noreply.github.com)
- fix: Apply fontStyle italic to TextInput component (74712637+iamAbhi-916@users.noreply.github.com)
- adding changes for adding shadow for rounded views (protikbiswas@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.284
- Bump @react-native-windows/codegen to v0.0.0-canary.130

## 0.0.0-canary.1031

Sat, 17 Jan 2026 06:40:58 GMT

### Changes

- Add multipart/form-data test endpoint (julio.rocha@microsoft.com)
- Remove redundant experimental feature declaration (julio.rocha@microsoft.com)

## 0.0.0-canary.1030

Tue, 13 Jan 2026 13:00:14 GMT

### Changes

- integrate 0.82.0-nightly-20250902-9731e8ebc (74712637+iamAbhi-916@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.283
- Bump react-native-platform-override to v0.0.0-canary.1019

## 0.0.0-canary.1029

Tue, 13 Jan 2026 06:39:28 GMT

### Changes

- Validate arguements for OriginPolicyHttpFilter (66076509+vineethkuttan@users.noreply.github.com)

## 0.0.0-canary.1028

Sat, 10 Jan 2026 06:40:18 GMT

### Changes

- Add ability to customize native accessibility of custom native components (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.282
- Bump @react-native-windows/codegen to v0.0.0-canary.129

## 0.0.0-canary.1027

Wed, 07 Jan 2026 06:40:55 GMT

### Changes

- Include missing bridging files in MS.RN.Cxx (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.1026

Tue, 06 Jan 2026 06:38:13 GMT

### Changes

- Fix DPI scaling for debugging overlay highlights (74712637+iamAbhi-916@users.noreply.github.com)
- Implements selectable for <Text> (74712637+iamAbhi-916@users.noreply.github.com)

## 0.0.0-canary.1025

Tue, 30 Dec 2025 06:39:30 GMT

### Changes

- Use experimental WinAppSDK (66076509+vineethkuttan@users.noreply.github.com)
- Bump react-native-platform-override to v0.0.0-canary.1018

## 0.0.0-canary.1024

Thu, 25 Dec 2025 06:39:17 GMT

### Changes

- Integrate 0.82.0-nightly-20250821-0ef21bf8a (66076509+vineethkuttan@users.noreply.github.com)
- Bump Jsi Version to 21 (66076509+vineethkuttan@users.noreply.github.com)
- Bump react-native-platform-override to v0.0.0-canary.1017

## 0.0.0-canary.1023

Wed, 24 Dec 2025 06:32:41 GMT

### Changes

- bump hermes to 0.0.0-2512.22001-bc3d0ed7 (74712637+iamAbhi-916@users.noreply.github.com)

## 0.0.0-canary.1022

Fri, 19 Dec 2025 06:34:05 GMT

### Changes

- adding accessibility and UIA support for XAML fabric (protikbiswas100@microsoft.com)

## 0.0.0-canary.1021

Wed, 17 Dec 2025 06:33:16 GMT

### Changes

- Defer UIA accessibility provider initialization until requested (198982749+Copilot@users.noreply.github.com)

## 0.0.0-canary.1020

Sat, 13 Dec 2025 06:33:40 GMT

### Changes

- [Fabric] Fix UIA_LiveSettingPropertyId to use VT_I4 datatype instead of VT_BSTR (ankudutt101@gmail.com)

## 0.0.0-canary.1019

Sun, 07 Dec 2025 06:34:40 GMT

### Changes

- Fix stackoverflow in StructInfo (vmorozov@microsoft.com)

## 0.0.0-canary.1018

Sat, 06 Dec 2025 06:38:46 GMT

### Changes

- solve modal foreground/background issue and only have a closebutton on title bar with no icon (74712637+iamAbhi-916@users.noreply.github.com)

## 0.0.0-canary.1017

Fri, 05 Dec 2025 06:34:57 GMT

### Changes

- Fix crash when image loading fails due to network error (74712637+iamAbhi-916@users.noreply.github.com)

## 0.0.0-canary.1016

Wed, 03 Dec 2025 06:40:45 GMT

### Changes

- Use 0.0.0-canary.1015 version for public NPM packages (vmorozov@microsoft.com)
- Remove WerRegisterMemoryBlock which causes issues when kernel debugging (30809111+acoates-ms@users.noreply.github.com)
- Bump react-native-platform-override to v0.0.0-canary.1016

## 0.0.0-canary.1015

Tue, 02 Dec 2025 06:36:52 GMT

### Changes

- Adding override for conversions.h (66076509+vineethkuttan@users.noreply.github.com)

## 0.0.0-canary.1014

Mon, 01 Dec 2025 06:36:40 GMT

### Changes

- Bump fastfloat to 8.0.0 (66076509+vineethkuttan@users.noreply.github.com)

## 0.0.0-canary.1013

Thu, 27 Nov 2025 06:35:01 GMT

### Changes

- disable network domain for modern devtools until 0.83 (74712637+iamAbhi-916@users.noreply.github.com)

## 0.0.0-canary.1012

Wed, 26 Nov 2025 06:36:13 GMT

### Changes

- fix outstanding modern debugger issues (74712637+iamAbhi-916@users.noreply.github.com)

## 0.0.0-canary.1011

Fri, 21 Nov 2025 06:43:27 GMT

### Changes

- Remove code related to USE_WINUI3 which is now always true (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.1010

Thu, 20 Nov 2025 06:39:28 GMT

### Changes

- Fix  Crash after closing DesktopPopupSiteBridge (74712637+iamAbhi-916@users.noreply.github.com)
- Implement snap point parity for Fabric ScrollView: pagingEnabled (viewport-sized intervals), snapToInterval (custom interval snapping), and snapToAlignment (start/center/end alignment) matching iOS/Android/Paper behavior with priority hierarchy snapToOffsets > snapToInterval > pagingEnabled (nitinkum@microsoft.com)

## 0.0.0-canary.1009

Wed, 19 Nov 2025 06:41:09 GMT

### Changes

- Implement textAlign justify and writingDirection support (ltr/rtl/auto) for Fabric TextInput (nitchaudhary@microsoft.com)
- Update WinAppSdk to 1.8 (30809111+acoates-ms@users.noreply.github.com)
- Tooltip positioned incorrectly on non 100% scale factor (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.1008

Tue, 18 Nov 2025 06:41:41 GMT

### Changes

- Add HostTargetMetadata with app name and device name for inspector page naming (74712637+iamAbhi-916@users.noreply.github.com)

## 0.0.0-canary.1007

Mon, 17 Nov 2025 06:42:06 GMT

### Changes

- Restore Nuget packages on yarn build (vmorozov@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.281
- Bump @react-native-windows/codegen to v0.0.0-canary.128
- Bump @rnw-scripts/just-task to v2.3.58
- Bump react-native-platform-override to v1.9.61

## 0.0.0-canary.1006

Sun, 16 Nov 2025 06:36:28 GMT

### Changes

- Remove chakra support and more legacy instance code (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.280

## 0.0.0-canary.1005

Thu, 13 Nov 2025 14:35:18 GMT

### Changes

- Introduce xamlhost component (10109130+sharath2727@users.noreply.github.com)

## 0.0.0-canary.1004

Wed, 12 Nov 2025 21:00:42 GMT

### Changes

- Add TSF support to TextInput (30809111+acoates-ms@users.noreply.github.com)
- Implement context menu support for Fabric TextInput with Cut, Copy, Paste, and Select All options (nitchaudhary@microsoft.com)
- More cleanup now that we only run using fabric. (30809111+acoates-ms@users.noreply.github.com)
- Pressables should take focus on press (30809111+acoates-ms@users.noreply.github.com)
- Remove web debugging support (30809111+acoates-ms@users.noreply.github.com)
- TextInput is zero height when it has no content (30809111+acoates-ms@users.noreply.github.com)
- Remove paper (30809111+acoates-ms@users.noreply.github.com)
- Disable the deep import warning (30809111+acoates-ms@users.noreply.github.com)
- Use Hermes version 0.0.0-2511.7001-d7ca19b3 (vmorozov@microsoft.com)
- Added support for modern inspector (vmorozov@microsoft.com)
- Use hermes-windows version 0.0.0-2511.3001-9e4cf518 (vmorozov@microsoft.com)
- Integrate 0.82.0-nightly-20250806-5936f29d6 (66076509+vineethkuttan@users.noreply.github.com)
- Realign View.js with upstream (30809111+acoates-ms@users.noreply.github.com)
- Fix init-windows template to automatically detect existing codegen spec files (198982749+Copilot@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.279
- Bump @react-native-windows/codegen to v0.0.0-canary.127
- Bump @rnw-scripts/eslint-config to v1.2.38
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.42
- Bump @rnw-scripts/just-task to v2.3.57
- Bump react-native-platform-override to v1.9.60

## 0.0.0-canary.1003

Thu, 30 Oct 2025 05:29:15 GMT

### Changes

- Revert "Theme aware platform color for text. (#15266)" (nitchaudhary@microsoft.com)

## 0.0.0-canary.1002

Tue, 28 Oct 2025 23:42:04 GMT

### Changes

- Fix C4018 warning in ShadowNode.cpp (jthysell@microsoft.com)

## 0.0.0-canary.1001

Fri, 24 Oct 2025 05:26:22 GMT

### Changes

- Theme aware platform color for text. (nitchaudhary@microsoft.com)
- Handling platform color with accent color (nitchaudhary@microsoft.com)

## 0.0.0-canary.1000

Tue, 21 Oct 2025 05:28:11 GMT

### Changes

- Add Attack Surface Analyzer (ASA) integration to CI pipeline for SDL compliance (copilot@github.com)
- Implement SDL /GS crash detection and analysis tooling for stack buffer overrun monitoring (copilot@github.com)
- Fix ARM64 support in rnw-dependencies.ps1 by detecting processor architecture and installing the correct Visual Studio VC Tools component (ARM64 vs x86.x64) (copilot@github.com)
- fix: stricter checks against key events (sanajmi@microsoft.com)
- Integrate 0.81.0-nightly-20250709-6892dde36 (kvineeth@microsoft.com)
- Integrate 0.81.0-nightly-20250702-b41b924b2 (kvineeth@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.278

## 0.0.0-canary.999

Thu, 09 Oct 2025 05:28:12 GMT

### Changes

- fix for watson (hmalothu@microsoft.com)
- Add UIA HeadingLevel behaviour for Fabric architecture (kvineeth@microsoft.com)

## 0.0.0-canary.998

Wed, 08 Oct 2025 05:27:20 GMT

### Changes

- fixed testcli.cpp tests related setruntimedataimpl and getruntimedataimpl (74712637+iamAbhi-916@users.noreply.github.com)

## 0.0.0-canary.997

Tue, 07 Oct 2025 05:27:27 GMT

### Changes

- Update tester files (hmalothu@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.277
- Bump @react-native-windows/codegen to v0.0.0-canary.126
- Bump @rnw-scripts/just-task to v2.3.56
- Bump react-native-platform-override to v1.9.59

## 0.0.0-canary.996

Wed, 01 Oct 2025 05:25:55 GMT

### Changes

- Revert "[Fabric] Implement snapToInterval property for ScrollView  (#14847)" (54227869+anupriya13@users.noreply.github.com)

## 0.0.0-canary.995

Tue, 30 Sep 2025 05:27:15 GMT

### Changes

- [Fabric] Fixing Clipped Property for Modal Component (kvineeth@microsoft.com)

## 0.0.0-canary.994

Fri, 26 Sep 2025 05:31:31 GMT

### Changes

- Fix for hardcoded Textinput text holder as gray.GIssue:15129 (nitchaudhary@microsoft.com)

## 0.0.0-canary.993

Fri, 19 Sep 2025 05:29:13 GMT

### Changes

- Removing Platform brush instead using proper caret brush (nitchaudhary@microsoft.com)
- adding nullptr check before destroyShadow calls (protikbiswas100@microsoft.com)
- fix (74712637+iamAbhi-916@users.noreply.github.com)
- Bump react-native-platform-override to v1.9.58

## 0.0.0-canary.992

Thu, 18 Sep 2025 05:34:35 GMT

### Changes

- Remove legacy cxxmodules (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.991

Wed, 17 Sep 2025 05:27:16 GMT

### Changes

- Upgrade dotnet version (10109130+sharath2727@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.276

## 0.0.0-canary.990

Wed, 10 Sep 2025 05:26:20 GMT

### Changes

- Fix deadlock in ReactInstanceWin::DetachRootView by replacing sync call with async (copilot@github.com)
- Implement onMomentumScrollEnd and onMomentumScrollBegin for Fabric ScrollView (198982749+Copilot@users.noreply.github.com)

## 0.0.0-canary.989

Tue, 09 Sep 2025 05:26:26 GMT

### Changes

- adding UIA event handler changes for navigator (protikbiswas100@microsoft.com)

## 0.0.0-canary.988

Tue, 02 Sep 2025 05:24:07 GMT

### Changes

- [Fabric] Fix for Text and TextInput focus issue with screen readers. (kvineeth@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.275

## 0.0.0-canary.987

Wed, 27 Aug 2025 05:26:00 GMT

### Changes

- Reapply "Change `init-windows` default new app template to New Architecture" (#14985) (54227869+anupriya13@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.274

## 0.0.0-canary.986

Sat, 23 Aug 2025 05:30:45 GMT

### Changes

- Upgrade to node22 (10109130+sharath2727@users.noreply.github.com)
- Bump JSI to use latest version 20 (74712637+iamAbhi-916@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.273
- Bump @react-native-windows/codegen to v0.0.0-canary.125
- Bump @rnw-scripts/eslint-config to v1.2.37
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.41
- Bump @rnw-scripts/just-task to v2.3.55
- Bump react-native-platform-override to v1.9.57

## 0.0.0-canary.985

Wed, 20 Aug 2025 05:26:05 GMT

### Changes

- Bump @react-native-windows/cli to v0.0.0-canary.272

## 0.0.0-canary.984

Fri, 15 Aug 2025 17:57:23 GMT

### Changes

- Added UIA Event Triggers for accessibilityAnnotation Property Changes (gsaran252000@gmail.com)

## 0.0.0-canary.983

Sat, 09 Aug 2025 05:24:31 GMT

### Changes

- Bump hermes-windows to 0.0.0-2507.21007-eda7aef6 (74712637+iamAbhi-916@users.noreply.github.com)
- Null pointer checks and validation in SetLayoutPropsRecursive to prevent crashes when shadow nodes are invalid or deleted (74712637+iamAbhi-916@users.noreply.github.com)

## 0.0.0-canary.982

Fri, 08 Aug 2025 05:25:51 GMT

### Changes

- TextInput should capture mouse on mouse down (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Raising UIA Event if Toggle State Changes in Switch Component (kvineeth@microsoft.com)

## 0.0.0-canary.981

Thu, 07 Aug 2025 05:25:45 GMT

### Changes

- [Fabric] Implement announceForAccessibility in AccessibilityInfo Module (kvineeth@microsoft.com)

## 0.0.0-canary.980

Wed, 06 Aug 2025 05:28:00 GMT

### Changes

- Revert "Change `init-windows` default new app template to New Architecture (#…" (54227869+anupriya13@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.271

## 0.0.0-canary.979

Thu, 31 Jul 2025 05:23:48 GMT

### Changes

- Replace ContextContainer::Shared with std::shared_ptr<const ContextContainer> (chpurrer@meta.com)

## 0.0.0-canary.978

Sat, 26 Jul 2025 05:26:13 GMT

### Changes

- Integrate RN Nightly Build 0.80.0-nightly-20250506-3ac16dd6a (54227869+anupriya13@users.noreply.github.com)

## 0.0.0-canary.977

Fri, 25 Jul 2025 05:27:19 GMT

### Changes

- [Fabric] Implementation of scrollEvent Handling and scrollEnabled,OnScroll prop for TextInput (kvineeth@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.270

## 0.0.0-canary.976

Sat, 19 Jul 2025 05:26:21 GMT

### Changes

- Implement snapToAlignment support for Fabric ScrollView - interface and prop handling (198982749+Copilot@users.noreply.github.com)

## 0.0.0-canary.975

Thu, 17 Jul 2025 05:27:01 GMT

### Changes

- Add accessibilityValue support to Button component (54227869+anupriya13@users.noreply.github.com)
- Integrate RN Nightly Build 0.80.0-nightly-20250428-9efcdc091 (10109130+sharath2727@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.269
- Bump @react-native-windows/codegen to v0.0.0-canary.124
- Bump @rnw-scripts/just-task to v2.3.54
- Bump react-native-platform-override to v1.9.56

## 0.0.0-canary.974

Wed, 16 Jul 2025 05:26:19 GMT

### Changes

- Implement snapToInterval property for Fabric ScrollView (198982749+Copilot@users.noreply.github.com)
- Implement the onPressOut property for the fabric implementation of TextInput (hmalothu@microsoft.com)

## 0.0.0-canary.973

Tue, 15 Jul 2025 05:27:19 GMT

### Changes

- Changes for updating accessibilityValue prop in UIA (kvineeth@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.268

## 0.0.0-canary.972

Fri, 04 Jul 2025 05:21:22 GMT

### Changes

- fix(new-arch): add deprecation warning for Flyout/Popup (fcalise@gmail.com)

## 0.0.0-canary.971

Thu, 03 Jul 2025 05:24:25 GMT

### Changes

- intergrate rn 0.80.0-nightly-20250414-70cdf12c4 (satkh@microsoft.com)

## 0.0.0-canary.970

Tue, 01 Jul 2025 05:24:43 GMT

### Changes

- [Fabric] Implement maxFontSizeMultiplier in Text Input (54227869+anupriya13@users.noreply.github.com)
- Add e2e test cases for snapToStart property in ScrollView fabric implementation (198982749+Copilot@users.noreply.github.com)

## 0.0.0-canary.969

Fri, 27 Jun 2025 05:23:18 GMT

### Changes

- [Fabric] Implementation of accessibilityDescription (kvineeth@microsoft.com)

## 0.0.0-canary.968

Thu, 26 Jun 2025 05:22:52 GMT

### Changes

- Added fix for AutoFocus (hmalothu@microsoft.com)

## 0.0.0-canary.967

Tue, 24 Jun 2025 05:22:49 GMT

### Changes

- updated adjustsFontSizeToFit textlayout to nullptr (74712637+iamAbhi-916@users.noreply.github.com)

## 0.0.0-canary.966

Fri, 20 Jun 2025 05:21:54 GMT

### Changes

- Integrate RN Nightly Build 0.80.0-nightly-20250331-398ac1f71 (kvineeth@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.267

## 0.0.0-canary.965

Thu, 19 Jun 2025 17:16:25 GMT

### Changes

- [Fabric] Implement aria-level, aria-posinset, aria-setsize in Switch (54227869+anupriya13@users.noreply.github.com)
- Force all in-repo projects to build locally with RestoreForceEvaluate (jthysell@microsoft.com)
- updated ellipsis to respect tail and clip behaviour , for head , middle follow defaulty tail behaviour (74712637+iamAbhi-916@users.noreply.github.com)
- fix(vnext-template): add additional include dirs for submodules (fcalise@gmail.com)
- Add aria-level, aria-posinset and aria-setsize in Image (54227869+anupriya13@users.noreply.github.com)
- [Fabric] Implement aria-level, aria-posinset, aria-setsize in TextInput (54227869+anupriya13@users.noreply.github.com)
- Update to @types/react 19 (30809111+acoates-ms@users.noreply.github.com)
- Change `init-windows` default new app template to New Architecture (jthysell@microsoft.com)
- Remove .. usage in relative include (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Implement keyboardDismissMode in ScrollView (54227869+anupriya13@users.noreply.github.com)
- [Fabric] Implement onContentSizeChange in TextInput (54227869+anupriya13@users.noreply.github.com)
- creaternwapp.cmd: Override default RN CLI template when nightly detected (jthysell@microsoft.com)
- Integrate RN Nightly Build 0.80.0-nightly-20250317-fc7385c1e (hmalothu@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.266

## 0.0.0-canary.964

Sat, 31 May 2025 05:24:43 GMT

### Changes

- Fix blob module in paper (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.963

Fri, 30 May 2025 05:24:58 GMT

### Changes

- PointerEvent fixes (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.265
- Bump @react-native-windows/codegen to v0.0.0-canary.123
- Bump @rnw-scripts/eslint-config to v1.2.36
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.40
- Bump @rnw-scripts/just-task to v2.3.53
- Bump react-native-platform-override to v1.9.55

## 0.0.0-canary.962

Thu, 29 May 2025 05:23:11 GMT

### Changes

- Fix warning in glog stub (30809111+acoates-ms@users.noreply.github.com)
- JSValue shouldn't export data fields, which make it hard to use MS.RN.Cxx across dll boundaries (30809111+acoates-ms@users.noreply.github.com)
- Update folly exports from rn-win32 (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.961

Wed, 28 May 2025 05:24:00 GMT

### Changes

- Removed unused `react-shallow-renderer` dependency (4123478+tido64@users.noreply.github.com)
- Update native module doc links in cpp-lib template (jthysell@microsoft.com)
- Cleanup a bunch of unneeded ReactCommon patching, and extra hostplatform overrides (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.960

Sat, 24 May 2025 05:22:21 GMT

### Changes

- Clean up error messages (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.959

Thu, 22 May 2025 05:24:49 GMT

### Changes

- Integrate RN  0.79.0-nightly-20250220-41b597c73 (54227869+anupriya13@users.noreply.github.com)
- [Fabric] Implement maxFontSizeMultiplier in Text (54227869+anupriya13@users.noreply.github.com)
- Fix descriptions for new project templates (jthysell@microsoft.com)

## 0.0.0-canary.958

Tue, 20 May 2025 06:25:35 GMT

### Changes

- Fix crash when reloading an instance with an active ReactNativeIsland (30809111+acoates-ms@users.noreply.github.com)
- Reenable optimization in TMs to avoid going through a dynamic for callbacks/promises (30809111+acoates-ms@users.noreply.github.com)
- Scale loading bar text when island is super small (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.957

Sat, 17 May 2025 05:25:32 GMT

### Changes

- fix(vnext-templates): update gitignore for MS Build logs (fcalise@gmail.com)
- Bump @react-native-windows/cli to v0.0.0-canary.264

## 0.0.0-canary.956

Fri, 16 May 2025 05:27:54 GMT

### Changes

- Fixing unreferenced parameter warnings as errors in Playground-Composition and elsewhere (jthysell@microsoft.com)
- merge in folly 2024.10.14.00 (tatianakapos@microsoft.com)
- Fix documentation in IReactPackageBuilderFabric (jthysell@microsoft.com)

## 0.0.0-canary.955

Thu, 15 May 2025 05:23:40 GMT

### Changes

- Remove usage of JSDispatcher in various built-in modules (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.954

Wed, 14 May 2025 16:54:21 GMT

### Changes

- [Fabric] Implementation of accessibilityItemType (kvineeth@microsoft.com)
- [Fabric] Implementation of accessibilityAccessKey (kvineeth@microsoft.com)

## 0.0.0-canary.953

Tue, 13 May 2025 21:05:07 GMT

### Changes

- addded titlebar , title handling , X handling , resizable (abhijeetjha@microsoft.com)
- Integrate RN Nightly Build 0.79.0-nightly-20250206-fb8a6a5bb (54227869+anupriya13@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.263
- Bump @react-native-windows/codegen to v0.0.0-canary.122
- Bump @rnw-scripts/eslint-config to v1.2.35
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.39
- Bump @rnw-scripts/just-task to v2.3.52
- Bump react-native-platform-override to v1.9.54

## 0.0.0-canary.952

Thu, 08 May 2025 05:23:33 GMT

### Changes

- Properly hook up root uia provider to island (30809111+acoates-ms@users.noreply.github.com)
- initial commit (yajurgrover24@gmail.com)
- Bump @react-native-windows/cli to v0.0.0-canary.262
- Bump @react-native-windows/codegen to v0.0.0-canary.121
- Bump @rnw-scripts/eslint-config to v1.2.34
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.38
- Bump @rnw-scripts/just-task to v2.3.51
- Bump react-native-platform-override to v1.9.53

## 0.0.0-canary.951

Wed, 07 May 2025 05:27:07 GMT

### Changes

- [Fabric] Implement selectTextOnFocus in Text Input (54227869+anupriya13@users.noreply.github.com)
- Bump hermes version (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Implementation of accessibiltyAnnotation and adding support for IAnnotationProvider (kvineeth@microsoft.com)

## 0.0.0-canary.950

Thu, 01 May 2025 05:24:00 GMT

### Changes

- Add git repo check to creaternwapp.cmd and creaternwlib.cmd (jthysell@microsoft.com)

## 0.0.0-canary.949

Wed, 30 Apr 2025 05:27:57 GMT

### Changes

- Fix NuGet lock files and enforce them not changing accidentally (jthysell@microsoft.com)

## 0.0.0-canary.948

Mon, 28 Apr 2025 05:24:25 GMT

### Changes

- Implement onScrollEndDrag prop (10109130+sharath2727@users.noreply.github.com)

## 0.0.0-canary.947

Sat, 26 Apr 2025 05:27:07 GMT

### Changes

- [Fabric] Implement minimumFontScale in Text (54227869+anupriya13@users.noreply.github.com)
- Fix InitialProps (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Implement hidesWhenStopped in ActivityIndicator (54227869+anupriya13@users.noreply.github.com)

## 0.0.0-canary.946

Thu, 24 Apr 2025 05:24:04 GMT

### Changes

- Implement accessibilityLevel for Fabric (kvineeth@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.261

## 0.0.0-canary.945

Wed, 23 Apr 2025 05:25:48 GMT

### Changes

- Update WindowsAppSDK version to 1.7.250401001 (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.944

Tue, 22 Apr 2025 05:24:03 GMT

### Changes

- Implement scrollEventThrottle for ScrollView in Fabric (54227869+anupriya13@users.noreply.github.com)

## 0.0.0-canary.943

Sun, 20 Apr 2025 05:22:30 GMT

### Changes

- Add TaskSequencer for WebSocket resource (julio.rocha@microsoft.com)

## 0.0.0-canary.942

Fri, 18 Apr 2025 05:22:17 GMT

### Changes

- Implementation of adjustFontSizeToFit for Text in Fabric (kvineeth@microsoft.com)
- Implement zoomScale, maximumZoomScale and minimumZoomScale in ScrollView (54227869+anupriya13@users.noreply.github.com)
- Implement body in Image Source (54227869+anupriya13@users.noreply.github.com)

## 0.0.0-canary.941

Wed, 16 Apr 2025 05:25:01 GMT

### Changes

- Add SetProperties method to ReactNativeIsland (30809111+acoates-ms@users.noreply.github.com)
- Make ExperimentalFeatures overridable through props files (julio.rocha@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.260

## 0.0.0-canary.940

Tue, 15 Apr 2025 05:24:25 GMT

### Changes

- Implement decelerationRate in ScrollView (54227869+anupriya13@users.noreply.github.com)
- Implement showsVerticalScrollIndicatorValue and showsVerticalScrollIndicatorValue for ScrollView (54227869+anupriya13@users.noreply.github.com)

## 0.0.0-canary.939

Sat, 12 Apr 2025 05:26:12 GMT

### Changes

- Implement SpellCheck and AutoCorrect for TextInput (54227869+anupriya13@users.noreply.github.com)
- Implement onProgress for Image (54227869+anupriya13@users.noreply.github.com)

## 0.0.0-canary.938

Thu, 10 Apr 2025 05:23:12 GMT

### Changes

- Add ImageRequestParams (54227869+anupriya13@users.noreply.github.com)

## 0.0.0-canary.937

Wed, 09 Apr 2025 05:23:40 GMT

### Changes

- Enforce SendPendingMessages in dispatch queue (julio.rocha@microsoft.com)
- Fix Narrator Bug (34109996+chiaramooney@users.noreply.github.com)
- Use creaternwapp.cmd and creaternwlib.cmd scripts to create new projects in CI (jthysell@microsoft.com)

## 0.0.0-canary.936

Tue, 08 Apr 2025 05:22:59 GMT

### Changes

- Add Custom Font Family support in TextInput (54227869+anupriya13@users.noreply.github.com)
- Update creaternw scripts to use RNW devDependencies (jthysell@microsoft.com)

## 0.0.0-canary.935

Fri, 04 Apr 2025 05:22:09 GMT

### Changes

- Remove old library templates (jthysell@microsoft.com)

## 0.0.0-canary.934

Thu, 03 Apr 2025 05:21:53 GMT

### Changes

- Implement letterSpacing for TextInput (54227869+anupriya13@users.noreply.github.com)

## 0.0.0-canary.933

Wed, 02 Apr 2025 05:22:08 GMT

### Changes

- bump dep (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.259
- Bump @react-native-windows/codegen to v0.0.0-canary.120
- Bump @rnw-scripts/eslint-config to v1.2.33
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.37
- Bump @rnw-scripts/just-task to v2.3.50
- Bump react-native-platform-override to v1.9.52

## 0.0.0-canary.932

Tue, 01 Apr 2025 20:12:38 GMT

### Changes

- Implement OnScrollBeginDrag Event (54227869+anupriya13@users.noreply.github.com)

## 0.0.0-canary.931

Fri, 28 Mar 2025 05:25:50 GMT

### Changes

- Bump folly to v2024.01.01.00 (jthysell@microsoft.com)

## 0.0.0-canary.930

Thu, 27 Mar 2025 05:23:14 GMT

### Changes

- Allow TextInput to scroll (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.929

Wed, 26 Mar 2025 05:26:15 GMT

### Changes

- Allow text components to have children (tatianakapos@microsoft.com)

## 0.0.0-canary.928

Tue, 25 Mar 2025 05:21:49 GMT

### Changes

- Fix use of ExperimentalWinUI3 in CI / Secure PR (jthysell@microsoft.com)
- Button should pass onAccessibilityTap to native (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.927

Sat, 22 Mar 2025 05:24:34 GMT

### Changes

- Add creaternwapp.cmd and creaternwlib.cmd scripts (jthysell@microsoft.com)

## 0.0.0-canary.926

Sat, 15 Mar 2025 05:21:08 GMT

### Changes

- Enable parallel C++ compilation (julio.rocha@microsoft.com)

## 0.0.0-canary.925

Fri, 14 Mar 2025 05:22:28 GMT

### Changes

- Implemented textAlign in TextInput for Fabric (14967941+danielayala94@users.noreply.github.com)

## 0.0.0-canary.924

Thu, 13 Mar 2025 05:21:34 GMT

### Changes

- Add IScrollProvider Implementation (34109996+chiaramooney@users.noreply.github.com)
- Add new .NET projection for Microsoft.ReactNative (jthysell@microsoft.com)

## 0.0.0-canary.923

Wed, 12 Mar 2025 05:22:51 GMT

### Changes

- Add Support for Role Prop (34109996+chiaramooney@users.noreply.github.com)
- Fix bool operator on transparent colors returning false (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.922

Sat, 08 Mar 2025 06:23:48 GMT

### Changes

- Prevent race condition in ConnectSucceeds (julio.rocha@microsoft.com)
- Property updates switching between PlatformColors would no-op (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.921

Fri, 07 Mar 2025 06:27:16 GMT

### Changes

- Implement WinRTWebSocketResource2 stubs (julio.rocha@microsoft.com)
- Fix tooltips in high dpi (30809111+acoates-ms@users.noreply.github.com)
- Components do not lost hover state if pointer leaves window before it leaves the component (30809111+acoates-ms@users.noreply.github.com)
- Fix build issue building component codegen using clang (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.258
- Bump @react-native-windows/codegen to v0.0.0-canary.119

## 0.0.0-canary.920

Thu, 27 Feb 2025 06:33:21 GMT

### Changes

- Fix issue when calling arrange on an RN Island during load (30809111+acoates-ms@users.noreply.github.com)
- Fix stale focus rects left in UI when last focusable component is removed (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.919

Wed, 12 Feb 2025 01:18:59 GMT

### Changes

- fix modal height (tatianakapos@microsoft.com)

## 0.0.0-canary.918

Mon, 10 Feb 2025 23:53:18 GMT

### Changes

- ITextProvider Implementation (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.917

Wed, 05 Feb 2025 18:09:33 GMT

### Changes

- Fix Number.h not copied from react-native core (hampus.sjoberg@protonmail.com)

## 0.0.0-canary.916

Mon, 03 Feb 2025 22:47:30 GMT

### Changes

- Fix react devtools hitting an assert on launch (tatianakapos@microsoft.com)
- TurboModule spec checking should accept hstring for string arguments (30809111+acoates-ms@users.noreply.github.com)
- Fix platform color (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.915

Fri, 31 Jan 2025 18:29:43 GMT

### Changes

- Only build OfficeReact.Win32 with UseFabric enabled (jthysell@microsoft.com)
- Round Focus visuals by default, fix nudge rendering (30809111+acoates-ms@users.noreply.github.com)
- Allow portals to have independent layout constraints and scale factor (30809111+acoates-ms@users.noreply.github.com)
- Basic support for stitching the UIA tree for a ContentIslandComponentView's child (email not defined)
- add modal implementation with PopupWindowSiteBridge (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.257
- Bump @react-native-windows/codegen to v0.0.0-canary.118

## 0.0.0-canary.914

Tue, 28 Jan 2025 20:34:32 GMT

### Changes

- Merge New and Old Arch Microsoft.ReactNative Nuget packages (jthysell@microsoft.com)

## 0.0.0-canary.913

Sat, 25 Jan 2025 06:30:25 GMT

### Changes

- RNIsland UIA fragment root should report parents fragment root (30809111+acoates-ms@users.noreply.github.com)
- Fix crash when currently focused element gets marked as enableFocusRing=false (30809111+acoates-ms@users.noreply.github.com)
- Fix crash running on server 2016 (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.912

Thu, 23 Jan 2025 06:24:57 GMT

### Changes

- Remove Paper-only code from Fabric builds of Microsoft.ReactNative (jthysell@microsoft.com)
- Initial integrate (yajurgrover24@gmail.com)
- Bump @react-native-windows/cli to v0.0.0-canary.256
- Bump @react-native-windows/codegen to v0.0.0-canary.117

## 0.0.0-canary.911

Wed, 22 Jan 2025 06:28:02 GMT

### Changes

- Remove Fork of Layoutable Shadow Node (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.910

Thu, 16 Jan 2025 06:21:27 GMT

### Changes

- Enable basic XamlIsland in rntester within playground app when UseExperimentalWinUI3 is true (50150435+JesseCol@users.noreply.github.com)

## 0.0.0-canary.909

Mon, 13 Jan 2025 18:43:00 GMT

### Changes

- update controltype with accessibilityRole (yajurgrover24@gmail.com)

## 0.0.0-canary.908

Sat, 11 Jan 2025 06:30:39 GMT

### Changes

- Update WinUI3ExperimentalVersion from 1.6.240701003-experimental2 to 1.7.250109001-experimental2 (50150435+JesseCol@users.noreply.github.com)
- Rework modal implementation to use public APIs (30809111+acoates-ms@users.noreply.github.com)
- Integrate 12/31 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.255
- Bump @react-native-windows/codegen to v0.0.0-canary.116
- Bump @rnw-scripts/eslint-config to v1.2.32
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.36
- Bump @rnw-scripts/just-task to v2.3.49
- Bump react-native-platform-override to v1.9.51

## 0.0.0-canary.907

Fri, 10 Jan 2025 06:23:19 GMT

### Changes

- Integrate 12/20 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.254
- Bump @react-native-windows/codegen to v0.0.0-canary.115
- Bump @rnw-scripts/eslint-config to v1.2.31
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.35
- Bump @rnw-scripts/just-task to v2.3.48
- Bump react-native-platform-override to v1.9.50

## 0.0.0-canary.906

Thu, 09 Jan 2025 06:22:46 GMT

### Changes

- Stop disabling warning 4244 because BinSkim fails if it sees one (jthysell@microsoft.com)
- std::aligned_storage is deprecated (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.253

## 0.0.0-canary.905

Wed, 08 Jan 2025 06:31:13 GMT

### Changes

- Integrate 12/10 (34109996+chiaramooney@users.noreply.github.com)
- Fix calls to std::mutex::lock (vmorozov@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.252

## 0.0.0-canary.904

Fri, 20 Dec 2024 06:22:28 GMT

### Changes

- integrate 0.78.0-nightly-20241201-91e217ff5 (email not defined)
- IRangeValue Provider (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.903

Wed, 18 Dec 2024 06:22:24 GMT

### Changes

- Implement ISelectionProvider and ISelectionItemProvider (34109996+chiaramooney@users.noreply.github.com)
- integrate RN-Nightly 0.77.0-nightly-20241125-4cffff35e (email not defined)

## 0.0.0-canary.902

Sat, 14 Dec 2024 06:29:13 GMT

### Changes

- Use WebSocket factory in PkgInspectorConnection (julio.rocha@microsoft.com)
- Integrate RN Nighlty 0.77.0-nightly-20241118-3986eefed (tatianakapos@microsoft.com)

## 0.0.0-canary.901

Wed, 11 Dec 2024 06:21:14 GMT

### Changes

- add windows folder to file list (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.251

## 0.0.0-canary.900

Tue, 10 Dec 2024 06:29:30 GMT

### Changes

- Add ability to override UpdateLayoutMetrics and VisualToMountChildrenInto (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.250
- Bump @react-native-windows/codegen to v0.0.0-canary.114

## 0.0.0-canary.899

Fri, 06 Dec 2024 06:22:27 GMT

### Changes

- Integrate 10/31 (yajurgrover24@gmail.com)

## 0.0.0-canary.898

Thu, 05 Dec 2024 06:20:53 GMT

### Changes

- Key and mouse events require a stacking context (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.897

Wed, 04 Dec 2024 06:26:56 GMT

### Changes

- implement onDismiss and remove titlebar from Modal (tatianakapos@microsoft.com)
- Re-enable most Desktop integration tests (julio.rocha@microsoft.com)
- Implement cursor property (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.896

Sat, 23 Nov 2024 06:23:16 GMT

### Changes

- Integrate 10/20 (yajurgrover24@gmail.com)
- Bump @react-native-windows/cli to v0.0.0-canary.249
- Bump @react-native-windows/codegen to v0.0.0-canary.113

## 0.0.0-canary.895

Tue, 19 Nov 2024 06:29:47 GMT

### Changes

- Fix Modal position, disable input to parent hwnd, and add onShow (tatianakapos@microsoft.com)

## 0.0.0-canary.894

Fri, 15 Nov 2024 06:22:29 GMT

### Changes

- test integrate 10/15 (yajurgrover24@gmail.com)
- Bump @react-native-windows/cli to v0.0.0-canary.248
- Bump @react-native-windows/codegen to v0.0.0-canary.112

## 0.0.0-canary.893

Thu, 14 Nov 2024 06:22:59 GMT

### Changes

- bump dotnet target version (yajurgrover24@gmail.com)

## 0.0.0-canary.892

Wed, 13 Nov 2024 06:21:47 GMT

### Changes

- Fix focus visuals being obscured by adjacent views (53619745+rnbot@users.noreply.github.com)

## 0.0.0-canary.891

Tue, 12 Nov 2024 06:27:59 GMT

### Changes

- Adding quotes around codegen tool executeable path and response file path so that users with spaces in their user directory can build cs projects (6237394+Swinkid@users.noreply.github.com)

## 0.0.0-canary.890

Fri, 08 Nov 2024 06:20:38 GMT

### Changes

- Add RnwNewArch property and RNW_NEW_ARCH constants when building projects for the new architecture (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.247
- Bump @react-native-windows/codegen to v0.0.0-canary.111

## 0.0.0-canary.889

Thu, 07 Nov 2024 06:24:18 GMT

### Changes

- Integrate 10/10 (yajurgrover24@gmail.com)
- Export MS.RN.Color ctor in Office dll (30809111+acoates-ms@users.noreply.github.com)
- TextInput caret becomes visible on non-focused TextInputs on resize (53619745+rnbot@users.noreply.github.com)

## 0.0.0-canary.888

Wed, 06 Nov 2024 06:26:31 GMT

### Changes

- Update to the latest Microsoft.NETCore.UniversalWindowsPlatform (jthysell@microsoft.com)

## 0.0.0-canary.887

Tue, 05 Nov 2024 06:27:17 GMT

### Changes

- Add timeout to JS bundle creation in release builds (jthysell@microsoft.com)

## 0.0.0-canary.886

Sun, 03 Nov 2024 05:28:15 GMT

### Changes

- Fix issue with prop cloning with custom native props (53619745+rnbot@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.246
- Bump @react-native-windows/codegen to v0.0.0-canary.110

## 0.0.0-canary.885

Sat, 02 Nov 2024 05:28:15 GMT

### Changes

- Fixing text components not rendering a border with Paper (sawalker@microsoft.com)
- Implement accessibilityState checked (34109996+chiaramooney@users.noreply.github.com)
- adds default modal that hosts fabric components (tatianakapos@microsoft.com)
- Update some packages*.json files after the WinAppSDK udpate (50150435+JesseCol@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.245
- Bump @react-native-windows/codegen to v0.0.0-canary.109

## 0.0.0-canary.884

Fri, 01 Nov 2024 05:22:37 GMT

### Changes

- Update RNW CLI to preserve and re-use `init-windows` arguments (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.244

## 0.0.0-canary.883

Thu, 31 Oct 2024 05:28:13 GMT

### Changes

- Fix flatten style running multiple times" (tatianakapos@microsoft.com)

## 0.0.0-canary.882

Sat, 26 Oct 2024 05:28:07 GMT

### Changes

- Temporarily disable code-signing of NuGet packages (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.243

## 0.0.0-canary.881

Fri, 25 Oct 2024 05:21:20 GMT

### Changes

- Focus should notify island host when tab loop wraps to give host oportunity to take focus (30809111+acoates-ms@users.noreply.github.com)
- Default scroll to bring a component into view should have padding around the viewport (30809111+acoates-ms@users.noreply.github.com)
- Add very basic box-shadow support (30809111+acoates-ms@users.noreply.github.com)
- Update focus visuals to use cornerRadius and inner/outer strokes. (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.880

Wed, 23 Oct 2024 05:31:16 GMT

### Changes

- Fix ignore files and update cli timeout (jthysell@microsoft.com)
- Update Provider Guardrails (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.879

Tue, 22 Oct 2024 05:26:27 GMT

### Changes

- Cleanup ReactNativeAppBuilder and ReactNativeWin32App (jthysell@microsoft.com)

## 0.0.0-canary.878

Sat, 19 Oct 2024 05:29:45 GMT

### Changes

- Update WinAppSDK from 1.5 to 1.6 (1.6.240923002) (winappsdkdata_bot@microsoft.com)
- Introduced autocapitalize prop in TextInput (14967941+danielayala94@users.noreply.github.com)
- Fix repo linting with prettier (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.242
- Bump @react-native-windows/codegen to v0.0.0-canary.108
- Bump @rnw-scripts/eslint-config to v1.2.30
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.34
- Bump @rnw-scripts/just-task to v2.3.47
- Bump react-native-platform-override to v1.9.49

## 0.0.0-canary.877

Wed, 16 Oct 2024 05:20:55 GMT

### Changes

- integrate rn nightly 0.77.0-nightly-20241001-223e98cc4 (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.241
- Bump @react-native-windows/codegen to v0.0.0-canary.107

## 0.0.0-canary.876

Tue, 15 Oct 2024 05:26:25 GMT

### Changes

- Support AccessibilityState: Busy (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.875

Sat, 12 Oct 2024 05:22:56 GMT

### Changes

- Fix RootComponentView leak (53619745+rnbot@users.noreply.github.com)
- [Fabric] implement view tooltip property (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.874

Thu, 10 Oct 2024 18:14:31 GMT

### Changes

- Create hybrid CppLib props/targets (jthysell@microsoft.com)
- Update to @react-native-community/cli@15.0.0-alpha.2 (jthysell@microsoft.com)
- Implement IExpandCollapseProvider (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.240

## 0.0.0-canary.873

Tue, 08 Oct 2024 19:23:40 GMT

### Changes

- Use a legacy native module binding that always returns null in bridgeless mode (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.872

Mon, 07 Oct 2024 19:54:23 GMT

### Changes

- SampleTurboModule only works as a turbomodule, so do not install it when using web debugger (30809111+acoates-ms@users.noreply.github.com)
- integrate RN nightly 0.77.0-nightly-20240921-1747f57c6 (tatianakapos@microsoft.com)
- Exclude NuGet package lock files from NPM packages (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.239
- Bump @react-native-windows/codegen to v0.0.0-canary.106
- Bump @rnw-scripts/eslint-config to v1.2.29
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.33
- Bump @rnw-scripts/just-task to v2.3.46
- Bump react-native-platform-override to v1.9.48

## 0.0.0-canary.871

Mon, 30 Sep 2024 16:33:12 GMT

### Changes

- Update cpp-app template (10109130+sharath2727@users.noreply.github.com)

## 0.0.0-canary.869

Thu, 26 Sep 2024 17:38:23 GMT

### Changes

- [Fabric] LayoutDirection and FontSizeMultiplier support (30809111+acoates-ms@users.noreply.github.com)
- add invoke support for link (yajurgrover24@gmail.com)
- RN Integration 9/9 (1422161+marlenecota@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.237
- Bump @react-native-windows/codegen to v0.0.0-canary.104
- Bump @rnw-scripts/eslint-config to v1.2.27
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.31
- Bump @rnw-scripts/just-task to v2.3.44
- Bump react-native-platform-override to v1.9.46

## 0.0.0-canary.868

Mon, 16 Sep 2024 21:21:14 GMT

### Changes

- [Fabric] Add FocusNavigationDirection and allow overriding of default command handling (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.236
- Bump @react-native-windows/codegen to v0.0.0-canary.103

## 0.0.0-canary.867

Wed, 11 Sep 2024 20:06:16 GMT

### Changes

- [Fabric] Enable ScrollView touch scrolling (30809111+acoates-ms@users.noreply.github.com)
- Create separate NuGet restore lock files for Fabric builds (jthysell@microsoft.com)
- [Fabric] LogBox should destroy its window on instance shutdown (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.866

Tue, 10 Sep 2024 05:15:18 GMT

### Changes

- Automatically set EnableSourceLink for in-repo builds only (jthysell@microsoft.com)
- Add Implementation for accessibilityActions (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.865

Sat, 07 Sep 2024 05:14:12 GMT

### Changes

- Integrate 8/31 (34109996+chiaramooney@users.noreply.github.com)
- switch to optimized text (tatianakapos@microsoft.com)
- Fix to enable update of @types/react (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.235
- Bump @react-native-windows/codegen to v0.0.0-canary.102

## 0.0.0-canary.864

Fri, 06 Sep 2024 05:14:01 GMT

### Changes

- CreateVisual handler should have reference to view (30809111+acoates-ms@users.noreply.github.com)
- Add Support for Toggle Provider (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.234
- Bump @react-native-windows/codegen to v0.0.0-canary.101

## 0.0.0-canary.863

Thu, 05 Sep 2024 05:13:45 GMT

### Changes

- Integrate 8/20 (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.862

Sat, 31 Aug 2024 05:22:20 GMT

### Changes

- [Fabric] Enable implementation of custom events on custom components (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Fix ScrollViewComponentView object leak (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.861

Fri, 30 Aug 2024 05:14:22 GMT

### Changes

- Rework custom components to not rely on open compose patterns (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.860

Wed, 28 Aug 2024 05:14:45 GMT

### Changes

- Linking.getInitialURL should return null by default instead of empty string (30809111+acoates-ms@users.noreply.github.com)
- integrate 0.76.0-nightly-20240816-17017d2b8 (tatianakapos@microsoft.com)
- Add Tests (34109996+chiaramooney@users.noreply.github.com)
- Enable Timer TurboModule for Desktop (vmorozov@microsoft.com)

## 0.0.0-canary.859

Tue, 27 Aug 2024 05:13:39 GMT

### Changes

- replace IAppData.TemporaryFolder with GetTempPathW (aeulitz@outlook.com)
- Switch New Architecture templates to use prebuilt NuGets (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.233

## 0.0.0-canary.858

Thu, 22 Aug 2024 05:24:28 GMT

### Changes

- integrate react native nightly 7-19 (tatianakapos@microsoft.com)

## 0.0.0-canary.857

Wed, 21 Aug 2024 05:14:40 GMT

### Changes

- [Fabric] Fix crash when running inspect (30809111+acoates-ms@users.noreply.github.com)
- Update templates to calculate rnwPath for *.sln files (jthysell@microsoft.com)
- Adjust Support for IValueProvider (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.232

## 0.0.0-canary.856

Tue, 20 Aug 2024 05:15:39 GMT

### Changes

- Align <WarningLevel> across app/templates (1422161+marlenecota@users.noreply.github.com)
- [Fabric] Fixes a crash that happens on release builds (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.855

Fri, 16 Aug 2024 05:13:08 GMT

### Changes

- Bump minimum VS version to 17.11.0 (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.231

## 0.0.0-canary.854

Wed, 14 Aug 2024 05:14:30 GMT

### Changes

- Add support for turbomodule eventemitters, and codegen (30809111+acoates-ms@users.noreply.github.com)
- Enforce StatusBarManger module aligns with Spec (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.230
- Bump @react-native-windows/codegen to v0.0.0-canary.100

## 0.0.0-canary.853

Sat, 10 Aug 2024 05:14:50 GMT

### Changes

- Setup reactnativewin32 app (10109130+sharath2727@users.noreply.github.com)

## 0.0.0-canary.852

Thu, 08 Aug 2024 05:16:50 GMT

### Changes

- Integrate 7/1 (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.229
- Bump @react-native-windows/codegen to v0.0.0-canary.99
- Bump @rnw-scripts/eslint-config to v1.2.26
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.30
- Bump @rnw-scripts/just-task to v2.3.43
- Bump react-native-platform-override to v1.9.45

## 0.0.0-canary.851

Wed, 07 Aug 2024 05:15:04 GMT

### Changes

- [Fabric] Custom ShadowNode's are never released (30809111+acoates-ms@users.noreply.github.com)
- Implement SampleTurboModule (jthysell@microsoft.com)

## 0.0.0-canary.850

Tue, 06 Aug 2024 05:15:23 GMT

### Changes

- Add Support for AccessibilityPosInSet (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.849

Fri, 02 Aug 2024 05:15:48 GMT

### Changes

- Upgrade to boost 1.83 (julio.rocha@microsoft.com)

## 0.0.0-canary.848

Thu, 01 Aug 2024 18:42:00 GMT

### Changes

- add version checks for uses of XamlRoot (julie@vendora.io)

## 0.0.0-canary.847

Sat, 27 Jul 2024 05:13:53 GMT

### Changes

- Make appearanceChanged event consistent with Android/iOS (erozell@outlook.com)

## 0.0.0-canary.846

Fri, 26 Jul 2024 05:14:21 GMT

### Changes

- Use Node's UUIDv4 implementation (4123478+tido64@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.228

## 0.0.0-canary.845

Thu, 25 Jul 2024 05:13:50 GMT

### Changes

- Don't override Hermes platform for ARM64EC (julio.rocha@microsoft.com)
- Increase method effective parameters to 8 (10109130+sharath2727@users.noreply.github.com)

## 0.0.0-canary.844

Wed, 24 Jul 2024 05:24:33 GMT

### Changes

- Fix flyout (tatianakapos@microsoft.com)
- integrate 6/14 (yajurgrover24@gmail.com)
- Bump @react-native-windows/cli to v0.0.0-canary.227
- Bump @react-native-windows/codegen to v0.0.0-canary.98
- Bump @rnw-scripts/eslint-config to v1.2.25
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.29
- Bump @rnw-scripts/just-task to v2.3.42
- Bump react-native-platform-override to v1.9.44

## 0.0.0-canary.843

Thu, 18 Jul 2024 05:15:23 GMT

### Changes

- [Fabric] call reportMount to implement UIManagerMountHook support (30809111+acoates-ms@users.noreply.github.com)
- Updating native WebSocket header logic to match RN (sawalker@microsoft.com)
- [Fabric] Text renders borders twice (30809111+acoates-ms@users.noreply.github.com)
- Resolve transform before animation (10109130+sharath2727@users.noreply.github.com)
- [Fabric] Fix image component reference cycle (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.842

Fri, 12 Jul 2024 05:15:36 GMT

### Changes

- [Fabric] Move to WinAppSDK types for KeyStatus, and ensure usages account for locked flag (30809111+acoates-ms@users.noreply.github.com)
- Fix scrollview (10109130+sharath2727@users.noreply.github.com)

## 0.0.0-canary.841

Thu, 11 Jul 2024 05:15:32 GMT

### Changes

- Add image response APIs to win32 exports (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.840

Wed, 10 Jul 2024 05:15:29 GMT

### Changes

- Handle changes to borderradius (30809111+acoates-ms@users.noreply.github.com)
- Update Desktop NUSPEC to use ARM64EC (julio.rocha@microsoft.com)
- Integrate 6/13 (yajurgrover24@gmail.com)
- Bump @react-native-windows/cli to v0.0.0-canary.226
- Bump @react-native-windows/codegen to v0.0.0-canary.97
- Bump @rnw-scripts/eslint-config to v1.2.24
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.28
- Bump @rnw-scripts/just-task to v2.3.41
- Bump react-native-platform-override to v1.9.43

## 0.0.0-canary.839

Thu, 04 Jul 2024 05:15:29 GMT

### Changes

- Update SampleAppFabric to use ReactNativeAppBuilder (10109130+sharath2727@users.noreply.github.com)
- [Fabric] Handle scalefactor changes (30809111+acoates-ms@users.noreply.github.com)
- Patch yoga to handle dynamic scale changes (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.838

Sat, 29 Jun 2024 05:17:15 GMT

### Changes

- Keep borderBottomWidth same before and after pressed (10109130+sharath2727@users.noreply.github.com)

## 0.0.0-canary.837

Fri, 28 Jun 2024 05:15:52 GMT

### Changes

- Bump @react-native-windows/cli to v0.0.0-canary.225

## 0.0.0-canary.836

Thu, 27 Jun 2024 05:20:59 GMT

### Changes

- Fix incorrect loading of shared.vcxitems (10109130+sharath2727@users.noreply.github.com)

## 0.0.0-canary.835

Wed, 26 Jun 2024 05:15:03 GMT

### Changes

- Introduce ReactNativeAppBuilder.idl (10109130+sharath2727@users.noreply.github.com)

## 0.0.0-canary.834

Tue, 25 Jun 2024 05:16:02 GMT

### Changes

- Fix Dependency Script (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.833

Sat, 22 Jun 2024 05:15:16 GMT

### Changes

- Default Switch Should Be Accessible (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.224

## 0.0.0-canary.832

Fri, 21 Jun 2024 05:17:50 GMT

### Changes

- Bump @react-native-windows/cli to v0.0.0-canary.223
- Bump @react-native-windows/codegen to v0.0.0-canary.96
- Bump react-native-platform-override to v1.9.42

## 0.0.0-canary.831

Wed, 19 Jun 2024 05:14:43 GMT

### Changes

- Enable devMode with react-native init-windows old/* templates (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.222

## 0.0.0-canary.830

Wed, 12 Jun 2024 05:16:24 GMT

### Changes

- Integrate 6/10 (yajurgrover24@gmail.com)
- Bump @react-native-windows/cli to v0.0.0-canary.221
- Bump @react-native-windows/codegen to v0.0.0-canary.95
- Bump @rnw-scripts/eslint-config to v1.2.23
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.27
- Bump @rnw-scripts/just-task to v2.3.40
- Bump react-native-platform-override to v1.9.41

## 0.0.0-canary.829

Tue, 11 Jun 2024 05:17:19 GMT

### Changes

- Remove OpenSSL from Desktop LIB and DLL (julio.rocha@microsoft.com)
- Port Desktop DLL to ARM64EC (julio.rocha@microsoft.com)

## 0.0.0-canary.828

Sat, 08 Jun 2024 05:17:57 GMT

### Changes

- [Fabric] Touch pointer moved was being reported to richedit as a pointerup (30809111+acoates-ms@users.noreply.github.com)
- Add ability to override the ViewStyle of the root View component (30809111+acoates-ms@users.noreply.github.com)
- Integrate 5/31 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.220
- Bump @react-native-windows/codegen to v0.0.0-canary.94
- Bump @rnw-scripts/eslint-config to v1.2.22
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.26
- Bump @rnw-scripts/just-task to v2.3.39
- Bump react-native-platform-override to v1.9.40

## 0.0.0-canary.827

Fri, 07 Jun 2024 05:16:19 GMT

### Changes

- Rename CompositionRootView to ReactNativeIsland (10109130+sharath2727@users.noreply.github.com)

## 0.0.0-canary.826

Thu, 06 Jun 2024 05:17:00 GMT

### Changes

- AsynchronousEventBeat can get locked where it will not beat anymore (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.825

Wed, 05 Jun 2024 05:18:10 GMT

### Changes

- Sorts imports and fixes modernizes types for Flyout component (ericroz@meta.com)
- Upgrade to Windows SDK 10.0.22621.0 (julio.rocha@microsoft.com)
- Use prettier-plugin-hermes-parser to match upstream settings (erozell@outlook.com)
- Bump @react-native-windows/cli to v0.0.0-canary.219
- Bump @react-native-windows/codegen to v0.0.0-canary.93
- Bump @rnw-scripts/just-task to v2.3.38
- Bump react-native-platform-override to v1.9.39

## 0.0.0-canary.824

Tue, 04 Jun 2024 05:18:35 GMT

### Changes

- Integrate 5/25 (34109996+chiaramooney@users.noreply.github.com)
- [Fabric] Support blob: images, and provide better image.onError callbacks (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.218
- Bump @react-native-windows/codegen to v0.0.0-canary.92
- Bump @rnw-scripts/eslint-config to v1.2.21
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.25
- Bump @rnw-scripts/just-task to v2.3.37
- Bump react-native-platform-override to v1.9.38

## 0.0.0-canary.823

Sat, 01 Jun 2024 05:21:30 GMT

### Changes

- Integrate 5/14 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.217
- Bump @react-native-windows/codegen to v0.0.0-canary.91
- Bump @rnw-scripts/eslint-config to v1.2.20
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.24
- Bump @rnw-scripts/just-task to v2.3.36
- Bump react-native-platform-override to v1.9.37

## 0.0.0-canary.822

Thu, 30 May 2024 05:18:26 GMT

### Changes

- RN Integration 05/11 (1422161+marlenecota@users.noreply.github.com)
- Folly and Fmt CodeQL patches (1422161+marlenecota@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.216
- Bump @react-native-windows/codegen to v0.0.0-canary.90
- Bump @rnw-scripts/eslint-config to v1.2.19
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.23
- Bump @rnw-scripts/just-task to v2.3.35
- Bump react-native-platform-override to v1.9.36

## 0.0.0-canary.821

Wed, 29 May 2024 05:20:02 GMT

### Changes

- APIs to enable RootViews that size to content (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.820

Fri, 24 May 2024 05:17:25 GMT

### Changes

- remove flatlist fork (email not defined)

## 0.0.0-canary.819

Thu, 23 May 2024 05:17:50 GMT

### Changes

- RN Integration 05/02 (1422161+marlenecota@users.noreply.github.com)
- RN Integration 04/27 (1422161+marlenecota@users.noreply.github.com)
- Fork Folly files to patch CodeQL warnings (1422161+marlenecota@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.215
- Bump @react-native-windows/codegen to v0.0.0-canary.89
- Bump @rnw-scripts/eslint-config to v1.2.18
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.22
- Bump @rnw-scripts/just-task to v2.3.34
- Bump react-native-platform-override to v1.9.35

## 0.0.0-canary.818

Wed, 22 May 2024 05:18:17 GMT

### Changes

- RN Integration 04/20 (1422161+marlenecota@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.214
- Bump @react-native-windows/codegen to v0.0.0-canary.88
- Bump @rnw-scripts/eslint-config to v1.2.17
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.21
- Bump @rnw-scripts/just-task to v2.3.33
- Bump react-native-platform-override to v1.9.34

## 0.0.0-canary.817

Tue, 21 May 2024 05:14:34 GMT

### Changes

- [Fabric] Add various native focus APIs (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.816

Wed, 15 May 2024 05:14:53 GMT

### Changes

- 0413 integration (email not defined)
- Bump @react-native-windows/cli to v0.0.0-canary.213
- Bump @react-native-windows/codegen to v0.0.0-canary.87
- Bump @rnw-scripts/eslint-config to v1.2.16
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.20
- Bump @rnw-scripts/just-task to v2.3.32
- Bump react-native-platform-override to v1.9.33

## 0.0.0-canary.815

Tue, 14 May 2024 05:17:51 GMT

### Changes

- Preventing crash when passing null children to view with no-hide-descendents (30809111+acoates-ms@users.noreply.github.com)
- Expose ImageProps from ImageComponentView's and add ImageSource type (30809111+acoates-ms@users.noreply.github.com)
- Renames TM spec (ericroz@meta.com)
- ViewComponentView should be activatable from rn-win32.dll (30809111+acoates-ms@users.noreply.github.com)
- Use view() instead of str(), starts_with() instead of _Starts_with() (nate@bracy.dev)

## 0.0.0-canary.814

Sat, 11 May 2024 05:18:29 GMT

### Changes

- integrate rn nightly 4/5/2024 (email not defined)
- Expose CompositionContext from CreateCompositionComponentViewArgs (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.212
- Bump @react-native-windows/codegen to v0.0.0-canary.86
- Bump @rnw-scripts/eslint-config to v1.2.15
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.19
- Bump @rnw-scripts/just-task to v2.3.31
- Bump react-native-platform-override to v1.9.32

## 0.0.0-canary.813

Fri, 10 May 2024 05:18:21 GMT

### Changes

- Change Hermes package version to 0.1.21 (vmorozov@microsoft.com)

## 0.0.0-canary.812

Thu, 09 May 2024 05:18:44 GMT

### Changes

- Move UriHandler registration to PackageProvider (30809111+acoates-ms@users.noreply.github.com)
- integrate react-native-3-21 (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.211
- Bump @react-native-windows/codegen to v0.0.0-canary.85
- Bump @rnw-scripts/eslint-config to v1.2.14
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.18
- Bump @rnw-scripts/just-task to v2.3.30
- Bump react-native-platform-override to v1.9.31

## 0.0.0-canary.811

Tue, 07 May 2024 05:15:36 GMT

### Changes

- [Fabric] Add support for data: images (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.810

Sat, 04 May 2024 05:18:09 GMT

### Changes

- [cpp-lib] Fix typo in metro.config.js (email not defined)
- Add ability to provide custom image uri handlers (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.809

Wed, 01 May 2024 05:15:55 GMT

### Changes

- Rework custom resources API (30809111+acoates-ms@users.noreply.github.com)
- Fix a reference cycle between CompositionRootView and CompositionEventHandler (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.808

Tue, 30 Apr 2024 05:15:58 GMT

### Changes

- Ensure D2D device context is not used outside Begin/End draw (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.807

Sat, 27 Apr 2024 05:16:26 GMT

### Changes

- Dont use CoreWindow to determine key state (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.806

Fri, 26 Apr 2024 05:16:48 GMT

### Changes

- CodeQL fixes (email not defined)
- Bump @react-native-windows/cli to v0.0.0-canary.210
- Bump react-native-platform-override to v1.9.30

## 0.0.0-canary.805

Thu, 25 Apr 2024 20:12:44 GMT

### Changes

- Handle dpi during drawing more consistently (30809111+acoates-ms@users.noreply.github.com)
- Integrate 3/7 (yajurgrover24@gmail.com)
- Bump @react-native-windows/cli to v0.0.0-canary.209
- Bump @react-native-windows/codegen to v0.0.0-canary.84
- Bump @rnw-scripts/eslint-config to v1.2.13
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.17
- Bump @rnw-scripts/just-task to v2.3.29
- Bump react-native-platform-override to v1.9.29

## 0.0.0-canary.804

Wed, 24 Apr 2024 05:15:12 GMT

### Changes

- Move CompositionSwitcher to Experimental namespace (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.803

Tue, 23 Apr 2024 05:15:26 GMT

### Changes

- Package Playground Composition (jthysell@microsoft.com)

## 0.0.0-canary.802

Wed, 17 Apr 2024 05:14:47 GMT

### Changes

- Handling for long asset paths (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.801

Wed, 10 Apr 2024 05:18:19 GMT

### Changes

- Partial implementation of TextLayoutManager::measureLines (30809111+acoates-ms@users.noreply.github.com)
- integrate 2/29 (yajurgrover24@gmail.com)
- Bump @react-native-windows/cli to v0.0.0-canary.208
- Bump @react-native-windows/codegen to v0.0.0-canary.83
- Bump @rnw-scripts/eslint-config to v1.2.11
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.15
- Bump @rnw-scripts/just-task to v2.3.27
- Bump react-native-platform-override to v1.9.27

## 0.0.0-canary.800

Tue, 09 Apr 2024 05:15:27 GMT

### Changes

- Rework EventPhase type to avoid using TS enum (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.799

Sat, 06 Apr 2024 05:16:35 GMT

### Changes

- Fix Microsoft.ReactNative.IntegrationTests to run with Fabric (jthysell@microsoft.com)

## 0.0.0-canary.798

Wed, 03 Apr 2024 05:15:20 GMT

### Changes

- fix OnSelectionChanged running multiple times (tatianakapos@microsoft.com)

## 0.0.0-canary.797

Tue, 02 Apr 2024 17:57:27 GMT

### Changes

- Add builds and nugets for MS.RN Fabric (jthysell@microsoft.com)

## 0.0.0-canary.796

Sat, 30 Mar 2024 05:18:04 GMT

### Changes

- initial 2/21 integrate (yajurgrover24@gmail.com)
- Remove unnecessary imports from Timer.idl (ericroz@meta.com)
- Bump @react-native-windows/cli to v0.0.0-canary.207
- Bump @react-native-windows/codegen to v0.0.0-canary.82
- Bump @rnw-scripts/eslint-config to v1.2.10
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.14
- Bump @rnw-scripts/just-task to v2.3.26
- Bump react-native-platform-override to v1.9.26

## 0.0.0-canary.795

Fri, 29 Mar 2024 05:15:22 GMT

### Changes

- Clang portable header fix (ericroz@meta.com)
- Release render target before calling enddraw (30809111+acoates-ms@users.noreply.github.com)
- Remove previous SizeChanged event listener when reloading the app (ericroz@meta.com)
- Use std:: coroutines for compatibility with C++20 and Clang 17 (ericroz@meta.com)
- Support WinAppSDK + cppwinrt 2.240111.5 (erozell@outlook.com)

## 0.0.0-canary.794

Wed, 27 Mar 2024 05:17:31 GMT

### Changes

- [Fabric] Fix hang on shutdown when JS instance failed to start (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.793

Sat, 23 Mar 2024 05:17:00 GMT

### Changes

- Extract RenderText into helper function (30809111+acoates-ms@users.noreply.github.com)
- Integrate 2/1 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.206
- Bump @react-native-windows/codegen to v0.0.0-canary.81
- Bump @rnw-scripts/eslint-config to v1.2.9
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.13
- Bump @rnw-scripts/just-task to v2.3.25
- Bump react-native-platform-override to v1.9.25

## 0.0.0-canary.792

Fri, 22 Mar 2024 05:15:47 GMT

### Changes

- Enable custom timer factory to be provided (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Update ActivityIndicator to newer visuals (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.791

Thu, 21 Mar 2024 05:14:45 GMT

### Changes

- Implement test website (julio.rocha@microsoft.com)

## 0.0.0-canary.790

Wed, 20 Mar 2024 05:16:36 GMT

### Changes

- Bump Microsoft.Windows.CppWinRT to 2.0.230706.1 (jthysell@microsoft.com)

## 0.0.0-canary.789

Tue, 19 Mar 2024 05:17:45 GMT

### Changes

- Ensure Hermes Inspector in bridgeless (30809111+acoates-ms@users.noreply.github.com)
- Bump WindowsAppSDK version to 1.5.240227000 (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.205

## 0.0.0-canary.788

Wed, 13 Mar 2024 05:14:11 GMT

### Changes

- Minor clean up for headers for Office consumption (30809111+acoates-ms@users.noreply.github.com)
- Make HTTP origin value an instance member (julio.rocha@microsoft.com)

## 0.0.0-canary.787

Tue, 12 Mar 2024 05:15:10 GMT

### Changes

- [Fabric] Implement LoadingUI and DebuggingOverlay (30809111+acoates-ms@users.noreply.github.com)
- Rename WindowsCompositionContextHelper -> SystemCompositionContextHelper (30809111+acoates-ms@users.noreply.github.com)
- Adds ARIA role support to Paper UIManager (erozell@outlook.com)
- Add UIBatchingQueue to bridgeless mode (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.786

Sat, 09 Mar 2024 06:16:03 GMT

### Changes

- Remove unused globals from Fabric template (4123478+tido64@users.noreply.github.com)

## 0.0.0-canary.785

Fri, 08 Mar 2024 06:15:54 GMT

### Changes

- proper disabled prop fix (yajurgrover24@gmail.com)

## 0.0.0-canary.784

Thu, 07 Mar 2024 06:16:47 GMT

### Changes

- Better align native and JS view configs (30809111+acoates-ms@users.noreply.github.com)
- Integrate 1/26 (34109996+chiaramooney@users.noreply.github.com)
- Adds option to set Non-ABI Runtime instance (erozell@outlook.com)
- Bump @react-native-windows/cli to v0.0.0-canary.204
- Bump @react-native-windows/codegen to v0.0.0-canary.80
- Bump @rnw-scripts/eslint-config to v1.2.8
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.12
- Bump @rnw-scripts/just-task to v2.3.24
- Bump react-native-platform-override to v1.9.24

## 0.0.0-canary.783

Wed, 06 Mar 2024 06:16:51 GMT

### Changes

- Enable bridgeless by default for fabric apps (30809111+acoates-ms@users.noreply.github.com)
- Enable bridgeless by default for fabric apps (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.782

Tue, 05 Mar 2024 06:16:50 GMT

### Changes

- Export getRuntimeExecutor for internal usage (30809111+acoates-ms@users.noreply.github.com)
- Omit trailing slash in Origin header (julio.rocha@microsoft.com)

## 0.0.0-canary.781

Sat, 02 Mar 2024 06:15:01 GMT

### Changes

- Add experimental Bridgeless mode (30809111+acoates-ms@users.noreply.github.com)
- add window to Modal (tatianakapos@microsoft.com)

## 0.0.0-canary.780

Fri, 01 Mar 2024 06:18:16 GMT

### Changes

- Integrate 1/22 (34109996+chiaramooney@users.noreply.github.com)
- add fabric onKeyPress to textinput (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.203
- Bump @react-native-windows/codegen to v0.0.0-canary.79
- Bump @rnw-scripts/eslint-config to v1.2.7
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.11
- Bump @rnw-scripts/just-task to v2.3.23
- Bump react-native-platform-override to v1.9.23

## 0.0.0-canary.779

Thu, 29 Feb 2024 06:26:00 GMT

### Changes

- Add packaging to e2e-test-app-fabric (jthysell@microsoft.com)
- Remove TurboModuleBinding fork (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.778

Tue, 27 Feb 2024 06:18:05 GMT

### Changes

- [Fabric] Add AbiShadowNode for non View custom components (30809111+acoates-ms@users.noreply.github.com)
- Update rn-integrate script to more aggressively update align dependencies (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.202
- Bump @react-native-windows/codegen to v0.0.0-canary.78
- Bump @rnw-scripts/eslint-config to v1.2.6
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.10
- Bump @rnw-scripts/just-task to v2.3.22
- Bump react-native-platform-override to v1.9.22

## 0.0.0-canary.777

Sat, 24 Feb 2024 06:17:17 GMT

### Changes

- Migrate src directory to src-win (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.201
- Bump @react-native-windows/codegen to v0.0.0-canary.77
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.9
- Bump @rnw-scripts/just-task to v2.3.21
- Bump react-native-platform-override to v1.9.21

## 0.0.0-canary.776

Fri, 23 Feb 2024 06:16:34 GMT

### Changes

- Fix loading images from `file://` URIs (jthysell@microsoft.com)
- Fix issue with new arch cpp-app apps not finding the bundle in release builds (jthysell@microsoft.com)

## 0.0.0-canary.775

Thu, 22 Feb 2024 06:16:36 GMT

### Changes

- Update WinAppSDK versions to latest public builds (jthysell@microsoft.com)
- Updated min VS version in dependency script (yajurgrover24@gmail.com)
- Bump @react-native-windows/cli to v0.0.0-canary.200

## 0.0.0-canary.774

Wed, 21 Feb 2024 06:17:46 GMT

### Changes

- sumbitkeyevents working with shift (tatianakapos@microsoft.com)

## 0.0.0-canary.773

Fri, 16 Feb 2024 06:16:12 GMT

### Changes

- Fix UIScheduler deadlock on shutdown (vmorozov@microsoft.com)

## 0.0.0-canary.772

Thu, 15 Feb 2024 06:18:14 GMT

### Changes

- Integrate 1/9 (34109996+chiaramooney@users.noreply.github.com)
- Deprecate and remove CoreApp experiment (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.199
- Bump @react-native-windows/codegen to v0.0.0-canary.76
- Bump @rnw-scripts/just-task to v2.3.20
- Bump react-native-platform-override to v1.9.20

## 0.0.0-canary.771

Wed, 14 Feb 2024 06:16:55 GMT

### Changes

- [Fabric] LogBox crashes when running lifted composition (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Expose (un)MountChildComponentView to 3P components (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.198
- Bump @react-native-windows/codegen to v0.0.0-canary.75
- Bump @rnw-scripts/eslint-config to v1.2.5
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.8
- Bump @rnw-scripts/just-task to v2.3.19
- Bump react-native-platform-override to v1.9.19

## 0.0.0-canary.770

Tue, 13 Feb 2024 06:14:03 GMT

### Changes

- Add Playground Composition CI Builds with UseExperimentalWinUI3 enabled (jthysell@microsoft.com)
- Integrate 1/8 (34109996+chiaramooney@users.noreply.github.com)
- Deprecated Web Debugging (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.769

Sat, 10 Feb 2024 06:14:25 GMT

### Changes

- Add missing sstream includes (julio.rocha@microsoft.com)

## 0.0.0-canary.768

Fri, 09 Feb 2024 21:11:18 GMT

### Changes

- Bump @react-native-windows/cli to v0.0.0-canary.197
- Bump @react-native-windows/codegen to v0.0.0-canary.74
- Bump react-native-platform-override to v1.9.18

## 0.0.0-canary.767

Fri, 09 Feb 2024 06:14:32 GMT

### Changes

- Fix Base64 encoding padding (julio.rocha@microsoft.com)

## 0.0.0-canary.766

Thu, 08 Feb 2024 06:13:52 GMT

### Changes

- Integration 01/02 (email not defined)
- Bump @react-native-windows/cli to v0.0.0-canary.196
- Bump @react-native-windows/codegen to v0.0.0-canary.73

## 0.0.0-canary.765

Wed, 07 Feb 2024 06:13:32 GMT

### Changes

- Fixes clang warnings for non-portable folly includes (ericroz@meta.com)
- Fix clang warnings for non-portable Yoga includes (ericroz@meta.com)
- Remove some c++20 forks (email not defined)
- Cleanup const qualifier on constexpr (ericroz@meta.com)
- Return null for missing view manager constants (ericroz@meta.com)

## 0.0.0-canary.764

Tue, 06 Feb 2024 06:13:47 GMT

### Changes

- [Fabric] fix visual issue when quickly dragging scrollthumb before it finishes animating in (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Mouse wheel handling when use WM_MSG hosting uses wrong mouse position (30809111+acoates-ms@users.noreply.github.com)
- Add experimental feature flag to opt into experimental winui3 (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.763

Sat, 03 Feb 2024 06:13:43 GMT

### Changes

- [Fabric] Remove AbiCompositionViewComponent and move to inheritence overrides for custom components (30809111+acoates-ms@users.noreply.github.com)
- Ensure origin in WebSocket headers (julio.rocha@microsoft.com)

## 0.0.0-canary.762

Fri, 02 Feb 2024 06:14:27 GMT

### Changes

- Update to C++20 (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.761

Tue, 30 Jan 2024 06:14:07 GMT

### Changes

- [Fabric] Capture pointer input during scroll thumb drag (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Allow unimplemented native views to have children (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.760

Sat, 27 Jan 2024 06:13:39 GMT

### Changes

- add size to Fabric ActivityIndicator (tatianakapos@microsoft.com)
- Include line/column numbers on syntax error (4123478+tido64@users.noreply.github.com)

## 0.0.0-canary.759

Fri, 26 Jan 2024 06:13:32 GMT

### Changes

- Add ARM64 to new arch templates (jthysell@microsoft.com)
- [Fabric] Fix issue causing PointerMove events to have incorrect position when using WM_msg input (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.758

Thu, 25 Jan 2024 06:14:16 GMT

### Changes

- [Fabric] Do not run a 0,0 layout when minimizing the window (30809111+acoates-ms@users.noreply.github.com)
- reenable shadowprops and tests (tatianakapos@microsoft.com)
- Stub impl of DebuggingOverlay to remove errors when running react-devtools (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Update switch visuals to newer fluent visuals (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.757

Wed, 24 Jan 2024 06:14:14 GMT

### Changes

- Remove Playground/RNTester references in templates (jthysell@microsoft.com)
- [Fabric] Fix minor high dpi issue with scrollbar (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.756

Tue, 23 Jan 2024 06:15:25 GMT

### Changes

- Update WinUI3Version (30809111+acoates-ms@users.noreply.github.com)
- integrate 12/1 (tatianakapos@microsoft.com)
- [Fabric] Initial scrollbar implementation (30809111+acoates-ms@users.noreply.github.com)
- Update RNW Dependency Script Node.js and Windows SDK versions (jthysell@microsoft.com)

## 0.0.0-canary.755

Fri, 19 Jan 2024 06:16:14 GMT

### Changes

- Ensure ExperimentalFeatures.props is loaded in all projects (jthysell@microsoft.com)

## 0.0.0-canary.754

Thu, 18 Jan 2024 06:14:22 GMT

### Changes

- Expose public APIs to navigate native UI tree (30809111+acoates-ms@users.noreply.github.com)
- Create new arch module template: cpp-lib (jthysell@microsoft.com)

## 0.0.0-canary.753

Wed, 17 Jan 2024 06:16:31 GMT

### Changes

- Fix license header in file overrides (erozell@outlook.com)
- add inital files for Fabric's Modal (tatianakapos@microsoft.com)
- Modules in react-native use relative imports (ericroz@meta.com)

## 0.0.0-canary.752

Fri, 12 Jan 2024 06:14:41 GMT

### Changes

- [Fabric] ScrollViewComponentView should report ContentOffset to its shadownode state (30809111+acoates-ms@users.noreply.github.com)
- Unfork Yoga (email not defined)

## 0.0.0-canary.751

Thu, 11 Jan 2024 06:14:31 GMT

### Changes

- Move to using winrt objects for ComponentViews (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.750

Wed, 10 Jan 2024 06:13:20 GMT

### Changes

- Normalizes headers for clang builds (ericroz@meta.com)
- Switch ImageUtils.cpp to use co_return (ericroz@meta.com)
- Bump @react-native-windows/cli to v0.0.0-canary.195

## 0.0.0-canary.749

Thu, 04 Jan 2024 06:15:54 GMT

### Changes

- integrate 11/14 (tatianakapos@microsoft.com)

## 0.0.0-canary.748

Wed, 20 Dec 2023 06:14:13 GMT

### Changes

- integrate 10/31 (tatianakapos@microsoft.com)

## 0.0.0-canary.747

Sat, 16 Dec 2023 06:14:45 GMT

### Changes

- testing integration (yajurgrover24@gmail.com)

## 0.0.0-canary.746

Sat, 09 Dec 2023 06:15:28 GMT

### Changes

- Fix FileReader Base64 padding (julio.rocha@microsoft.com)

## 0.0.0-canary.745

Fri, 08 Dec 2023 06:14:10 GMT

### Changes

- Use form data as JSArray (julio.rocha@microsoft.com)
- [Fabric] Remove DeviceInfo stub from template and test app (email not defined)

## 0.0.0-canary.744

Thu, 07 Dec 2023 06:14:10 GMT

### Changes

- updated path to match upstream fork (yajurgrover24@gmail.com)

## 0.0.0-canary.743

Wed, 06 Dec 2023 03:54:49 GMT

### Changes

- Enable `/PROFILE` linker flag for vulcan compatibility (jthysell@microsoft.com)
- [Fabric] Add DeviceInfoModule (email not defined)
- [Fabric] Add support for custom theme's, and support runtime theme change (30809111+acoates-ms@users.noreply.github.com)
- add caretHidden to Fabric's TextInput (tatianakapos@microsoft.com)

## 0.0.0-canary.742

Wed, 29 Nov 2023 06:16:34 GMT

### Changes

- Update @react-native/react-native-picker (jthysell@microsoft.com)
- [Fabric] Add support for custom native component to have c++ state and custom measure (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.741

Wed, 22 Nov 2023 06:16:28 GMT

### Changes

- fix depcheck errors (email not defined)

## 0.0.0-canary.740

Sat, 18 Nov 2023 06:14:50 GMT

### Changes

- Fabric: Enable react-test-renderer tests in the new cpp-app template (jthysell@microsoft.com)
- Release long lived JSI objects ASAP (vmorozov@microsoft.com)
- Check HTTP handler property and value exist (julio.rocha@microsoft.com)

## 0.0.0-canary.739

Fri, 17 Nov 2023 06:15:10 GMT

### Changes

- Include RuntimeExecutor.h consistently (ericroz@meta.com)
- Change Hermes package version to 0.1.18 (vmorozov@microsoft.com)
- Minor cleanup of recent RuntimeScheduler integration (ericroz@meta.com)
- Fixes for running without lifted composition (30809111+acoates-ms@users.noreply.github.com)
- update fmt to 10.1.0 (email not defined)

## 0.0.0-canary.738

Thu, 16 Nov 2023 06:13:44 GMT

### Changes

- Temporarily silence warning 4996 to unblock CI (email not defined)

## 0.0.0-canary.737

Wed, 15 Nov 2023 06:14:14 GMT

### Changes

- Save State: Working Visual Tree Dump Tests (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.736

Tue, 14 Nov 2023 06:16:22 GMT

### Changes

- Untrack HTTP responses when processed by IResponseHandler (julio.rocha@microsoft.com)
- [Fabric] Enable concurrentRoot (erozell@outlook.com)
- Fabric: Add `windows` script to new cpp-app template (jthysell@microsoft.com)

## 0.0.0-canary.735

Sat, 11 Nov 2023 06:17:20 GMT

### Changes

- Fix native view config to include Fabric events (erozell@outlook.com)

## 0.0.0-canary.734

Fri, 10 Nov 2023 06:16:22 GMT

### Changes

- Make Hermes the default JS engine (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.194

## 0.0.0-canary.733

Thu, 09 Nov 2023 06:16:38 GMT

### Changes

- applying package updates ***NO_CI*** (erozell@outlook.com)
- Switch from using choco to winget in rnw-dep script (30809111+acoates-ms@users.noreply.github.com)
- Keep propertyBag alive for duration of InstanceDestroyed event (30809111+acoates-ms@users.noreply.github.com)
- Refactor react/renderer/graphics/Color handling (erozell@outlook.com)

## 0.0.0-canary.732

Wed, 08 Nov 2023 06:17:34 GMT

### Changes

- Cherry pick PRs #12143 #12211 (vmorozov@microsoft.com)
- C++ 20: Use UTF-16 Paths and URLs (ngerlem@fb.com)

## 0.0.0-canary.731

Thu, 02 Nov 2023 05:16:14 GMT

### Changes

- C++ 20: Treat `char8_t` as `char` for unicode literals in source (ngerlem@fb.com)
- Add RuntimeScheduler (30809111+acoates-ms@users.noreply.github.com)
- C++ 20: Fix "Explicit template specialization cannot have a storage class" (ngerlem@fb.com)
- ReactContext should have a weak ref on the PropertyBag (30809111+acoates-ms@users.noreply.github.com)
- C++ 20: Bump Folly from 2023.03.06 to 2023.10.16.00 (ngerlem@fb.com)
- C++ 20: Replace Usage of std::allocator::construct() (ngerlem@fb.com)
- C++ 20: Preprocessor definitions (ngerlem@fb.com)
- Build using C++ 20 (ngerlem@fb.com)

## 0.0.0-canary.730

Wed, 01 Nov 2023 05:15:56 GMT

### Changes

- Remove unnecessary JS overrides (erozell@outlook.com)

## 0.0.0-canary.729

Tue, 31 Oct 2023 05:16:23 GMT

### Changes

- Adds fabric switch thumb animation (tatianakapos@microsoft.com)

## 0.0.0-canary.728

Sat, 28 Oct 2023 05:18:12 GMT

### Changes

- Remove generated signature from file (ericroz@meta.com)

## 0.0.0-canary.727

Fri, 27 Oct 2023 05:18:26 GMT

### Changes

- Move CompositionRootAutomationProvider to CompositionRootView, so it can be loaded before the instance (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Fix BinSkim errors in preparation for 1ES Template migration (jthysell@microsoft.com)

## 0.0.0-canary.726

Thu, 26 Oct 2023 16:46:11 GMT

### Changes

- Simplify Flyout and Popup coordinate spaces (email not defined)
- [Fabric] Native Theming (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.725

Tue, 24 Oct 2023 18:00:31 GMT

### Changes

- Minor codereview feedback cleanup (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.724

Tue, 24 Oct 2023 05:15:58 GMT

### Changes

- Fix event dispatch names for momentum scroll (ericroz@meta.com)
- Expose DisableXamlGuard property to allow mixing of WinUI 2/3 (jthysell@microsoft.com)

## 0.0.0-canary.723

Sat, 21 Oct 2023 05:16:08 GMT

### Changes

- Remove ScrollView.windows.js override (erozell@outlook.com)
- Implement BlobCollector (julio.rocha@microsoft.com)
- Add support for loading images from local files (30809111+acoates-ms@users.noreply.github.com)
- Adds `eqeqeq` to eslint configuration and a few other lint fixes (erozell@outlook.com)
- Update app template's metro config with latest upstream changes (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.193
- Bump @react-native-windows/codegen to v0.0.0-canary.72
- Bump @rnw-scripts/eslint-config to v1.2.4
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.7
- Bump @rnw-scripts/just-task to v2.3.18
- Bump react-native-platform-override to v1.9.17

## 0.0.0-canary.722

Thu, 19 Oct 2023 05:13:42 GMT

### Changes

- Save State: UIA Dump Tests (34109996+chiaramooney@users.noreply.github.com)
- [Fabric] Add CharacterRecieved event (30809111+acoates-ms@users.noreply.github.com)
- Move winrt/Windows.Storage.h include out of USE_V8 conditional (erozell@outlook.com)

## 0.0.0-canary.721

Wed, 18 Oct 2023 05:14:55 GMT

### Changes

- add fabric switch path animation (tatianakapos@microsoft.com)

## 0.0.0-canary.720

Tue, 17 Oct 2023 05:13:04 GMT

### Changes

- Integrate 10/02 (yajurgrover24@gmail.com)

## 0.0.0-canary.719

Sat, 14 Oct 2023 05:13:11 GMT

### Changes

- [PR] Fixes issues with packaged asset resolution (#10621) (erozell@outlook.com)

## 0.0.0-canary.718

Fri, 13 Oct 2023 05:15:18 GMT

### Changes

- [Fabric] Support hosting in ContentIsland (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Fix offset for automation provider when running in islands (30809111+acoates-ms@users.noreply.github.com)
- reverted package.lock changes (yajurgrover24@gmail.com)

## 0.0.0-canary.717

Thu, 12 Oct 2023 05:15:53 GMT

### Changes

- [Fabric] Add native PointerEntered+PointerExited events (30809111+acoates-ms@users.noreply.github.com)
- Integrate 9/25 (yajurgrover24@gmail.com)
- Add `@microsoft/eslint-plugin-sdl` to `@rnw-scripts/eslint-config` (jthysell@microsoft.com)
- Implement WebSocketTurboModuleProxy (julio.rocha@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.192
- Bump @react-native-windows/codegen to v0.0.0-canary.71
- Bump @rnw-scripts/eslint-config to v1.2.3
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.6
- Bump @rnw-scripts/just-task to v2.3.17
- Bump react-native-platform-override to v1.9.16

## 0.0.0-canary.716

Wed, 11 Oct 2023 05:13:16 GMT

### Changes

- add fabric switch path animation (tatianakapos@microsoft.com)
- Conditionally register WebSocket Cxx module (julio.rocha@microsoft.com)

## 0.0.0-canary.715

Tue, 10 Oct 2023 05:13:38 GMT

### Changes

- [Fabric] Add pointer pressed, released, moved and wheelch changed events (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.714

Fri, 06 Oct 2023 05:13:51 GMT

### Changes

- Integrate 9/20 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.191

## 0.0.0-canary.713

Wed, 04 Oct 2023 05:12:45 GMT

### Changes

- Allow usage of WinAppSDK in fabric (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Add keyboard handlers to ScrollView (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.712

Tue, 03 Oct 2023 05:13:16 GMT

### Changes

- Have RCTNetworking.win32 fork RCTNetworking.ios (julio.rocha@microsoft.com)

## 0.0.0-canary.711

Thu, 28 Sep 2023 05:13:18 GMT

### Changes

- Use glob to look through folders recursively (jthysell@microsoft.com)
- Set UIA Name and HelpText properties on TextInput to match placeholder prop value (yajurgrover24@gmail.com)
- Bump @react-native-windows/cli to v0.0.0-canary.190

## 0.0.0-canary.710

Wed, 27 Sep 2023 06:10:53 GMT

### Changes

- fix fabric textinput's caret on focus lost (tatianakapos@microsoft.com)

## 0.0.0-canary.709

Tue, 26 Sep 2023 05:13:15 GMT

### Changes

- Enable fabric usage against lifted comp, or system comp (30809111+acoates-ms@users.noreply.github.com)
- Add new architecture `cpp-app` template for `init-windows` (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.189

## 0.0.0-canary.708

Fri, 22 Sep 2023 05:13:32 GMT

### Changes

- [Fabric] Add support for native key event handling (30809111+acoates-ms@users.noreply.github.com)
- add fabric textinput's cursorColor (tatianakapos@microsoft.com)
- Create new CLI init-windows command (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.188
- Bump @react-native-windows/codegen to v0.0.0-canary.70

## 0.0.0-canary.707

Thu, 21 Sep 2023 05:13:49 GMT

### Changes

- [Fabric] Replace overrides in BaseViewEventEmitter (email not defined)
- Test disabling HTTP caching (julio.rocha@microsoft.com)
- [Fabric] Eliminate forks needed for onMouseEnter/Leave (erozell@outlook.com)
- [Fabric] Cleans up overrides for HostPlatformViewProps (email not defined)

## 0.0.0-canary.706

Wed, 20 Sep 2023 05:17:49 GMT

### Changes

- Integrate 8/11 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.187
- Bump @react-native-windows/codegen to v0.0.0-canary.69
- Bump @rnw-scripts/just-task to v2.3.16
- Bump react-native-platform-override to v1.9.15

## 0.0.0-canary.705

Tue, 19 Sep 2023 05:13:03 GMT

### Changes

- [Fabric] Custom native components should have access to the ReactContext (30809111+acoates-ms@users.noreply.github.com)
- add Fabric ActivityIndicator animating property (tatianakapos@microsoft.com)

## 0.0.0-canary.704

Fri, 08 Sep 2023 05:13:10 GMT

### Changes

- extracts transform and backfaceVisibility to baseComponent (tatianakapos@microsoft.com)

## 0.0.0-canary.703

Thu, 07 Sep 2023 05:14:09 GMT

### Changes

- Be more explicit when using winrt::Windows types, to avoid conflicts with WinAppSDK (30809111+acoates-ms@users.noreply.github.com)
- extract shadow properties to baseComponentView (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.186

## 0.0.0-canary.702

Wed, 06 Sep 2023 05:14:10 GMT

### Changes

- [Fabric] Merge ISurfaceBrush and ICompositionDrawingSurface into a single object (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.701

Fri, 01 Sep 2023 05:13:31 GMT

### Changes

- Skip networking Cxx modules if UseWindowsAbi is set (julio.rocha@microsoft.com)

## 0.0.0-canary.700

Thu, 31 Aug 2023 05:13:19 GMT

### Changes

- [Fabric] Remove runtime classes in CompositionSwitcher (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.699

Wed, 30 Aug 2023 05:12:56 GMT

### Changes

- Fix bug when blur command received on node without XamlRoot (erozell@outlook.com)
- fix fabric textinput crashing on minimized (tatianakapos@microsoft.com)

## 0.0.0-canary.698

Tue, 29 Aug 2023 05:13:36 GMT

### Changes

- Render background color on Text Applies a fill rect to the composition visual Fixes #11763 (26607885+chrisglein@users.noreply.github.com)
- Integrate RN Nightly Build 7/28 (yajurgrover@microsoft.com)

## 0.0.0-canary.697

Fri, 25 Aug 2023 05:14:38 GMT

### Changes

- Prevent Desktop.IntegrationTests from hanging forever (jthysell@microsoft.com)

## 0.0.0-canary.696

Thu, 24 Aug 2023 05:14:48 GMT

### Changes

- added accessibilityHint support (email not defined)

## 0.0.0-canary.695

Wed, 23 Aug 2023 05:13:04 GMT

### Changes

- Revert "[Fabric] Add accessibilityHint support to UIA tree (#12036)" (email not defined)
- Components can provide a default accessible name Text component falls back to the content if accessibleLabel isn't set (26607885+chrisglein@users.noreply.github.com)
- Point Desktop.IntegrationTests::HttpResourceIntegrationTests to a non-rate limited API (jthysell@microsoft.com)

## 0.0.0-canary.694

Thu, 17 Aug 2023 05:15:33 GMT

### Changes

- implement placeholder text for fabric (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.185

## 0.0.0-canary.693

Tue, 15 Aug 2023 05:14:10 GMT

### Changes

- Add `separateDataFiles` to @rnw/cli and @rnw/codegen (53799235+ZihanChen-MSFT@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.184
- Bump @react-native-windows/codegen to v0.0.0-canary.68

## 0.0.0-canary.692

Sat, 12 Aug 2023 05:12:38 GMT

### Changes

- Enable NuGet restore lock files for all projects (jthysell@microsoft.com)

## 0.0.0-canary.691

Fri, 11 Aug 2023 05:13:37 GMT

### Changes

- Fix CoreApp build failure with latest VS version (acoates@microsoft.com)

## 0.0.0-canary.690

Thu, 10 Aug 2023 05:13:53 GMT

### Changes

- Implement Invoke (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.689

Tue, 08 Aug 2023 05:13:01 GMT

### Changes

- Use Bubbling TopClick (34109996+chiaramooney@users.noreply.github.com)
- Deprecate Microsoft.ReactNative.WindowsAppSDK project (jthysell@microsoft.com)
- @rnw/codegen generates GetStructInfo instead of REACT_STRUCT (53799235+ZihanChen-MSFT@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.183
- Bump @react-native-windows/codegen to v0.0.0-canary.67

## 0.0.0-canary.688

Sat, 05 Aug 2023 05:13:13 GMT

### Changes

- Allow disabling Blob Cxx module (julio.rocha@microsoft.com)

## 0.0.0-canary.687

Sat, 29 Jul 2023 05:13:14 GMT

### Changes

- Enable using newer CppWinRT versions that use WINRT_IMPL_LoadLibraryExW (jthysell@microsoft.com)
- Fix accessibilityState to support states not being set (jthysell@microsoft.com)

## 0.0.0-canary.686

Fri, 28 Jul 2023 05:14:51 GMT

### Changes

- Integrate 7/21 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.182
- Bump @react-native-windows/codegen to v0.0.0-canary.66
- Bump @rnw-scripts/just-task to v2.3.15
- Bump react-native-platform-override to v1.9.14

## 0.0.0-canary.685

Thu, 27 Jul 2023 05:14:49 GMT

### Changes

- integrate RN Nightly 7/5/23 (email not defined)
- fix AT crash on boot/load of Playground (adrum@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.181

## 0.0.0-canary.684

Wed, 26 Jul 2023 05:15:46 GMT

### Changes

- Remove upstream react-native flow typings from repo (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.180
- Bump @react-native-windows/codegen to v0.0.0-canary.65
- Bump @rnw-scripts/just-task to v2.3.14
- Bump react-native-platform-override to v1.9.13

## 0.0.0-canary.683

Tue, 25 Jul 2023 05:13:22 GMT

### Changes

- Attempt AddNetworkingHandler if HTTP module was not ready (julio.rocha@microsoft.com)

## 0.0.0-canary.682

Sat, 22 Jul 2023 05:14:01 GMT

### Changes

- add colored fonts (tatianakapos@microsoft.com)

## 0.0.0-canary.681

Thu, 20 Jul 2023 05:13:17 GMT

### Changes

- Spellcheck update 7/11/2023 (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.179

## 0.0.0-canary.680

Wed, 19 Jul 2023 05:14:28 GMT

### Changes

- Add Support for ControlType Specification (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.679

Tue, 18 Jul 2023 05:13:38 GMT

### Changes

- Use correct data types in FileReaderTurboModule::ReadAs* (julio.rocha@microsoft.com)

## 0.0.0-canary.678

Sat, 15 Jul 2023 05:15:31 GMT

### Changes

- Bump @react-native-windows/cli to v0.0.0-canary.178

## 0.0.0-canary.677

Fri, 14 Jul 2023 05:17:08 GMT

### Changes

- integration 6/28 (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.177
- Bump @react-native-windows/codegen to v0.0.0-canary.64
- Bump @rnw-scripts/eslint-config to v1.2.2
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.5
- Bump @rnw-scripts/just-task to v2.3.13
- Bump react-native-platform-override to v1.9.12

## 0.0.0-canary.676

Wed, 12 Jul 2023 05:14:36 GMT

### Changes

- Use TurboModules for networking in MSRN (julio.rocha@microsoft.com)

## 0.0.0-canary.675

Tue, 11 Jul 2023 05:14:42 GMT

### Changes

- Fix warning compiler may not enforce left-to-right evaluation order in braced initializer list (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.674

Mon, 10 Jul 2023 05:14:11 GMT

### Changes

- Add REACT_MODULE_NOREG which is REACT_MODULE but without auto registration (53799235+ZihanChen-MSFT@users.noreply.github.com)

## 0.0.0-canary.673

Sat, 08 Jul 2023 05:13:21 GMT

### Changes

- update nuget lock files (30809111+acoates-ms@users.noreply.github.com)
- Define Blob TurboModule (julio.rocha@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.176
- Bump @react-native-windows/codegen to v0.0.0-canary.63

## 0.0.0-canary.672

Tue, 04 Jul 2023 05:13:23 GMT

### Changes

- Define HTTP TurboModule (julio.rocha@microsoft.com)
- Default IncludeFabricInterface to true (julio.rocha@microsoft.com)

## 0.0.0-canary.671

Sat, 01 Jul 2023 05:14:42 GMT

### Changes

- integrate 6/16 (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.175
- Bump @react-native-windows/codegen to v0.0.0-canary.62
- Bump @rnw-scripts/eslint-config to v1.2.1
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.4
- Bump @rnw-scripts/just-task to v2.3.12
- Bump react-native-platform-override to v1.9.11

## 0.0.0-canary.670

Thu, 29 Jun 2023 05:14:05 GMT

### Changes

- Update files proeprty to ensure TS types are published (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] No need to assert when an unimplemented view has children added to it (30809111+acoates-ms@users.noreply.github.com)
- [Farbic] Fix crash in certain unmount scenarios (30809111+acoates-ms@users.noreply.github.com)
- Fabric: Scroll Scrollviews to bring focused items into view (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.669

Sat, 24 Jun 2023 05:13:09 GMT

### Changes

- Define WebSocket TurboModule (julio.rocha@microsoft.com)
- Fix fetch failing with certain custom user agents (lyahdav@users.noreply.github.com)
- Fix AV in LinkingManagerModule when resolving promise with nullptr (jthysell@microsoft.com)

## 0.0.0-canary.668

Thu, 22 Jun 2023 17:16:32 GMT

### Changes

- Delete extra copy/paste line in V8RuntimeHolder (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.667

Thu, 22 Jun 2023 05:14:30 GMT

### Changes

- Implement FileReader TurboModule (julio.rocha@microsoft.com)

## 0.0.0-canary.666

Wed, 21 Jun 2023 05:12:39 GMT

### Changes

- Use the Hasher in ScriptStore (tudor.mihai@microsoft.com)
- Implement aria-level, aria-posinset and aria-setsize (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.665

Wed, 14 Jun 2023 05:16:10 GMT

### Changes

- fix y-position of caret (tatianakapos@microsoft.com)

## 0.0.0-canary.664

Tue, 13 Jun 2023 05:15:41 GMT

### Changes

- ABI-safe Hermes API and new JSI for Node-API (vmorozov@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.174
- Bump @react-native-windows/codegen to v0.0.0-canary.61
- Bump @rnw-scripts/eslint-config to v1.2.0
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.3
- Bump react-native-platform-override to v1.9.10

## 0.0.0-canary.663

Fri, 09 Jun 2023 05:15:18 GMT

### Changes

- add border to Fabric TextInput (tatianakapos@microsoft.com)
- Support PlatformColor fallback (email not defined)
- Add accessible Functionality (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.662

Thu, 08 Jun 2023 05:15:29 GMT

### Changes

- Add UIA focus management and AdvisedEvents for prop changes (adrum@microsoft.com)
- Make ScrollView and ActivityIndicator not focusable by default (lyahdav@users.noreply.github.com)
- [Fabric] Add basic PlatformColor support (email not defined)
- Get StructInfo<T>::FieldMap lazy initialized (53799235+ZihanChen-MSFT@users.noreply.github.com)

## 0.0.0-canary.661

Wed, 07 Jun 2023 05:16:11 GMT

### Changes

- Fix reversed logic on GetMatchAndroidAndIOSStretchBehavior (30809111+acoates-ms@users.noreply.github.com)
- Make IReactNotificationSubscription template explicit (erozell@outlook.com)
- integrate RN Nightly 6/1/23 (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.173
- Bump @react-native-windows/codegen to v0.0.0-canary.60
- Bump @rnw-scripts/just-task to v2.3.11
- Bump react-native-platform-override to v1.9.9

## 0.0.0-canary.660

Tue, 06 Jun 2023 19:06:46 GMT

### Changes

- Disable RestoreUseStaticGraphEvaluation for VS >= 17.6 (jthysell@microsoft.com)
- Add fabric APIs to win32 winmd to allow easier flighting (30809111+acoates-ms@users.noreply.github.com)
- Switch ViewPanel base class to Grid (erozell@outlook.com)
- integrate RN nightly 5/19/23 (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.172
- Bump @react-native-windows/codegen to v0.0.0-canary.59
- Bump @rnw-scripts/just-task to v2.3.10
- Bump react-native-platform-override to v1.9.8

## 0.0.0-canary.659

Thu, 01 Jun 2023 05:14:54 GMT

### Changes

- Set yoga to maintain all legacy behavior unless specifically opted into (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.658

Wed, 31 May 2023 05:13:44 GMT

### Changes

- Limit Yoga layout to relevant root on resize (erozell@outlook.com)

## 0.0.0-canary.657

Sat, 27 May 2023 05:15:02 GMT

### Changes

- Fix dependency script to install missing components for VS Preview (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.171

## 0.0.0-canary.656

Fri, 26 May 2023 05:13:21 GMT

### Changes

- Change multi_threaded_map to single_threaded_map in WinRTHttpResource (lyahdav@users.noreply.github.com)
- Remove unused Beast production code (julio.rocha@microsoft.com)

## 0.0.0-canary.655

Thu, 25 May 2023 20:07:27 GMT

### Changes

- Fix a bunch of properties on Text (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.654

Thu, 25 May 2023 05:15:04 GMT

### Changes

- [Win32] Export yoga gap function (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.653

Tue, 23 May 2023 05:13:44 GMT

### Changes

- Fix Utils.cpp not compiling on Clang (lyahdav@users.noreply.github.com)
- Allow apps to provide accessiblity information on non-focusable components (30809111+acoates-ms@users.noreply.github.com)
- RN integration 5/5/23 (tatianakapos@microsoft.com)

## 0.0.0-canary.652

Tue, 16 May 2023 05:16:30 GMT

### Changes

- Update Props Function (34109996+chiaramooney@users.noreply.github.com)
- Integrate 4/28 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.170
- Bump @react-native-windows/codegen to v0.0.0-canary.58
- Bump @rnw-scripts/just-task to v2.3.9
- Bump react-native-platform-override to v1.9.7

## 0.0.0-canary.651

Fri, 12 May 2023 05:14:34 GMT

### Changes

- Remove relative path from codegen include in AppearanceModule.h (lyahdav@users.noreply.github.com)
- [Fabric] fix border for Image and Switch (email not defined)
- Add option to load ship bundles from metro (30809111+acoates-ms@users.noreply.github.com)
- Fix V8 Node API Task Runner implementation (#10966) (vmoroz@users.noreply.github.com)

## 0.0.0-canary.650

Mon, 08 May 2023 17:41:02 GMT

### Changes

- Fix Secure Supply Chain compliance issues (jthysell@microsoft.com)
- Borders should show if mixed widths but not colors They were checking if the color was variable per side but assuming width wouldn't be. Fixes #11549 (26607885+chrisglein@users.noreply.github.com)
- Fix typos and add `cspell` configuration (jthysell@microsoft.com)
- Improve Chocolatey detection in rnw-dependencies.ps1 (jthysell@microsoft.com)
- Avoid having to launch PowerShell for every react-native config query (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.169
- Bump @react-native-windows/codegen to v0.0.0-canary.57
- Bump @rnw-scripts/just-task to v2.3.8
- Bump react-native-platform-override to v1.9.6

## 0.0.0-canary.649

Wed, 03 May 2023 19:30:16 GMT

### Changes

- Bump default _WIN32_WINNT_VERSION (julio.rocha@microsoft.com)
- add default static activityIndicator (tatianakapos@microsoft.com)
- Update folly version (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.648

Thu, 27 Apr 2023 05:12:48 GMT

### Changes

- working impl of getBoundingRect and ElementProviderFromPoint (adrum@microsoft.com)

## 0.0.0-canary.647

Wed, 26 Apr 2023 05:13:36 GMT

### Changes

- Resolve some XAML style colors in Fabric (26607885+chrisglein@users.noreply.github.com)

## 0.0.0-canary.646

Tue, 25 Apr 2023 05:17:02 GMT

### Changes

- Integrate 4/13 (34109996+chiaramooney@users.noreply.github.com)
- Upgrade to WinUI 2.8 (34109996+chiaramooney@users.noreply.github.com)
- Update Node to 16 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.168
- Bump @react-native-windows/codegen to v0.0.0-canary.56
- Bump @rnw-scripts/eslint-config to v1.1.16
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.2
- Bump @rnw-scripts/just-task to v2.3.7
- Bump react-native-platform-override to v1.9.5

## 0.0.0-canary.645

Sat, 22 Apr 2023 05:13:57 GMT

### Changes

- Use case-insensitive comparer for AllowedHeaders (julio.rocha@microsoft.com)
- Add cursorColor support to TextInput (d@litsman.com)

## 0.0.0-canary.644

Wed, 19 Apr 2023 05:12:49 GMT

### Changes

- Implement Fabric TextInput editable - Uses TXTBIT_READONLY (26607885+chrisglein@users.noreply.github.com)

## 0.0.0-canary.643

Tue, 18 Apr 2023 05:12:59 GMT

### Changes

- Enable secureTextEntry for Fabric - Supply password character - Set TXTBIT_USEPASSWORD - Fix problem when backspacing on short strings (26607885+chrisglein@users.noreply.github.com)
- Add support for Fabric TextInput `multiline` - Uses TXTBIT_MULTILINE and TXTBIT_WORDWRAP (26607885+chrisglein@users.noreply.github.com)

## 0.0.0-canary.642

Thu, 13 Apr 2023 05:14:28 GMT

### Changes

- Adds QuirkSetting for non-batched create view (erozell@outlook.com)
- Bump @react-native-windows/cli to v0.0.0-canary.167
- Bump @react-native-windows/codegen to v0.0.0-canary.55

## 0.0.0-canary.641

Wed, 12 Apr 2023 05:14:59 GMT

### Changes

- Fix unintended fallthrough This was causing a WM_CHAR to fallthrough to WM_KEYDOWN and produce a duplicate `sendMessage` (26607885+chrisglein@users.noreply.github.com)

## 0.0.0-canary.640

Tue, 11 Apr 2023 05:13:26 GMT

### Changes

- Use Boost GUID generator (julio.rocha@microsoft.com)

## 0.0.0-canary.639

Sat, 08 Apr 2023 05:13:12 GMT

### Changes

- Ensure ReactNativeWindowsDir is set in Directory.Build.props (jthysell@microsoft.com)
- integrate rn 0.0.0-20230404-2109-62c4da142 (tatianakapos@microsoft.com)

## 0.0.0-canary.638

Fri, 07 Apr 2023 05:13:15 GMT

### Changes

- Initialize layout values to zero (erozell@outlook.com)

## 0.0.0-canary.637

Tue, 04 Apr 2023 05:14:38 GMT

### Changes

- Allow ABIViewManagers to use `overflow: hidden` (erozell@outlook.com)

## 0.0.0-canary.636

Sat, 01 Apr 2023 05:15:15 GMT

### Changes

- Integrate 3/22/23 (tatianakapos@microsoft.com)

## 0.0.0-canary.635

Fri, 31 Mar 2023 05:13:52 GMT

### Changes

- Suppresses auto-focus under certain conditions (erozell@outlook.com)
- Fixes issue where Alert crashes (erozell@outlook.com)
- Add UIA Navigate to Fabric Providers (adrum@microsoft.com)
- Workaround fix for "missing-asset-registry-path" error to unblock PRs (jthysell@microsoft.com)

## 0.0.0-canary.634

Wed, 29 Mar 2023 05:13:53 GMT

### Changes

- add switch 'trackColor' for Fabric (tatianakapos@microsoft.com)

## 0.0.0-canary.633

Tue, 28 Mar 2023 05:13:53 GMT

### Changes

- Fix typo in rnw-dependencies.ps1 (alicemagicassociation@gmail.com)

## 0.0.0-canary.632

Fri, 24 Mar 2023 05:13:44 GMT

### Changes

- Fixes occasional crash in hit testing (ericroz@meta.com)

## 0.0.0-canary.631

Thu, 23 Mar 2023 05:13:37 GMT

### Changes

- integrate RN 3/8/23 (tatianakapos@microsoft.com)
- [Fabric] Beginning of custom component interfaces (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.630

Tue, 21 Mar 2023 21:21:54 GMT

### Changes

- CrashManager should also handle SIGABRT (tudor.mihai@microsoft.com)
- Fix RedBox Dismiss (30809111+acoates-ms@users.noreply.github.com)
- Verify JS ViewConfig and ViewManager ViewConfigs align (30809111+acoates-ms@users.noreply.github.com)
- Adds BundleAppId to ReactInstanceSettings (erozell@outlook.com)
- Bump @react-native-windows/cli to v0.0.0-canary.166
- Bump @react-native-windows/codegen to v0.0.0-canary.54
- Bump @rnw-scripts/just-task to v2.3.6
- Bump react-native-platform-override to v1.9.4

## 0.0.0-canary.629

Tue, 14 Mar 2023 05:13:40 GMT

### Changes

- [Fabric] Add visuals for fallback when a native component isn't registered (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.628

Sat, 11 Mar 2023 06:14:57 GMT

### Changes

- Fix build from merge conflict (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.627

Fri, 10 Mar 2023 06:14:16 GMT

### Changes

- [Fabric] Clean up a bunch of include redirect files (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] TextInput shouldn't block the tab loop (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Add implementation of ScrollView.scrollto (30809111+acoates-ms@users.noreply.github.com)
- Add submitBehavior prop to Paper VM for TextInput (helenistic@meta.com)
- [Fabric] Move Windows specific properties out of ViewProps into HostPlatformViewProps (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.626

Wed, 08 Mar 2023 06:14:10 GMT

### Changes

- Fix API Gaps (34109996+chiaramooney@users.noreply.github.com)
- [Fabric] Add support for backgroundColor on text and text fragments (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Add support for backface visibility (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Fix minor border issue (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] add support for enableFocusRing (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.625

Tue, 07 Mar 2023 06:13:31 GMT

### Changes

- [Fabric] Adds text measure caching. Add support for lineHeight, letterSpacing, maximumNumberOfLines and textTransform (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.624

Sat, 04 Mar 2023 06:13:14 GMT

### Changes

- [Fabric] Conditionally exclude fabric files from Shared.vcxitems (email not defined)

## 0.0.0-canary.623

Thu, 02 Mar 2023 06:14:24 GMT

### Changes

- Resolved nits (email not defined)
- Integrate 2/13 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.165
- Bump @react-native-windows/codegen to v0.0.0-canary.53
- Bump react-native-platform-override to v1.9.3

## 0.0.0-canary.622

Wed, 01 Mar 2023 06:13:04 GMT

### Changes

- Add commitid to product version of binaries (dannyvv@microsoft.com)

## 0.0.0-canary.621

Tue, 28 Feb 2023 06:14:14 GMT

### Changes

- Remove an unneeded force include from yoga/utils.cpp (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Implement onKeyUp and onKeyDown (30809111+acoates-ms@users.noreply.github.com)
- Keyboard event's key property will now correctly switch between lower and upper case based on Shift/CapsLock state (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.620

Sat, 25 Feb 2023 06:13:36 GMT

### Changes

- Bump @react-native-windows/cli to v0.0.0-canary.164
- Bump @react-native-windows/codegen to v0.0.0-canary.52
- Bump react-native-platform-override to v1.9.2

## 0.0.0-canary.619

Fri, 24 Feb 2023 06:14:52 GMT

### Changes

- Adds collapsable prop to Paper VM for View (erozell@outlook.com)
- [Fabric] Implement onFocus and onBlur (30809111+acoates-ms@users.noreply.github.com)
- Reduce some exceptions being thrown in some normal use cases (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.618

Thu, 23 Feb 2023 06:13:41 GMT

### Changes

- [Fabric] Keyboard focus loop (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.617

Wed, 22 Feb 2023 06:14:08 GMT

### Changes

- Fix code to handle newer version of @react-native/codegen (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] Fix debug menu crash when not using Xaml (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.163
- Bump @react-native-windows/codegen to v0.0.0-canary.51

## 0.0.0-canary.616

Thu, 16 Feb 2023 06:15:04 GMT

### Changes

- [Fabric] Fix Alert crash when not using XAML (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.615

Wed, 15 Feb 2023 06:22:15 GMT

### Changes

- LogBox should be using a monospace font (30809111+acoates-ms@users.noreply.github.com)
- Allow some usage of wstring when using spec files (30809111+acoates-ms@users.noreply.github.com)
- [Fabric] MouseEnter/Leave events to align with paper (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.614

Sat, 11 Feb 2023 06:14:16 GMT

### Changes

- [Fabric] Add initial Switch implementation (email not defined)

## 0.0.0-canary.613

Fri, 10 Feb 2023 06:15:30 GMT

### Changes

- Drop RestoreUseStaticGraphEvaluation (julio.rocha@microsoft.com)
- Convert flyout and popup to flow (30809111+acoates-ms@users.noreply.github.com)
- Fix Hermes sampling profiler (vmoroz@users.noreply.github.com)
- Update generated code (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.162
- Bump @react-native-windows/codegen to v0.0.0-canary.50

## 0.0.0-canary.612

Thu, 09 Feb 2023 06:16:44 GMT

### Changes

- Ensure NativeAnimatedNodeManager is destroyed on UI thread (erozell@outlook.com)
- integrate 2/1/23 (tatianakapos@microsoft.com)
- Bump typescript version (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.161
- Bump @react-native-windows/codegen to v0.0.0-canary.49
- Bump react-native-platform-override to v1.9.1

## 0.0.0-canary.611

Thu, 02 Feb 2023 06:13:29 GMT

### Changes

- integrate 1/25/23 (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.160

## 0.0.0-canary.610

Tue, 31 Jan 2023 06:12:59 GMT

### Changes

- Refactor Code (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.609

Sat, 28 Jan 2023 06:12:49 GMT

### Changes

- integrate 01/11/23 (tatianakapos@microsoft.com)
- Add root UIA provider (adrum@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.159

## 0.0.0-canary.608

Thu, 26 Jan 2023 06:12:17 GMT

### Changes

- Fix desktop dll build when fabric is enabled (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.607

Wed, 25 Jan 2023 06:12:28 GMT

### Changes

- Integrate 12/28 (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.606

Tue, 24 Jan 2023 06:12:44 GMT

### Changes

- [Fabric][Image] Add tintColor, blurRadius, and resizeMode = repeat (email not defined)

## 0.0.0-canary.605

Fri, 20 Jan 2023 06:17:55 GMT

### Changes

- Integrate 12/14 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.158

## 0.0.0-canary.604

Thu, 19 Jan 2023 06:12:55 GMT

### Changes

- Revert 10863 (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.603

Fri, 13 Jan 2023 06:12:43 GMT

### Changes

- [Image] Fix rendering statically sized svgs (email not defined)

## 0.0.0-canary.602

Thu, 12 Jan 2023 06:14:52 GMT

### Changes

- Enable enablePropIteratorSetter for better perf (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.601

Wed, 11 Jan 2023 06:15:31 GMT

### Changes

- Convert Glyph to flow, and provide ComponentSpec for it (30809111+acoates-ms@users.noreply.github.com)
- Force border with default brush for borderWidth (erozell@outlook.com)
- Do not conditionally ignore event props (erozell@outlook.com)
- integrate 12/2/22 (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.157
- Bump @react-native-windows/codegen to v0.0.0-canary.48
- Bump @rnw-scripts/just-task to v2.3.5
- Bump react-native-platform-override to v1.9.0

## 0.0.0-canary.600

Tue, 10 Jan 2023 06:15:45 GMT

### Changes

- Fix keyboard event unsubscribe (erozell@outlook.com)
- Remove AsyncStorage (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.599

Thu, 05 Jan 2023 06:18:16 GMT

### Changes

- ReactImage: propagate error messages to JS (ilit@fb.com)

## 0.0.0-canary.598

Thu, 22 Dec 2022 06:14:38 GMT

### Changes

- Test Access-Control-Request-Headers (julio.rocha@microsoft.com)
- Working implementation of rootTag (helewxdong@gmail.com)
- V8 package update (48035227+tudorms@users.noreply.github.com)

## 0.0.0-canary.597

Wed, 21 Dec 2022 06:15:26 GMT

### Changes

- Cleanup unnecessary include in TouchEventHandler (erozell@outlook.com)
- Bump @react-native-windows/cli to v0.0.0-canary.156
- Bump @react-native-windows/codegen to v0.0.0-canary.47

## 0.0.0-canary.596

Fri, 16 Dec 2022 06:14:59 GMT

### Changes

- Remove unnecessary overrides to onFocus and onBlur in Pressable (sanajmi@microsoft.com)
- Fix raw text update clearing Text (erozell@outlook.com)

## 0.0.0-canary.595

Thu, 15 Dec 2022 06:14:42 GMT

### Changes

- Mark Text dirty when descendant Text updates occur (erozell@outlook.com)

## 0.0.0-canary.594

Tue, 13 Dec 2022 06:15:26 GMT

### Changes

- Bump @react-native-windows/cli to v0.0.0-canary.155
- Bump @react-native-windows/codegen to v0.0.0-canary.46
- Bump @rnw-scripts/eslint-config to v1.1.15
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.1
- Bump @rnw-scripts/just-task to v2.3.4
- Bump react-native-platform-override to v1.8.5

## 0.0.0-canary.593

Sat, 10 Dec 2022 06:15:31 GMT

### Changes

- Remove work around for broken Utilities import in core (30809111+acoates-ms@users.noreply.github.com)
- Bump react-native-platform-override to v1.8.4

## 0.0.0-canary.592

Fri, 09 Dec 2022 06:14:58 GMT

### Changes

- Implement rowGap, columnGap and gap flex properties (30809111+acoates-ms@users.noreply.github.com)
- More support for running fabric in desktop dll (30809111+acoates-ms@users.noreply.github.com)
- Adds logic to retain undo/redo history for TextInput (erozell@outlook.com)

## 0.0.0-canary.591

Wed, 07 Dec 2022 06:14:42 GMT

### Changes

- Implement HTTP incremental updates (julio.rocha@microsoft.com)
- integration 11/18/22 (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.154

## 0.0.0-canary.590

Fri, 02 Dec 2022 06:19:04 GMT

### Changes

- Integrate 10/10 (34109996+chiaramooney@users.noreply.github.com)
- Bump codegen version (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.153
- Bump @react-native-windows/codegen to v0.0.0-canary.45
- Bump @rnw-scripts/just-task to v2.3.3
- Bump react-native-platform-override to v1.8.3

## 0.0.0-canary.589

Thu, 01 Dec 2022 06:15:01 GMT

### Changes

- Minor build fixes to enable fabric in desktop dll (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.588

Wed, 30 Nov 2022 06:15:20 GMT

### Changes

- Use a ReactViewHost to specify view options on CompositionRootView (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.587

Thu, 24 Nov 2022 06:15:42 GMT

### Changes

- Avoid shadowing template types in CntPtr (vmoroz@users.noreply.github.com)

## 0.0.0-canary.586

Wed, 23 Nov 2022 06:16:32 GMT

### Changes

- Bump @react-native-windows/cli to v0.0.0-canary.152

## 0.0.0-canary.585

Tue, 22 Nov 2022 06:15:32 GMT

### Changes

- Fix copying substitution files (vmoroz@users.noreply.github.com)

## 0.0.0-canary.584

Mon, 21 Nov 2022 06:15:36 GMT

### Changes

- Update codegen version (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.151
- Bump @react-native-windows/codegen to v0.0.0-canary.44

## 0.0.0-canary.583

Wed, 16 Nov 2022 06:16:00 GMT

### Changes

- Fix WinUI 3 crash when using keyboard due to KeyboardEventHandler using unsupported class (lyahdav@users.noreply.github.com)
- Update to folly 2022.11.07 (30809111+acoates-ms@users.noreply.github.com)
- Allow >10MB content for blob responses (julio.rocha@microsoft.com)
- Update folly hash for current version (30809111+acoates-ms@users.noreply.github.com)
- Update how types are exported to align with core (30809111+acoates-ms@users.noreply.github.com)
- Use standard Panel APIs for children in ViewViewManager (erozell@outlook.com)
- Bump @react-native-windows/cli to v0.0.0-canary.150
- Bump @react-native-windows/codegen to v0.0.0-canary.43
- Bump @rnw-scripts/just-task to v2.3.2
- Bump react-native-platform-override to v1.8.2

## 0.0.0-canary.582

Tue, 15 Nov 2022 06:16:37 GMT

### Changes

- Always instantiate Blob module inUWP (julio.rocha@microsoft.com)
- Move remaining PackageReferences out of new project templates (jthysell@microsoft.com)
- Fabric: Initial NativeAnimated support (30809111+acoates-ms@users.noreply.github.com)
- Update `rnw-dependencies.ps1` to improve messaging (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.149

## 0.0.0-canary.581

Sat, 12 Nov 2022 06:17:23 GMT

### Changes

- Integrate 10/10 (34109996+chiaramooney@users.noreply.github.com)
- Suppress Flyout if XamlRoot does not have focus (erozell@outlook.com)
- Bump @react-native-windows/cli to v0.0.0-canary.148
- Bump @react-native-windows/codegen to v0.0.0-canary.42
- Bump @rnw-scripts/just-task to v2.3.1
- Bump react-native-platform-override to v1.8.1

## 0.0.0-canary.580

Fri, 11 Nov 2022 06:15:10 GMT

### Changes

- Adds Rendering driver option to NativeAnimated (erozell@outlook.com)

## 0.0.0-canary.579

Thu, 10 Nov 2022 06:17:11 GMT

### Changes

- integration 9/26/22 (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.147
- Bump @react-native-windows/codegen to v0.0.0-canary.41
- Bump @rnw-scripts/just-task to v2.3.0
- Bump react-native-platform-override to v1.8.0

## 0.0.0-canary.578

Tue, 08 Nov 2022 06:12:54 GMT

### Changes

- Simplify root node lookups (erozell@outlook.com)
- Bump @react-native-windows/cli to v0.0.0-canary.146

## 0.0.0-canary.577

Mon, 07 Nov 2022 06:12:29 GMT

### Changes

- Implement Form Data requests (julio.rocha@microsoft.com)

## 0.0.0-canary.576

Fri, 04 Nov 2022 05:12:36 GMT

### Changes

- Simplify root node lookups (erozell@outlook.com)
- Workaround for blur on XAML Islands (erozell@outlook.com)
- Adds LayoutService interface to allow native layout updates (erozell@outlook.com)
- Apply fast text optimization to multiple runs (erozell@outlook.com)
- Fixes issue with zoom and horizontal scrolling (erozell@outlook.com)

## 0.0.0-canary.575

Thu, 03 Nov 2022 05:12:36 GMT

### Changes

- Align templates to not hardcode package versions (jthysell@microsoft.com)
- renamed isPressed to isKeyDown (helewxdong@gmail.com)
- Bump @react-native-windows/cli to v0.0.0-canary.145

## 0.0.0-canary.574

Wed, 02 Nov 2022 05:12:37 GMT

### Changes

- Remove Microsoft.ReactNative.Managed.IntegrationTests from ARM64 build (jthysell@microsoft.com)

## 0.0.0-canary.573

Tue, 01 Nov 2022 05:13:34 GMT

### Changes

- Upgrade to VS 2022 (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.144

## 0.0.0-canary.572

Fri, 28 Oct 2022 05:11:29 GMT

### Changes

- Adds GetReactRootView method to XamlUIService (erozell@outlook.com)
- Fix typo in TouchHandler.cpp which broke hardware back button events (jahiggin@microsoft.com)
- Adding support for ImageSource on windows (helewxdong@gmail.com)
- Do not use xaml rendering callback in non-xaml apps (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.571

Thu, 27 Oct 2022 05:11:37 GMT

### Changes

- Allow customers to specify $(CppWinRTVersion) (jthysell@microsoft.com)
- Update WindowsAppSDK versions to latest (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.143

## 0.0.0-canary.570

Wed, 26 Oct 2022 05:11:35 GMT

### Changes

- intergration 9/12/22 (tatianakapos@microsoft.com)
- Fix C# modules with multi-parameter callback methods (vmoroz@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.142
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.54

## 0.0.0-canary.569

Tue, 25 Oct 2022 05:11:24 GMT

### Changes

- Run yarn install --frozen-lockfile (vmoroz@users.noreply.github.com)

## 0.0.0-canary.568

Fri, 21 Oct 2022 05:12:38 GMT

### Changes

- Fix missing headers for MSVC 14.34 (julio.rocha@microsoft.com)
- Fixes issue for loading images in Clang builds (erozell@outlook.com)
- Simplifies and fixes various View prop handlers (erozell@outlook.com)
- Save State (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.567

Thu, 20 Oct 2022 05:17:11 GMT

### Changes

- Fabric: Stop using timers to run eventbeat (30809111+acoates-ms@users.noreply.github.com)
- Mitigate MSB4011 warning for importing ExperimentalFeatures.props (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.141

## 0.0.0-canary.566

Wed, 19 Oct 2022 05:12:35 GMT

### Changes

- integration 8/26/22 (tatianakapos@microsoft.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.53

## 0.0.0-canary.565

Tue, 18 Oct 2022 05:12:09 GMT

### Changes

- Use newer react-native-codegen generators (30809111+acoates-ms@users.noreply.github.com)
- Convert NativeAnimatedModule to TurboModule (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.140
- Bump @react-native-windows/codegen to v0.0.0-canary.40

## 0.0.0-canary.564

Sat, 15 Oct 2022 05:12:00 GMT

### Changes

- Integrate 8/12 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.139
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.52
- Bump @react-native-windows/codegen to v0.0.0-canary.39
- Bump react-native-platform-override to v1.7.1

## 0.0.0-canary.563

Fri, 14 Oct 2022 05:14:55 GMT

### Changes

- Conditionally include HBC version header (erozell@outlook.com)

## 0.0.0-canary.562

Tue, 11 Oct 2022 05:11:41 GMT

### Changes

- Always synchronize focusable and accessible props (erozell@outlook.com)

## 0.0.0-canary.561

Sat, 08 Oct 2022 05:11:18 GMT

### Changes

- Set Origin HTTP header during CORS (julio.rocha@microsoft.com)
- Add Snapshots (34109996+chiaramooney@users.noreply.github.com)
- Set User-Agent header in Origin Policy filter (julio.rocha@microsoft.com)

## 0.0.0-canary.560

Fri, 07 Oct 2022 05:11:46 GMT

### Changes

- Explicitly measure relative to the root XAML element (erozell@outlook.com)
- Refactor the onLayout event for view flattening (erozell@outlook.com)
- Prevent crash in XAML Islands Flyout (erozell@outlook.com)
- Make appearance module use codegen spec file and be a turbomodule (30809111+acoates-ms@users.noreply.github.com)
- Fabric: TextInput caret is incorrect size (30809111+acoates-ms@users.noreply.github.com)
- Fix bad fix for size_t -> int truncation from RN merge (30809111+acoates-ms@users.noreply.github.com)
- Move timing native module to TurboModule (30809111+acoates-ms@users.noreply.github.com)
- Adds QuirkSetting to use YGExperimentalFeatureWebFlexBasis (erozell@outlook.com)
- Remove extra paren in codegen output (30809111+acoates-ms@users.noreply.github.com)
- Fabric: ImageRequest should kick off from ImageShadowNode instead of ImageComponentView (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.138
- Bump @react-native-windows/codegen to v0.0.0-canary.38

## 0.0.0-canary.559

Wed, 05 Oct 2022 05:13:45 GMT

### Changes

- integrate 7/29/22 (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.137
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.51
- Bump @react-native-windows/codegen to v0.0.0-canary.37
- Bump @rnw-scripts/eslint-config to v1.1.14
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.1.0
- Bump @rnw-scripts/just-task to v2.2.6
- Bump react-native-platform-override to v1.7.0

## 0.0.0-canary.558

Sat, 01 Oct 2022 05:11:34 GMT

### Changes

- Fabric: simplify border code, and fix some border issues (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.557

Fri, 30 Sep 2022 05:11:35 GMT

### Changes

- Fabric: Stop ScrollView from scrolling past content (30809111+acoates-ms@users.noreply.github.com)
- Fabric: fix zorder issues (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.556

Thu, 29 Sep 2022 05:11:44 GMT

### Changes

- Changes to support logbox/redbox in fabric (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.555

Wed, 28 Sep 2022 05:11:57 GMT

### Changes

- Deletes irrelevant TODO from NativeUIManager (erozell@outlook.com)

## 0.0.0-canary.554

Tue, 27 Sep 2022 05:11:30 GMT

### Changes

- Initial rnwincomp files (30809111+acoates-ms@users.noreply.github.com)
- Align codegen filter with core (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.136
- Bump @react-native-windows/codegen to v0.0.0-canary.36

## 0.0.0-canary.553

Sat, 24 Sep 2022 05:11:52 GMT

### Changes

- Consolidate JavaScript HTTP module specifications (julio.rocha@microsoft.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.50
- Bump react-native-platform-override to v1.6.14

## 0.0.0-canary.552

Fri, 23 Sep 2022 05:11:38 GMT

### Changes

- Remove comment (julio.rocha@microsoft.com)

## 0.0.0-canary.551

Wed, 21 Sep 2022 05:11:34 GMT

### Changes

- Fix formatting in App.xaml.cs in C# WinAppSDK project template (lyahdav@users.noreply.github.com)

## 0.0.0-canary.550

Tue, 20 Sep 2022 05:13:21 GMT

### Changes

- Switch to std::unordered_map for shadow and Yoga nodes (erozell@outlook.com)

## 0.0.0-canary.549

Sat, 17 Sep 2022 05:11:03 GMT

### Changes

- Alter Accessibility Protocol (34109996+chiaramooney@users.noreply.github.com)
- Implement HTTP redirection (julio.rocha@microsoft.com)

## 0.0.0-canary.548

Thu, 15 Sep 2022 05:11:52 GMT

### Changes

- Move required PackageRestore properties into shared property sheets (jthysell@microsoft.com)
- Move some image functions into separate file (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.547

Wed, 14 Sep 2022 05:12:18 GMT

### Changes

- Update references to Facebook to Meta, and fix typo causing the LICENSE file to not be present in the npm package (asklar@microsoft.com)
- Remove ExperimentalUseFabric from ReactRootView (30809111+acoates-ms@users.noreply.github.com)
- Use `IsNativeControlWithSelfLayout` in ReplaceView (erozell@outlook.com)

## 0.0.0-canary.546

Mon, 12 Sep 2022 20:01:46 GMT

### Changes

- "Add `$schema` to `cgmanifest.json` codegen" (jthysell@microsoft.com)
- Adds IViewManagerWithOnLayout interface for ABI VMs (erozell@outlook.com)
- Move ReactTag ABI to XamlHelper (jthysell@microsoft.com)
- Address PoliCheck issues (jthysell@microsoft.com)
- Fixes bug introduced by pointerEvents change (ericroz@fb.com)
- Remove unnecessary tree walk in Yoga layout (ericroz@fb.com)
- Use LongLivedObjects for TurboModule callbacks (vmorozov@microsoft.com)
- Ensures pointer event is updated when leaving bounds of React root (erozell@outlook.com)
- Fixes event ordering for `onLayout` (erozell@outlook.com)
- Avoid ReplaceView in TextInputViewManager (erozell@outlook.com)
- Fix crash creating InstanceSettings on Windows 8.1 (30809111+acoates-ms@users.noreply.github.com)
- Add additional possible SDK versions to build logic (30809111+acoates-ms@users.noreply.github.com)
- Make AddTurboModule a non-experimental API (30809111+acoates-ms@users.noreply.github.com)
- Move react tag to an attached property (jthysell@microsoft.com)
- DRAFT: Make borderRadius consistent with other RN platforms (erozell@outlook.com)

## 0.0.0-canary.545

Sat, 20 Aug 2022 05:08:54 GMT

### Changes

- fix accessibilityValue not working, ensure narrator announces changes (agnel@microsoft.com)
- Integrate 7/14 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.49

## 0.0.0-canary.544

Fri, 19 Aug 2022 05:09:34 GMT

### Changes

- Bump @react-native-windows/cli to v0.0.0-canary.135

## 0.0.0-canary.543

Thu, 18 Aug 2022 05:09:36 GMT

### Changes

- Fix ReactNotificationService memory leak (vmorozov@microsoft.com)

## 0.0.0-canary.542

Tue, 16 Aug 2022 05:09:21 GMT

### Changes

- Fix relative include path for Views/Image (erozell@outlook.com)
- Fix XamlRoot crashes in FlyoutViewManager (erozell@outlook.com)
- Fixes clang compile issues for IReactDispatcher.h (erozell@outlook.com)
- Replace all codegen includes without relative path (erozell@outlook.com)
- Fixes various issues with fast text optimization (erozell@outlook.com)
- Use programmatic focus for UIManager.focus (erozell@outlook.com)
- Skip user agent HTTP header validation (erozell@outlook.com)
- Adds missing headers for HttpRequestHeaderCollection (erozell@outlook.com)
- Adds gesture cancellation to pointer event handling (erozell@outlook.com)

## 0.0.0-canary.541

Sat, 13 Aug 2022 05:09:03 GMT

### Changes

- Adds Systrace to view management APIs for UIManager (erozell@outlook.com)

## 0.0.0-canary.540

Wed, 10 Aug 2022 05:16:49 GMT

### Changes

- Bump @react-native-windows/cli to v0.0.0-canary.134

## 0.0.0-canary.539

Fri, 05 Aug 2022 05:09:19 GMT

### Changes

- Remove incorrect typename keyword in helpers.h function template (45952631+JonCavesMSFT@users.noreply.github.com)

## 0.0.0-canary.538

Thu, 04 Aug 2022 05:09:38 GMT

### Changes

- Update nuget feed declarations (jthysell@microsoft.com)
- Update Folly to v2021.07.22.0 (jthysell@microsoft.com)
- Fix skew transforms for string values (erozell@outlook.com)

## 0.0.0-canary.537

Wed, 03 Aug 2022 05:09:41 GMT

### Changes

- Remove call to nyi() in TransformableText (erozell@outlook.com)
- Add import lib if the app sets the UseRNCoreApp property (asklar@microsoft.com)
- Integrate 7/4 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.48

## 0.0.0-canary.536

Tue, 02 Aug 2022 05:08:55 GMT

### Changes

- Update custom targets in Folly.vcxproj and fmt.vcxproj (jthysell@microsoft.com)

## 0.0.0-canary.535

Fri, 29 Jul 2022 05:09:46 GMT

### Changes

- Adds header to fix clang build in FileReaderModule (erozell@outlook.com)
- Initialize TextTransformParentVisitor state (erozell@outlook.com)
- Restore Some Git Tags (ngerlem@microsoft.com)
- Allow batches to complete during load (30809111+acoates-ms@users.noreply.github.com)
- Only fire `onLongPress` for left clicks (erozell@outlook.com)
- Include import lib in the M.RN nuget package to export CoreApp APIs (asklar@microsoft.com)
- Adds windows.h include to memoryApi.cpp (erozell@outlook.com)

## 0.0.0-canary.534

Thu, 28 Jul 2022 05:09:10 GMT

### Changes

- Fix crash in DynamicAutomationPeer::GetContentName (erozell@outlook.com)
- CompactValue.h override fixes (hpratt@microsoft.com)

## 0.0.0-canary.533

Wed, 27 Jul 2022 05:09:29 GMT

### Changes

- Additional fix required for UTF-8 characters in bundle path (erozell@outlook.com)

## 0.0.0-canary.532

Sat, 23 Jul 2022 05:09:29 GMT

### Changes

- Use uint8_t const in IBlobPersistor.h (erozell@outlook.com)
- Fix compiler issue for older versions of C++/WinRT (erozell@outlook.com)
- Use u8path for bundle loading (ericroz@fb.com)

## 0.0.0-canary.531

Fri, 22 Jul 2022 05:09:58 GMT

### Changes

- Check for DP::UnsetValue() rather than nullptr (erozell@outlook.com)

## 0.0.0-canary.530

Wed, 20 Jul 2022 05:09:08 GMT

### Changes

- CoreApp API (asklar@microsoft.com)

## 0.0.0-canary.529

Tue, 19 Jul 2022 05:09:31 GMT

### Changes

- Import WinUI package only if OverrideWinUIPackage is not true (julio.rocha@microsoft.com)
- Implement HTTP client timeout (julio.rocha@microsoft.com)

## 0.0.0-canary.528

Tue, 12 Jul 2022 05:10:12 GMT

### Changes

- Explicitly add headers for clang build (erozell@outlook.com)
- CG: Remove dependency on deprecated `hermes-engine` package (jthysell@microsoft.com)

## 0.0.0-canary.527

Sat, 09 Jul 2022 05:09:51 GMT

### Changes

- Fix Text Color in High Contrast (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.526

Fri, 08 Jul 2022 05:11:11 GMT

### Changes

- adding missing flags, recommended for reducing binary size (agnel@microsoft.com)

## 0.0.0-canary.525

Fri, 01 Jul 2022 05:08:41 GMT

### Changes

- Use interface for ReactImage memory streams (erozell@outlook.com)

## 0.0.0-canary.524

Wed, 29 Jun 2022 05:09:22 GMT

### Changes

- CG: Update Newtonsoft.Json to 13.0.1 (jthysell@microsoft.com)
- Fixes issue when alert is not only descendant of PopupRoot (erozell@outlook.com)

## 0.0.0-canary.523

Tue, 28 Jun 2022 05:08:25 GMT

### Changes

- Centralize getting package identity (asklar@microsoft.com)

## 0.0.0-canary.522

Mon, 27 Jun 2022 05:09:12 GMT

### Changes

- Enable Blob module in UWP (julio.rocha@microsoft.com)

## 0.0.0-canary.521

Sat, 25 Jun 2022 05:09:00 GMT

### Changes

- Add PlatformColor support for Image's tintColor (email not defined)
- Bump @react-native-windows/cli to v0.0.0-canary.133

## 0.0.0-canary.520

Fri, 24 Jun 2022 05:09:34 GMT

### Changes

- Update API Docs (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.519

Thu, 23 Jun 2022 05:09:18 GMT

### Changes

- Disambiguate ReactContext in ReactInstanceWin (erozell@outlook.com)

## 0.0.0-canary.518

Wed, 22 Jun 2022 05:09:33 GMT

### Changes

- Minor fix for clang compile (erozell@outlook.com)

## 0.0.0-canary.517

Tue, 21 Jun 2022 05:09:36 GMT

### Changes

- Stop compiling yoga.cpp with /fp:strict. Doing so caused layout issues if Yoga code ran with the processor's rounding mode set to round down, due to NAN being defined in math.h as: ``` (float)(INFINITY * 0.0f) ``` Which macro-expands to: ``` (float)(((float)(1e+300 * 1e+300)) * 0.0f) ``` Which evaluates as follows: ``` (float)(((float)(inf.double)) * 0.0f) (float)(FLT_MAX * 0.0f) // Casting an infinite double to a float yields                         // FLT_MAX! (float)0.0f ``` (hpratt@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.132

## 0.0.0-canary.516

Sun, 19 Jun 2022 05:09:01 GMT

### Changes

- Fix ExecuteJsi on instance shutdown (vmorozov@microsoft.com)

## 0.0.0-canary.515

Fri, 17 Jun 2022 05:10:04 GMT

### Changes

- Integrate 6/14 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.47

## 0.0.0-canary.514

Wed, 15 Jun 2022 05:09:02 GMT

### Changes

- Fix use of [[maybe_unused]] attribute (vmorozov@microsoft.com)
- yarn format (erozell@outlook.com)

## 0.0.0-canary.513

Tue, 14 Jun 2022 05:09:02 GMT

### Changes

- binskim/compliance fixes to win32 dll (agnel@microsoft.com)

## 0.0.0-canary.512

Fri, 10 Jun 2022 05:09:59 GMT

### Changes

- Use logical OR to assert HTTP responseType (julio.rocha@microsoft.com)
- Fixed metro config when using `--useDevMode` (jthysell@microsoft.com)
- Integrate 6/8 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.46

## 0.0.0-canary.511

Thu, 09 Jun 2022 05:09:48 GMT

### Changes

- integrate-6-3-22 (tatianakapos@microsoft.com)
- Change the definition of YGUndefined from NAN to __builtin_nanf("0") (30809111+acoates-ms@users.noreply.github.com)
- Do not use Blob/FileReader modules on UWP (julio.rocha@microsoft.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.45

## 0.0.0-canary.510

Wed, 08 Jun 2022 05:09:16 GMT

### Changes

- Bump Hermes package version (tudor.mihai@microsoft.com)

## 0.0.0-canary.509

Sun, 05 Jun 2022 05:09:00 GMT

### Changes

- Make double-conversion FP conversions be locale-invariant (asklar@microsoft.com)

## 0.0.0-canary.508

Sat, 04 Jun 2022 05:10:04 GMT

### Changes

- integrate 5-16-22 (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.131
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.44
- Bump @react-native-windows/codegen to v0.0.0-canary.35
- Bump @rnw-scripts/just-task to v2.2.5
- Bump react-native-platform-override to v1.6.13

## 0.0.0-canary.507

Thu, 02 Jun 2022 05:08:55 GMT

### Changes

- Update NuGet config files to reduce Secure Supply Chain Analysis warnings (jthysell@microsoft.com)

## 0.0.0-canary.506

Sat, 28 May 2022 05:08:33 GMT

### Changes

- Support PreparedScriptStore for V8 Node-API. (vmorozov@microsoft.com)
- Fix RuntimeOptions for RNW Desktop (vmorozov@microsoft.com)

## 0.0.0-canary.505

Fri, 27 May 2022 05:08:38 GMT

### Changes

- Change CG registration for folly and fmt from `other` to `git` (jthysell@microsoft.com)
- fixes focusable visual (email not defined)

## 0.0.0-canary.504

Thu, 26 May 2022 05:08:36 GMT

### Changes

- Expose LoadingState on ReactContext (acoates@microsoft.com)
- Resolving CodeQL warnings 5/25/22 (jthysell@microsoft.com)
- fix run loop in loopScheduler.cpp (email not defined)

## 0.0.0-canary.503

Wed, 25 May 2022 05:08:41 GMT

### Changes

- Compliance: Rename template Nuget.config files to stop triggering multi-feed warnings (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.130

## 0.0.0-canary.502

Sat, 21 May 2022 05:08:46 GMT

### Changes

- Implement Blob module (julio.rocha@microsoft.com)
- Allow fetching HTTP content by segments (julio.rocha@microsoft.com)

## 0.0.0-canary.501

Wed, 18 May 2022 05:09:23 GMT

### Changes

- Fix crash when enabling Yoga logging (asklar@microsoft.com)

## 0.0.0-canary.500

Tue, 17 May 2022 05:08:53 GMT

### Changes

- update comments in IReactDispatcher.idl (email not defined)
- Fix Microsoft.ReactNative.Cxx nuget package missing files (jthysell@microsoft.com)

## 0.0.0-canary.499

Fri, 13 May 2022 05:09:02 GMT

### Changes

- throw an error if a Chakra JS object cannot be created (asklar@microsoft.com)
- Remove JsiEngineOverride::ChakraCore (julio.rocha@microsoft.com)
- Adding notifications for JS dispatcher (email not defined)

## 0.0.0-canary.498

Thu, 12 May 2022 05:09:46 GMT

### Changes

- Use midgard-yarn-strict (ngerlem@microsoft.com)
- removes JSI overrides in ReactCommon (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.129
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.43
- Bump @react-native-windows/codegen to v0.0.0-canary.34
- Bump @rnw-scripts/eslint-config to v1.1.13
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.0.7
- Bump @rnw-scripts/just-task to v2.2.4
- Bump react-native-platform-override to v1.6.12

## 0.0.0-canary.497

Wed, 11 May 2022 05:08:52 GMT

### Changes

- Upgrade to @react-native-community/cli@8.0.0-alpha.6 (jthysell@microsoft.com)
- Bump @react-native-windows/codegen to v0.0.0-canary.33

## 0.0.0-canary.496

Tue, 10 May 2022 05:08:46 GMT

### Changes

- integrate 5-1-22 (tatianakapos@microsoft.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.42

## 0.0.0-canary.495

Mon, 02 May 2022 21:26:43 GMT

### Changes

- Implement no-hide-accessibility (34109996+chiaramooney@users.noreply.github.com)
- Stop exporting data blocks from react-native-win32.dll (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.494

Fri, 29 Apr 2022 05:09:50 GMT

### Changes

- Move fabric code to shared project (30809111+acoates-ms@users.noreply.github.com)
- Fix clang-check errors in NativeModules.h (53799235+ZihanChen-MSFT@users.noreply.github.com)

## 0.0.0-canary.493

Wed, 27 Apr 2022 05:10:23 GMT

### Changes

- Integrate 4/15 Test (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.128
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.41
- Bump @react-native-windows/codegen to v0.0.0-canary.32
- Bump @rnw-scripts/eslint-config to v1.1.12
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.0.6
- Bump react-native-platform-override to v1.6.11

## 0.0.0-canary.492

Tue, 26 Apr 2022 05:09:08 GMT

### Changes

- Fix TextInput Props (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.491

Mon, 25 Apr 2022 22:50:29 GMT

### Changes

- Fix JSI for Node-API and update V8 to 0.65.11 (vmorozov@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.127
- Bump @react-native-windows/codegen to v0.0.0-canary.31

## 0.0.0-canary.490

Fri, 22 Apr 2022 05:09:17 GMT

### Changes

- Implement Focus Fix (34109996+chiaramooney@users.noreply.github.com)
- Added support for Narrator announcing accessibilityState changes (agnel@microsoft.com)
- [Fabric] Add support for text fragments (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.489

Thu, 21 Apr 2022 05:09:32 GMT

### Changes

- Handle abrupt WebSocket connection interruption (julio.rocha@microsoft.com)
- CG: Update async to resolve CVE-2021-43138 (jthysell@microsoft.com)
- Implement Origin Policy Filter (julio.rocha@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.126
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.40
- Bump react-native-platform-override to v1.6.10

## 0.0.0-canary.488

Tue, 19 Apr 2022 05:08:59 GMT

### Changes

- simplify cdebug, removes an unnecessary dynamic initializer (asklar@microsoft.com)
- Modify transform code to allow fabric usage of transform (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.487

Fri, 15 Apr 2022 05:09:04 GMT

### Changes

- Avoid loading XAML just to create a Color struct (asklar@microsoft.com)

## 0.0.0-canary.486

Thu, 14 Apr 2022 05:09:19 GMT

### Changes

- Fix Sequential DispatchQueue deadlock on shutdown (vmorozov@microsoft.com)
- Integrate RN Nightly Build 4/11 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.39

## 0.0.0-canary.485

Wed, 13 Apr 2022 05:09:34 GMT

### Changes

- Bump @react-native-windows/cli to v0.0.0-canary.125

## 0.0.0-canary.484

Tue, 12 Apr 2022 05:10:39 GMT

### Changes

- Fix Overrides (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.124
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.38
- Bump @react-native-windows/codegen to v0.0.0-canary.30
- Bump react-native-platform-override to v1.6.9

## 0.0.0-canary.483

Sat, 09 Apr 2022 05:10:10 GMT

### Changes

- integrate 4/4 (email not defined)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.37

## 0.0.0-canary.482

Fri, 08 Apr 2022 05:09:52 GMT

### Changes

- Don't load XAML just to check if we are a XAML app (asklar@microsoft.com)
- Fix deps script (asklar@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.123

## 0.0.0-canary.481

Thu, 07 Apr 2022 05:09:50 GMT

### Changes

- Fix Glog (34109996+chiaramooney@users.noreply.github.com)
- Enable loading the bundle from an embedded resource via resource://moduleName/resourceId (asklar@microsoft.com)

## 0.0.0-canary.480

Wed, 06 Apr 2022 05:09:24 GMT

### Changes

- [Perf] avoid copying the JS bundle string (asklar@microsoft.com)

## 0.0.0-canary.479

Tue, 05 Apr 2022 05:10:13 GMT

### Changes

- Bump @react-native-windows/virtualized-list to v0.0.0-canary.36
- Bump react-native-platform-override to v1.6.8

## 0.0.0-canary.478

Fri, 01 Apr 2022 05:09:58 GMT

### Changes

- Bump @react-native-windows/cli to v0.0.0-canary.122
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.35
- Bump @react-native-windows/codegen to v0.0.0-canary.29
- Bump react-native-platform-override to v1.6.7

## 0.0.0-canary.477

Thu, 31 Mar 2022 05:10:18 GMT

### Changes

- TextInput for Fabric (acoates@microsoft.com)
- Remove deskop base ShadowNode and ViewManager classes (30809111+acoates-ms@users.noreply.github.com)
- Integrate 3/11 (34109996+chiaramooney@users.noreply.github.com)
- Avoid crash in DevSupportManager when running in unpackaged apps with Hermes (asklar@microsoft.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.34

## 0.0.0-canary.476

Tue, 29 Mar 2022 05:09:50 GMT

### Changes

- Integrate 3/11 (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.33

## 0.0.0-canary.475

Sat, 26 Mar 2022 05:09:10 GMT

### Changes

- Guard against crashes due to cancelations and other errors from BitmapSource/SvgImageSource SetSourceAsync (asklar@microsoft.com)

## 0.0.0-canary.474

Wed, 23 Mar 2022 05:09:18 GMT

### Changes

- Enable version checks in IDL files (asklar@microsoft.com)

## 0.0.0-canary.473

Tue, 22 Mar 2022 05:09:20 GMT

### Changes

- Update to Windows App SDK 1.0.0 (agnel@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.121

## 0.0.0-canary.472

Fri, 18 Mar 2022 05:08:51 GMT

### Changes

- move some DLLs to delayload (asklar@microsoft.com)

## 0.0.0-canary.471

Thu, 17 Mar 2022 05:09:18 GMT

### Changes

- Update WebView Pkg Dep Following Pkg Ref (34109996+chiaramooney@users.noreply.github.com)
- integrates 2/27/22 (email not defined)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.32

## 0.0.0-canary.470

Sat, 12 Mar 2022 06:09:07 GMT

### Changes

- Safe re-entrancy for EnsureHermesLoaded (tudor.mihai@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.120

## 0.0.0-canary.469

Fri, 11 Mar 2022 06:09:19 GMT

### Changes

- Use Canvas dependency properties for Top/Left instead of custom DPs (asklar@microsoft.com)

## 0.0.0-canary.468

Thu, 10 Mar 2022 06:09:24 GMT

### Changes

- Adjust PackageReferences ProjectCapability evaluation (julio.rocha@microsoft.com)
- Update CppAppConsumeCSharpModules.props for VS2022 (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.119

## 0.0.0-canary.467

Wed, 09 Mar 2022 06:09:08 GMT

### Changes

- Adjust PackageReferences ProjectCapability evaluation (julio.rocha@microsoft.com)
- Upgrade @types/react-native (53799235+ZihanChen-MSFT@users.noreply.github.com)
- Use inherited OutputPath for C# projects (julio.rocha@microsoft.com)
- Bump @react-native-windows/codegen to v0.0.0-canary.28

## 0.0.0-canary.466

Sun, 06 Mar 2022 06:08:52 GMT

### Changes

- Scope down usage of PackageReferences (julio.rocha@microsoft.com)

## 0.0.0-canary.465

Sat, 05 Mar 2022 06:08:58 GMT

### Changes

- Implement crash management for optional collection of Hermes JS callstack and heap addresses with Windows Error Reporting (tudor.mihai@microsoft.com)
- integrate 2/13/2022 Nightly RN Build (email not defined)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.31

## 0.0.0-canary.464

Fri, 04 Mar 2022 06:09:13 GMT

### Changes

- enable right-click exluding some components (email not defined)
- Fabric: Use XAML for layout (acoates@microsoft.com)
- Capture MSBuild properties in telemetry (jthysell@microsoft.com)
- Update OnDropViewInstance API Doc (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.118
- Bump @react-native-windows/codegen to v0.0.0-canary.27

## 0.0.0-canary.463

Thu, 03 Mar 2022 06:09:12 GMT

### Changes

- rnw-deps - try prerelease, guard against multiple VS installs (asklar@microsoft.com)
- Set ResolveNuGetPackages in external props (julio.rocha@microsoft.com)

## 0.0.0-canary.462

Fri, 25 Feb 2022 23:53:36 GMT

### Changes

- Move hardcoded PackageReferences from templates into targets (jthysell@microsoft.com)
- Update packages.lock.json (julio.rocha@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.117

## 0.0.0-canary.461

Fri, 25 Feb 2022 06:07:52 GMT

### Changes

- Fix tag handling to allow non-RNW elements in the scene (e.g. AdaptiveCards) (asklar@microsoft.com)
- Enable TurboModule Promise completion in any thread (vmorozov@microsoft.com)

## 0.0.0-canary.460

Thu, 24 Feb 2022 06:07:47 GMT

### Changes

- Bump @react-native-windows/codegen to v0.0.0-canary.26

## 0.0.0-canary.459

Wed, 23 Feb 2022 06:07:37 GMT

### Changes

- Add wrap-reverse to flex wrap options (axelfratoni@microsoft.com)
- Expose InlineSourceMap property (tudor.mihai@microsoft.com)

## 0.0.0-canary.458

Sat, 19 Feb 2022 06:07:07 GMT

### Changes

- Update packages.lock.json (julio.rocha@microsoft.com)

## 0.0.0-canary.457

Fri, 18 Feb 2022 06:07:44 GMT

### Changes

- Crash when getting osVersion on win 8.1 (30809111+acoates-ms@users.noreply.github.com)
- Use temporary folder to store JS bytecode (30809111+acoates-ms@users.noreply.github.com)
- MustBeNoExceptVoidFunctor should depend on the template type parameter to avoid being evaluated too early (asklar@microsoft.com)

## 0.0.0-canary.456

Wed, 16 Feb 2022 19:51:00 GMT

### Changes

- Lazy Install `sourcemap-support` when `react-native-windows` config is hooked (ngerlem@microsoft.com)

## 0.0.0-canary.455

Sun, 13 Feb 2022 06:08:34 GMT

### Changes

- Implement IHttpResource (julio.rocha@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.116
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.30
- Bump react-native-platform-override to v1.6.6

## 0.0.0-canary.454

Sat, 12 Feb 2022 06:08:36 GMT

### Changes

- Share monorepo-friendly metro config between dev packages (ngerlem@microsoft.com)
- Bump Hermes version to 0.11 (tudor.mihai@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.115

## 0.0.0-canary.453

Fri, 11 Feb 2022 06:08:20 GMT

### Changes

- Built in turbomodules should not override app provided versions (30809111+acoates-ms@users.noreply.github.com)
- Integrate Feb 6 Nightly RN Build (ngerlem@microsoft.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.29
- Bump react-native-platform-override to v1.6.5

## 0.0.0-canary.452

Thu, 10 Feb 2022 06:07:57 GMT

### Changes

- Normalize package reference for WinUI between C# and C++ templates (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.114

## 0.0.0-canary.451

Wed, 09 Feb 2022 06:09:38 GMT

### Changes

- Bump minimum Node version to 14 (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.113
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.28
- Bump @react-native-windows/codegen to v0.0.0-canary.25
- Bump @rnw-scripts/eslint-config to v1.1.11
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.0.5
- Bump react-native-platform-override to v1.6.5

## 0.0.0-canary.450

Tue, 08 Feb 2022 18:21:23 GMT

### Changes

- Bump @react-native-windows/codegen to v0.0.0-canary.24

## 0.0.0-canary.449

Tue, 08 Feb 2022 06:08:05 GMT

### Changes

- Fixes onMouseEnter/Leave to fire when pointer down (erozell@outlook.com)
- Bump @react-native-windows/cli to v0.0.0-canary.112

## 0.0.0-canary.448

Sat, 05 Feb 2022 06:07:42 GMT

### Changes

- Add onUnload to RNW View Manager (34109996+chiaramooney@users.noreply.github.com)
- Replace __APPLE__ with __clang__ where applicable (julio.rocha@microsoft.com)

## 0.0.0-canary.447

Thu, 03 Feb 2022 06:08:22 GMT

### Changes

- Stop both raw value and offset animation (erozell@outlook.com)
- Intg 1/27 (34109996+chiaramooney@users.noreply.github.com)
- Use raw value for CalculatedAnimationDriver (erozell@outlook.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.27

## 0.0.0-canary.446

Wed, 02 Feb 2022 06:08:39 GMT

### Changes

- Fix VS hang when switching Platform within IDE (julio.rocha@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.111

## 0.0.0-canary.445

Tue, 01 Feb 2022 06:07:59 GMT

### Changes

- UI Manager module is not being destroyed on the UI thread (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.444

Sat, 29 Jan 2022 06:08:59 GMT

### Changes

- Fixing hermes inspector [#9407](https://github.com/microsoft/react-native-windows/issues/) (anandrag@microsoft.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.26
- Bump @react-native-windows/codegen to v0.0.0-canary.23
- Bump react-native-platform-override to v1.6.4

## 0.0.0-canary.443

Thu, 27 Jan 2022 06:11:44 GMT

### Changes

- adds editable to textinput with securetextentry (tatianakapos@microsoft.com)
- addsCLIversion to project file (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.110

## 0.0.0-canary.442

Wed, 26 Jan 2022 06:08:34 GMT

### Changes

- Bump @react-native-windows/virtualized-list to v0.0.0-canary.25
- Bump react-native-platform-override to v1.6.3

## 0.0.0-canary.441

Sat, 22 Jan 2022 06:10:17 GMT

### Changes

- Install NuGet as needed (julio.rocha@microsoft.com)
- Move AppTheme module to use codegen (30809111+acoates-ms@users.noreply.github.com)
- Removes unnecessary conditional from NativeAnimatedNodeManager (erozell@outlook.com)
- Terminate decay animation when value change is less than 0.1 (erozell@outlook.com)

## 0.0.0-canary.440

Wed, 19 Jan 2022 06:10:35 GMT

### Changes

- Remove ADO NuGet feed from config for new projects (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.109

## 0.0.0-canary.439

Fri, 14 Jan 2022 06:09:51 GMT

### Changes

- Move LinkingModule to use TurboModule (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.438

Tue, 11 Jan 2022 06:09:11 GMT

### Changes

- Fixes issue with restarting animations (erozell@outlook.com)
- Integrate 12/31 Nightly RN Build (ngerlem@microsoft.com)
- Integrate 1/7 Nightly Build (34109996+chiaramooney@users.noreply.github.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.24

## 0.0.0-canary.437

Sun, 09 Jan 2022 06:07:57 GMT

### Changes

- Publish codegen spec files into win32 nuget (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.436

Sat, 08 Jan 2022 06:09:24 GMT

### Changes

- Fork HoverState.js to allow hover events on Pressable (saadnajmi2@gmail.com)
- Fixes crash when creating DiffClampAnimatedNode (erozell@outlook.com)
- Integrate 12/7 Nightly Build (ngerlem@microsoft.com)
- Remove unused iuimanager.h (30809111+acoates-ms@users.noreply.github.com)
- Reduce scope of marking YogaNode dirty (erozell@outlook.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.23

## 0.0.0-canary.435

Fri, 07 Jan 2022 22:21:25 GMT

### Changes

- Use Window::Current compositor on XAML Islands (erozell@outlook.com)
- Fixes crash when using `Animated.divide` (erozell@outlook.com)
- Animate value property rather than offset (erozell@outlook.com)

## 0.0.0-canary.434

Thu, 06 Jan 2022 04:18:33 GMT

### Changes

- Bump @react-native-windows/cli to v0.0.0-canary.108

## 0.0.0-canary.433

Tue, 28 Dec 2021 06:09:21 GMT

### Changes

- Implicitly restore C++/PackageReference in Visual Studio (julio.rocha@microsoft.com)

## 0.0.0-canary.432

Sat, 18 Dec 2021 06:08:07 GMT

### Changes

- Use shared pointer in MessageReceived (julio.rocha@microsoft.com)

## 0.0.0-canary.431

Thu, 16 Dec 2021 06:11:19 GMT

### Changes

- Integrate 12/2 Nightly RN Build (ngerlem@microsoft.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.22

## 0.0.0-canary.430

Tue, 14 Dec 2021 06:12:27 GMT

### Changes

- Enable HermesNoLink (ngerlem@microsoft.com)

## 0.0.0-canary.429

Fri, 10 Dec 2021 06:11:42 GMT

### Changes

- Cleans up unused code from DecayAnimationDriver (erozell@outlook.com)
- Integrate 11/25 (34109996+chiaramooney@users.noreply.github.com)
- Avoid capturing raw `this` pointer in WS and AsyncStorage' (julio.rocha@microsoft.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.21

## 0.0.0-canary.428

Tue, 07 Dec 2021 06:10:13 GMT

### Changes

- Centralize CppWinRT version setting (julio.rocha@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.107

## 0.0.0-canary.427

Sun, 05 Dec 2021 06:09:35 GMT

### Changes

- Use PackageReference for NuGet Dependencies (julio.rocha@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.106

## 0.0.0-canary.426

Sat, 04 Dec 2021 06:09:39 GMT

### Changes

- Add WebView2Version to Experimental Props (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.425

Fri, 03 Dec 2021 06:12:08 GMT

### Changes

- Remove legacy logic to find win32 bundle (30809111+acoates-ms@users.noreply.github.com)
- Removes unused calls from NativeAnimated (erozell@outlook.com)
- InstanceCreated should fire before any JS code is run (30809111+acoates-ms@users.noreply.github.com)
- ReloadInstance async task and InstanceLoaded event were not correctly reporting failures (30809111+acoates-ms@users.noreply.github.com)
- Integrate 11/11 (34109996+chiaramooney@users.noreply.github.com)
- Bumping Hermes to v0.10 (anandrag@microsoft.com)
- Hook up DetachViewInstance method for custom UI implementations (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.105
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.20
- Bump @react-native-windows/codegen to v0.0.0-canary.22
- Bump @rnw-scripts/eslint-config to v1.1.10
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.0.4
- Bump react-native-platform-override to v1.6.2

## 0.0.0-canary.424

Thu, 02 Dec 2021 06:09:50 GMT

### Changes

- Websocket is hitting the UI queue unnecessarily (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.423

Fri, 26 Nov 2021 06:09:54 GMT

### Changes

- Bump @react-native-windows/cli to v0.0.0-canary.104

## 0.0.0-canary.422

Thu, 25 Nov 2021 06:09:24 GMT

### Changes

- Remove unused bot work (ngerlem@microsoft.com)
- Allow arbitrary views to register onMouseEnter/Leave (erozell@outlook.com)
- Bump @react-native-windows/cli to v0.0.0-canary.103

## 0.0.0-canary.421

Wed, 24 Nov 2021 06:08:49 GMT

### Changes

- Bump @react-native-windows/cli to v0.0.0-canary.102

## 0.0.0-canary.420

Tue, 23 Nov 2021 06:09:26 GMT

### Changes

- lets ToggleSwitch color change at runtime (tatianakapos@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.101

## 0.0.0-canary.419

Thu, 18 Nov 2021 06:11:19 GMT

### Changes

- Ensure native animations fire completion callbacks (erozell@outlook.com)
- Fix C# Module Event invocation (vmorozov@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.100
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.19
- Bump @react-native-windows/codegen to v0.0.0-canary.21
- Bump @rnw-scripts/eslint-config to v1.1.9
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.0.3
- Bump react-native-platform-override to v1.6.1

## 0.0.0-canary.418

Tue, 16 Nov 2021 06:09:18 GMT

### Changes

- Remove redundant WindowsTargetPlatformVersion declarations (julio.rocha@microsoft.com)

## 0.0.0-canary.417

Sat, 13 Nov 2021 06:08:58 GMT

### Changes

- Removes unnecessary prop settings on VM base class (erozell@outlook.com)
- Fix Restore Determinism of Microsoft.ReactNative.Managed (ngerlem@microsoft.com)
- Fix crash loading bundle in win32 (julio.rocha@microsoft.com)

## 0.0.0-canary.416

Wed, 10 Nov 2021 23:57:30 GMT

### Changes

- Add MSRN Debug NuGet Packages (ngerlem@microsoft.com)
- Integrate OCt 28 RN nightly build. (igklemen@microsoft.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.18

## 0.0.0-canary.415

Tue, 09 Nov 2021 06:11:23 GMT

### Changes

- Add PackageReference Locks (ngerlem@microsoft.com)
- Remove extra definition of ReactNativeWindowsDir (ngerlem@microsoft.com)
- Short-circuit ChakraCore to Chakra (julio.rocha@microsoft.com)

## 0.0.0-canary.414

Sat, 06 Nov 2021 05:08:39 GMT

### Changes

- Remove ChakraCore dependency (julio.rocha@microsoft.com)
- FIx Warnings from RoslynCodeTaskFactory in C++ Projects Building ARM64 (ngerlem@microsoft.com)
- Fixes default background for mouse events with border (erozell@outlook.com)

## 0.0.0-canary.413

Fri, 05 Nov 2021 05:08:51 GMT

### Changes

- Force version bump (ngerlem@microsoft.com)

## 0.0.0-canary.412

Thu, 04 Nov 2021 05:07:29 GMT

### Changes

- MakeTurboModuleProvider<TModule> uses TModule::ModuleSpec as the spec (53799235+ZihanChen-MSFT@users.noreply.github.com)
- Automatically Use Large PCH on Machines With >7GB per Thread (ngerlem@microsoft.com)
- Bump @react-native-windows/codegen to v0.0.0-canary.20

## 0.0.0-canary.412

Thu, 04 Nov 2021 05:07:08 GMT

### Changes

- MakeTurboModuleProvider<TModule> uses TModule::ModuleSpec as the spec (53799235+ZihanChen-MSFT@users.noreply.github.com)
- Automatically Use Large PCH on Machines With >7GB per Thread (ngerlem@microsoft.com)
- Bump @react-native-windows/codegen to v0.0.0-canary.20

## 0.0.0-canary.411

Tue, 02 Nov 2021 20:20:41 GMT

### Changes

- Split LayoutHeaders (ngerlem@microsoft.com)
- Use NPM 8 (ngerlem@microsoft.com)
- Delete Install-VsFeatures.ps1 (ngerlem@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.99

## 0.0.0-canary.411

Tue, 02 Nov 2021 20:20:13 GMT

### Changes

- Split LayoutHeaders (ngerlem@microsoft.com)
- Use NPM 8 (ngerlem@microsoft.com)
- Delete Install-VsFeatures.ps1 (ngerlem@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.99

## 0.0.0-canary.410

Mon, 01 Nov 2021 18:33:36 GMT

### Changes

- Fixes issue with Proofing menu override on XAML Islands (erozell@outlook.com)
- Make all msbuild in PR and CI multicore builds (dannyvv@microsoft.com)
- Integrate 10/21 Nightly RN Build (ngerlem@microsoft.com)
- doc: Fix REACT_INIT doc to require ReactContext #9010 (dannyvv@microsoft.com)
- Set default AppxBundlePlatforms (ngerlem@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.98
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.17

## 0.0.0-canary.410

Mon, 01 Nov 2021 18:33:05 GMT

### Changes

- Fixes issue with Proofing menu override on XAML Islands (erozell@outlook.com)
- Make all msbuild in PR and CI multicore builds (dannyvv@microsoft.com)
- Integrate 10/21 Nightly RN Build (ngerlem@microsoft.com)
- doc: Fix REACT_INIT doc to require ReactContext #9010 (dannyvv@microsoft.com)
- Set default AppxBundlePlatforms (ngerlem@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.98
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.17

## 0.0.0-canary.409

Thu, 28 Oct 2021 05:06:02 GMT

### Changes

- FastDebug hermes binaries and symbols (anandrag@microsoft.com)
- applying package updates ***NO_CI*** (erozell@outlook.com)
- Remove additional #pragma once from FlyoutViewManager  (erozell@outlook.com)
- Bump ReactNative.Hermes.Windows nuget package (dannyvv@microsoft.com)
- Changes needed to compile with clang  (erozell@outlook.com)
- Conditionally fires `onDismiss` when receiving `ContentDialogResult::None` (erozell@outlook.com)
- Do not remove LoadingUI and FocusSafeHarbor from UI when reloading an instance (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.409

Thu, 28 Oct 2021 05:05:43 GMT

### Changes

- FastDebug hermes binaries and symbols (anandrag@microsoft.com)
- applying package updates ***NO_CI*** (erozell@outlook.com)
- Remove additional #pragma once from FlyoutViewManager  (erozell@outlook.com)
- Bump ReactNative.Hermes.Windows nuget package (dannyvv@microsoft.com)
- Changes needed to compile with clang  (erozell@outlook.com)
- Conditionally fires `onDismiss` when receiving `ContentDialogResult::None` (erozell@outlook.com)
- Do not remove LoadingUI and FocusSafeHarbor from UI when reloading an instance (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.408

Wed, 27 Oct 2021 05:07:23 GMT

### Changes

- applying package updates ***NO_CI*** (agnel@microsoft.com)
- Switch to MUX:CommandBarFlyout in XAML Islands proofing menu (jthysell@microsoft.com)
- Upgrade WinUI/MUX to 2.7 (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.96

## 0.0.0-canary.408

Wed, 27 Oct 2021 05:06:59 GMT

### Changes

- applying package updates ***NO_CI*** (agnel@microsoft.com)
- Switch to MUX:CommandBarFlyout in XAML Islands proofing menu (jthysell@microsoft.com)
- Upgrade WinUI/MUX to 2.7 (jthysell@microsoft.com)
- Bump @react-native-windows/cli to v0.0.0-canary.96

## 0.0.0-canary.407

Tue, 26 Oct 2021 05:06:56 GMT

### Changes

- Integrate 10/16 Nightly Build (Base of 0.67) (ngerlem@microsoft.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.15
- Bump react-native-platform-override to v1.6.0

## 0.0.0-canary.407

Tue, 26 Oct 2021 05:06:25 GMT

### Changes

- Integrate 10/16 Nightly Build (Base of 0.67) (ngerlem@microsoft.com)
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.15
- Bump react-native-platform-override to v1.6.0

## 0.0.0-canary.406

Mon, 25 Oct 2021 05:06:59 GMT

### Changes

- Add Analyze-Crash.ps1 script to aid in reporting crashes (asklar@microsoft.com)

## 0.0.0-canary.406

Mon, 25 Oct 2021 05:06:41 GMT

### Changes

- Add Analyze-Crash.ps1 script to aid in reporting crashes (asklar@microsoft.com)

## 0.0.0-canary.405

Sun, 24 Oct 2021 14:04:42 GMT

### Changes

- Stamp version into Props + Definitions (ngerlem@microsoft.com)
- Add more symbols to Hermes DLL Loader Shim (ngerlem@microsoft.com)
- This PR has the following changes, 1. Hermes sampling profiler integration PR regressed RNW builds with INCLUDE_HERMES turned off. This change fixes it. 2. Don't try to start Hermes inspector when hermes is not being used in the current instance. (anandrag@microsoft.com)
- Fix AppTheme Regressions (ngerlem@microsoft.com)

## 0.0.0-canary.405

Sun, 24 Oct 2021 14:04:21 GMT

### Changes

- Stamp version into Props + Definitions (ngerlem@microsoft.com)
- Add more symbols to Hermes DLL Loader Shim (ngerlem@microsoft.com)
- This PR has the following changes, 1. Hermes sampling profiler integration PR regressed RNW builds with INCLUDE_HERMES turned off. This change fixes it. 2. Don't try to start Hermes inspector when hermes is not being used in the current instance. (anandrag@microsoft.com)
- Fix AppTheme Regressions (ngerlem@microsoft.com)

## 0.0.0-canary.404

Sun, 24 Oct 2021 05:06:50 GMT

### Changes

- Fix win32 apps referencing the M.RN nuget package so they can use RNW (asklar@microsoft.com)

## 0.0.0-canary.403

Sat, 23 Oct 2021 05:06:49 GMT

### Changes

- fix codegen task (30809111+acoates-ms@users.noreply.github.com)
- Bump @react-native-windows/codegen to v0.0.0-canary.19

## 0.0.0-canary.402

Fri, 22 Oct 2021 05:06:46 GMT

### Changes

- Fixes resizeMode for data URI images (erozell@outlook.com)
- Allow text selection on Alert content (erozell@outlook.com)
- Bump @react-native-windows/codegen to v0.0.0-canary.18

## 0.0.0-canary.401

Thu, 21 Oct 2021 05:08:01 GMT

### Changes

- Update to typescript 4 (30809111+acoates-ms@users.noreply.github.com)
- Fixes issue with lambda capture of structured bindings (erozell@outlook.com)
- Bump @react-native-windows/cli to v0.0.0-canary.95
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.14
- Bump @react-native-windows/codegen to v0.0.0-canary.17
- Bump react-native-platform-override to v1.5.1

## 0.0.0-canary.400

Sun, 17 Oct 2021 05:06:34 GMT

### Changes

- Catch and report errors in linking module (asklar@microsoft.com)

## 0.0.0-canary.399

Sat, 16 Oct 2021 05:08:25 GMT

### Changes

- Fix WACK for apps not packaging hermes.dll (ngerlem@microsoft.com)

## 0.0.0-canary.398

Fri, 15 Oct 2021 05:06:52 GMT

### Changes

- Remove rtti even when fabric enabled (in release) (30809111+acoates-ms@users.noreply.github.com)
- Remove Proofing menu item when spellCheck disabled (erozell@outlook.com)

## 0.0.0-canary.397

Thu, 14 Oct 2021 05:06:00 GMT

### Changes

- Fixes text child removal for fast text path (erozell@outlook.com)

## 0.0.0-canary.396

Wed, 13 Oct 2021 05:07:05 GMT

### Changes

- Update Alert.windows.js to catch up facebook's latest Alert.js (53799235+ZihanChen-MSFT@users.noreply.github.com)
- Set Automation Peer for ReactImage (ngerlem@microsoft.com)
- Guard against nodes going away (i.e. in react-navigation) (asklar@microsoft.com)
- Fixes bug introduced by e7735a8 (erozell@outlook.com)

## 0.0.0-canary.395

Tue, 12 Oct 2021 05:07:11 GMT

### Changes

- Improve autolinking check performance by delaying checking whether dependencies are met until it is needed. (asklar@microsoft.com)

## 0.0.0-canary.394

Sat, 09 Oct 2021 05:06:48 GMT

### Changes

- Refines algorithm for hit testing Text (erozell@outlook.com)
- Fixes crash when animating Opacity on custom view with TranslateTransform (erozell@outlook.com)
- Export complete type information (30809111+acoates-ms@users.noreply.github.com)
- Allow pointer events on selectable Text (erozell@outlook.com)
- Fix XAML bug with alerts inside a dark themed parent (lyahdav@users.noreply.github.com)
- Integrate 10-8-21 Nightly Build (ngerlem@microsoft.com)
- Fix crash in Islands when opening Flyout without a target #6714 (lyahdav@users.noreply.github.com)
- Bump @react-native-windows/cli to v0.0.0-canary.94
- Bump @react-native-windows/virtualized-list to v0.0.0-canary.13

## 0.0.0-canary.393

Fri, 08 Oct 2021 05:05:52 GMT

### Changes

- Update Button Coloring (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.392

Wed, 06 Oct 2021 05:07:05 GMT

### Patches

- Bump react-native-platform-override to v1.5.0 (ngerlem@microsoft.com)

### Changes

- Bump @react-native-windows/cli to v0.0.0-canary.93 (asklar@microsoft.com)

## 0.0.0-canary.391

Tue, 05 Oct 2021 05:07:00 GMT

### Changes

- Logs exception from IReactDispatcher callback (erozell@outlook.com)
- Add ARM64 support to React.Windows.Desktop.Test.DLL (julio.rocha@microsoft.com)

## 0.0.0-canary.390

Mon, 04 Oct 2021 05:06:55 GMT

### Changes

- Adds functionality for box-only and box-none via OnPointerEvent callback (erozell@outlook.com)

## 0.0.0-canary.389

Sat, 02 Oct 2021 05:05:38 GMT

### Changes

- Switch ImageLoader to be a codegen'd turbomodule (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.388

Fri, 01 Oct 2021 05:05:54 GMT

### Changes

- Upgrade ReactNative.V8Jsi.Windows to 0.65.5 (julio.rocha@microsoft.com)

## 0.0.0-canary.387

Thu, 30 Sep 2021 05:06:48 GMT

### Changes

- Adds hook for view managers to capture pointer events (erozell@outlook.com)

## 0.0.0-canary.386

Wed, 29 Sep 2021 05:06:54 GMT

### Changes

- Make Hermes consume the ICU.dll in Windows 10 for i18n Earlier we had a WinNLS based stub implementation to avoid depending on ICU. (anandrag@microsoft.com)
- Check constants in generated turbo module specs (53799235+ZihanChen-MSFT@users.noreply.github.com)
- ReactNativeHost ReloadInstance and UnloadInstance actions do not always fire completed events (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.385

Tue, 28 Sep 2021 05:07:03 GMT

### Changes

- Integrate 9/23 (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.384

Sat, 25 Sep 2021 05:06:39 GMT

### Changes

- Add CheckConstants<TModule, TModuleSpec> for REACT_GET_CONSTANTS (53799235+ZihanChen-MSFT@users.noreply.github.com)

## 0.0.0-canary.383

Fri, 24 Sep 2021 05:06:42 GMT

### Changes

- Integrate RN nightly 9/16. (igklemen@microsoft.com)

## 0.0.0-canary.382

Thu, 23 Sep 2021 05:06:48 GMT

### Changes

- Remove Certificate From Template (34109996+chiaramooney@users.noreply.github.com)
- Revert creation of symbol packages, main codesign (jthysell@microsoft.com)

## 0.0.0-canary.381

Wed, 22 Sep 2021 05:06:43 GMT

### Changes

- Disable broken x64 debug build of ComponentTestt (jthysell@microsoft.com)
- Fix Bug in Animation Clamping (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.380

Tue, 21 Sep 2021 05:08:39 GMT

### Changes

- Issue#8397 Hermes profiler needs more work to function in win32 unpackaged apps Essentially, we are adding a new function to fetch the application data directory which works with both packaged and unpackaged apps, and consuming it in Hermes sampling profiler. (anandrag@microsoft.com)
- Integrate RN nightly build 9/9. (igklemen@microsoft.com)

## 0.0.0-canary.379

Sat, 18 Sep 2021 05:07:45 GMT

### Changes

- Adds autoFocus prop to FlyoutViewManager (erozell@outlook.com)
- Migrate NapiJsiRuntime from V8/JSI. (julio.rocha@microsoft.com)
- "add missing include due to pr conflict" (agnel@microsoft.com)
- Adds shouldConstrainToRootBounds prop to Flyout (erozell@outlook.com)
- Initial implementation of TextVisitor (erozell@outlook.com)

## 0.0.0-canary.378

Fri, 17 Sep 2021 05:06:53 GMT

### Changes

- Enable publishing NuGet symbol packages (jthysell@microsoft.com)
- Fix Break in Fast Refresh Behavior (34109996+chiaramooney@users.noreply.github.com)
- Ensures IsHitTestVisible is set on correct view (erozell@outlook.com)
- Allow injection of custom UI thread (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.377

Thu, 16 Sep 2021 05:06:44 GMT

### Changes

- Adds showMode prop to FlyoutViewManager (erozell@outlook.com)

## 0.0.0-canary.376

Wed, 15 Sep 2021 05:07:04 GMT

### Changes

- Provide more TS type information for ViewWindows (30809111+acoates-ms@users.noreply.github.com)
- Generate anonymous objects in correct order for turbo module (53799235+ZihanChen-MSFT@users.noreply.github.com)

## 0.0.0-canary.375

Tue, 14 Sep 2021 05:07:02 GMT

### Changes

- Bump @react-native-windows/cli to v0.0.0-canary.86 (jthysell@microsoft.com)

## 0.0.0-canary.374

Sat, 11 Sep 2021 05:06:55 GMT

### Changes

- Bump hermes to v0.9 (anandrag@microsoft.com)

## 0.0.0-canary.373

Fri, 10 Sep 2021 05:07:31 GMT

### Changes

- Generate `std::vector<T>` for array types in turbo modules (53799235+ZihanChen-MSFT@users.noreply.github.com)
- Fix EBUSY race conditions between metro bundler and msbuild (dannyvv@microsoft.com)

## 0.0.0-canary.372

Thu, 09 Sep 2021 05:07:46 GMT

### Changes

- Generate nullable type for turbo module (53799235+ZihanChen-MSFT@users.noreply.github.com)

## 0.0.0-canary.371

Wed, 08 Sep 2021 05:08:53 GMT

### Patches

- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.0.2 (ngerlem@microsoft.com)
- Bump @rnw-scripts/eslint-config to v1.1.8 (ngerlem@microsoft.com)

### Changes

- Integrate 9/2 (34109996+chiaramooney@users.noreply.github.com)
- announce changes to accessibilityState (agnel@microsoft.com)
- Match Alert module with NativeDialogManagerAndroidSpec.h (53799235+ZihanChen-MSFT@users.noreply.github.com)
- Set consistent node requirements on our packages (ngerlem@microsoft.com)

## 0.0.0-canary.370

Sat, 04 Sep 2021 05:06:39 GMT

### Changes

- Fix race condition when building customer projects (dannyvv@microsoft.com)

## 0.0.0-canary.369

Fri, 03 Sep 2021 05:06:04 GMT

### Changes

- Fire onMouseEnter/Leave events on pointer conclude (erozell@outlook.com)
- Generate aliased struct for turbo module (53799235+ZihanChen-MSFT@users.noreply.github.com)
- Provide ability to specify name for the runtime instance when debugging (30809111+acoates-ms@users.noreply.github.com)
- Enable building on Visual Studio 2022 (julio.rocha@microsoft.com)
- Integrate 8/25 Nightly RN Build (Base of 0.66) (ngerlem@microsoft.com)

## 0.0.0-canary.368

Wed, 01 Sep 2021 05:07:18 GMT

### Changes

- Integrate 8/11 Nightly RN Build (ngerlem@microsoft.com)
- add accessibility UIA headings (agnel@microsoft.com)

## 0.0.0-canary.367

Tue, 31 Aug 2021 05:07:15 GMT

### Changes

- Allow override of global.nativeLoggingHook (30809111+acoates-ms@users.noreply.github.com)
- Remove unused code (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.366

Sat, 28 Aug 2021 05:06:32 GMT

### Changes

- Pass JSValueArgWriter around instead of immediately converting to dynamic (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.365

Wed, 25 Aug 2021 05:07:15 GMT

### Changes

- Integrate 7/28 Nightly RN Build (ngerlem@microsoft.com)
- Set Shared WindowsTargetPlatformVersion in External Property Sheets (ngerlem@microsoft.com)
- Consume NAPI V8 JSI Runtime (julio.rocha@microsoft.com)

## 0.0.0-canary.364

Mon, 23 Aug 2021 05:10:28 GMT

### Changes

- Integrate 7/7 Nightly RN Build (ngerlem@microsoft.com)

## 0.0.0-canary.363

Sat, 21 Aug 2021 05:09:03 GMT

### Changes

- Fix crash in NativeUIManager when handling "extra layout" nodes (aschultz@microsoft.com)
- Fix crash in KeyboardHelper when provided undefined keyDownEvents prop. (aschultz@microsoft.com)
- Enable use of 'focusable' prop on ControlViewManager-derived controls (aschultz@microsoft.com)

## 0.0.0-canary.362

Fri, 20 Aug 2021 05:05:48 GMT

### Changes

- Integrate 6/30 Nightly RN Build (ngerlem@microsoft.com)
- Exclude WinMD AttributeNameAttribute (ngerlem@microsoft.com)
- Integrate 6/23 Nightly RN Build (ngerlem@microsoft.com)
- Integrate 7/7 Nightly RN Build (ngerlem@microsoft.com)
- Fixes issues with Text backgroundColor (erozell@outlook.com)

## 0.0.0-canary.361

Wed, 18 Aug 2021 05:06:18 GMT

### Changes

- Enable inlineRequires for all projects (ngerlem@microsoft.com)

## 0.0.0-canary.360

Tue, 17 Aug 2021 05:09:46 GMT

### Changes

- Add experimentalFeatures to projectConfig result (jthysell@microsoft.com)

## 0.0.0-canary.359

Sat, 14 Aug 2021 05:08:23 GMT

### Changes

- Prevent crash in AnimationDriver when RN instance destroyed (erozell@outlook.com)

## 0.0.0-canary.358

Wed, 11 Aug 2021 05:09:13 GMT

### Changes

- Skip user agent HTTP header validation. (erozell@outlook.com)

## 0.0.0-canary.357

Tue, 10 Aug 2021 05:11:09 GMT

### Changes

- Fixes various issues related to clang compile (erozell@outlook.com)
- Bump to Hermes 0.8.1, Debug performance, HBC bundle, CPU Sampling profiler (email not defined)
- Rename API for changing BackHandler behavior (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.356

Sun, 08 Aug 2021 05:06:42 GMT

### Changes

- Clear tintColor when prop set to null (erozell@outlook.com)

## 0.0.0-canary.355

Sat, 07 Aug 2021 05:06:10 GMT

### Changes

- Sets the default button for the ContentDialog (erozell@outlook.com)

## 0.0.0-canary.354

Fri, 06 Aug 2021 05:09:11 GMT

### Changes

- Add QuirkSettings::SetEnableBackHandler to opt out of the backhandler behaviors (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.353

Thu, 05 Aug 2021 05:07:20 GMT

### Changes

- Do not write codegen files if the contents have not changed, as this breaks incremental builds (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.352

Wed, 04 Aug 2021 05:05:41 GMT

### Changes

- add binskim analysis to CI (agnel@microsoft.com)
- Add some jsvalue reader helpers for more xaml types (asklar@microsoft.com)
- Add root tag to CreateView in ViewManagerBase (erozell@outlook.com)
- Add cxx unit test for xaml types (asklar@microsoft.com)

## 0.0.0-canary.351

Tue, 03 Aug 2021 05:10:45 GMT

### Changes

- Work around XAML Islands issue with TextCommandBarFlyout (erozell@outlook.com)

## 0.0.0-canary.350

Sun, 01 Aug 2021 05:08:39 GMT

### Changes

- Fix issue using react-native-debugger with react-native-windows (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.349

Sun, 25 Jul 2021 05:09:20 GMT

### Changes

- Remove DatePicker and PickerWindows (ngerlem@microsoft.com)

## 0.0.0-canary.348

Fri, 23 Jul 2021 05:08:40 GMT

### Changes

- Fix warning of double-importing ExperimentalFeatures.props (dannyvv@microsoft.com)
- Suppress warnings of unused variables in FaceBook code (dannyvv@microsoft.com)
- Coalesce RN View onLayout events (erozell@outlook.com)

## 0.0.0-canary.347

Thu, 22 Jul 2021 05:05:25 GMT

### Changes

- Remove AppTheme Shim (ngerlem@microsoft.com)

## 0.0.0-canary.346

Wed, 21 Jul 2021 05:06:26 GMT

### Changes

- "0.65" -> "Future Version" in deprecation warnings (ngerlem@microsoft.com)

## 0.0.0-canary.345

Tue, 20 Jul 2021 05:04:42 GMT

### Changes

- add togglebutton accessibilityRole (agnel@microsoft.com)
- Fix long path issues for managed projects (dannyvv@microsoft.com)

## 0.0.0-canary.344

Sat, 17 Jul 2021 05:08:12 GMT

### Changes

- Use WinUI 2.x ProgressRing instead of XAML ProgressRing (asklar@microsoft.com)

## 0.0.0-canary.343

Fri, 16 Jul 2021 05:07:06 GMT

### Changes

- Including hermes by default in binary distributions (email not defined)
- Disable 'unreachable code' warning for RethrowJsiError usage. (aschultz@microsoft.com)
- Integrate June 9 Nightly RN Build (ngerlem@microsoft.com)

## 0.0.0-canary.342

Wed, 14 Jul 2021 06:00:50 GMT

### Changes

- Set ToolsVersion to Current (julio.rocha@microsoft.com)

## 0.0.0-canary.341

Tue, 13 Jul 2021 05:06:16 GMT

### Changes

- Use DispatcherTimer unless animation frame needed (erozell@outlook.com)
- DisconnectFromView can be called on an view that has no connected tag. Also fix exceptions to be thrown by value as the rest of the code expects them to be (asklar@microsoft.com)
- Update Loading bundle UI, add ProgressRing (asklar@microsoft.com)
-  Consuming C# friendly hermes nuget package (email not defined)

## 0.0.0-canary.340

Mon, 12 Jul 2021 05:05:31 GMT

### Changes

- Batch calls to alert() instead of crashing (asklar@microsoft.com)

## 0.0.0-canary.339

Fri, 09 Jul 2021 05:06:27 GMT

### Changes

- Match native View.keyDownEvents behavior in JS. (igklemen@microsoft.com)
- Adds timestamp to onKeyUp/Down events (erozell@outlook.com)

## 0.0.0-canary.338

Thu, 08 Jul 2021 05:05:44 GMT

### Changes

- Add hooks to allow instance to be usable with pluggable UI platform (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.337

Wed, 07 Jul 2021 05:06:28 GMT

### Changes

- Update Button Styling for 2.6 (34109996+chiaramooney@users.noreply.github.com)
- folly update (agnel@microsoft.com)

## 0.0.0-canary.336

Fri, 02 Jul 2021 05:06:31 GMT

### Patches

- Bump @rnw-scripts/jest-out-of-tree-resolver to v1.0.2 (ngerlem@microsoft.com)

### Changes

- Remove unnecessary line from GetCompositor (erozell@outlook.com)
- Fork VirtualizedList to its own package (ngerlem@microsoft.com)

## 0.0.0-canary.335

Wed, 30 Jun 2021 05:07:31 GMT

### Patches

- Bump @rnw-scripts/jest-out-of-tree-resolver to v1.0.1 (ngerlem@microsoft.com)
- Bump @rnw-scripts/jest-out-of-tree-snapshot-resolver to v1.0.1 (ngerlem@microsoft.com)

### Changes

- Enable List UTs in react-native-win32 (ngerlem@microsoft.com)

## 0.0.0-canary.334

Tue, 29 Jun 2021 05:06:48 GMT

### Changes

- add local nuspec for reunion (asklar@microsoft.com)
- Use in-process WS server for RNTesterIntegrationtests (julio.rocha@microsoft.com)
- Update MUX to 2.6.0 (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.333

Sun, 27 Jun 2021 05:08:11 GMT

### Changes

- Removed Microsoft.ReactNative.Manager.ReactPackageProvider registration from C# template (matteo.pagani@microsoft.com)

## 0.0.0-canary.332

Sat, 26 Jun 2021 05:06:48 GMT

### Changes

- Upgrade to boost 1.76.0.0 (julio.rocha@microsoft.com)

## 0.0.0-canary.331

Fri, 25 Jun 2021 05:09:48 GMT

### Changes

- Run RN List Jest Tests (ngerlem@microsoft.com)

## 0.0.0-canary.330

Thu, 24 Jun 2021 05:08:43 GMT

### Changes

- Use older SDK for the purpose of Reunion projection (asklar@microsoft.com)
- Update V8 package version (tudor.mihai@microsoft.com)

## 0.0.0-canary.329

Wed, 23 Jun 2021 00:22:52 GMT

### Changes

- Create cswinrt projection nuget project (asklar@microsoft.com)

## 0.0.0-canary.328

Tue, 22 Jun 2021 05:07:16 GMT

### Changes

- Have script store return nullptr on facebook::jsi::JSINativeException (julio.rocha@microsoft.com)

## 0.0.0-canary.327

Fri, 18 Jun 2021 05:06:48 GMT

### Changes

- FacadeType extended with None to avoid crash for unsupported values (Bartosz.Klonowski@callstack.com)
- More cases of *Undefined* are popping up in MsBuild (dannyvv@microsoft.com)

## 0.0.0-canary.326

Thu, 17 Jun 2021 05:07:57 GMT

### Changes

- Fix crash when adding a ReactRootView while reloading a ReactHost (30809111+acoates-ms@users.noreply.github.com)
- Integrate 6/2 (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.325

Wed, 16 Jun 2021 05:08:34 GMT

### Changes

- Fix deadlock when rapidly reloading instance (30809111+acoates-ms@users.noreply.github.com)
- TurboModules might be kept alive by RNH when instance is shutdown (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.324

Tue, 15 Jun 2021 05:06:39 GMT

### Changes

- Remove JavaScriptMainModuleName and DebugHost (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.323

Sat, 12 Jun 2021 05:06:29 GMT

### Changes

- Better reporting of failures to load the bundle file (30809111+acoates-ms@users.noreply.github.com)
- Reduce string conversions when reporting hresult_error (julio.rocha@microsoft.com)

## 0.0.0-canary.322

Fri, 11 Jun 2021 05:08:55 GMT

### Patches

- Bump react-native-platform-override to v1.4.17 (ngerlem@microsoft.com)

### Changes

- fix pipeline casing of x64/x86 as yaml string compare is case sensitive (dannyvv@microsoft.com)
- Disable test that seems to hang on PR validaton (dannyvv@microsoft.com)

## 0.0.0-canary.321

Thu, 10 Jun 2021 05:10:10 GMT

### Changes

- Fix Microsoft.ReactNative unit tests (vmorozov@microsoft.com)

## 0.0.0-canary.320

Wed, 09 Jun 2021 05:10:07 GMT

### Changes

- Integrate May 19th (igklemen@microsoft.com)

## 0.0.0-canary.319

Sat, 05 Jun 2021 05:09:53 GMT

### Changes

- Condition using memory mapped buffer to runtime option JSI.MemoryMappedScriptStore (julio.rocha@microsoft.com)
- Mark QuirkSettings as Experimental (30809111+acoates-ms@users.noreply.github.com)
- Emit `onSubmitEditing` before clearing text (erozell@outlook.com)
- Update Button Hover (34109996+chiaramooney@users.noreply.github.com)
- Integrate May 12th RN nightly build. (igklemen@microsoft.com)

## 0.0.0-canary.318

Thu, 03 Jun 2021 05:09:47 GMT

### Patches

- Bump react-native-platform-override to v1.4.15 (ngerlem@microsoft.com)
- Bump @rnw-scripts/eslint-config to v1.1.7 (ngerlem@microsoft.com)

### Changes

- Upgrade Windows SDK to 10.0.19041.0 (julio.rocha@microsoft.com)
- Update V8 package version (tudor.mihai@microsoft.com)
- Allow propagating WinRT WS resource constructor exceptions (julio.rocha@microsoft.com)
- Do not mark instance as IsProfiling when using fastrefresh (30809111+acoates-ms@users.noreply.github.com)
- Adds event coalescing to TouchEventHandler (erozell@outlook.com)
- Enable esModuleInterop Repo Wide (ngerlem@microsoft.com)
- I18n.AllowRTL should default to true (30809111+acoates-ms@users.noreply.github.com)
- Add uwp version 2.2.12 (agnel@microsoft.com)
- Add error message when an exception happens in a native module (in Debug) (asklar@microsoft.com)
- Make private constructor certExceptions r-value (julio.rocha@microsoft.com)
- Check for missing dependencies during lint (ngerlem@microsoft.com)
- Hermes inspector was broken on Hermes v0.8 package as some changes were not correctly migrated from 0.7 branch. (email not defined)
- Integrate RN nightly May 5. (igklemen@microsoft.com)
- Native build logic shouldn't delete PCH's on all CI machines (ngerlem@microsoft.com)
- Make Fabric a per RootView setting (30809111+acoates-ms@users.noreply.github.com)
- Fix JSValue memory leak in move constructor (vmorozov@microsoft.com)

## 0.0.0-canary.317

Tue, 25 May 2021 19:36:43 GMT

### Changes

- Prepare files for default branch rename (dannyvv@microsoft.com)
- add forked ToAscii.h unblocking CI (agnel@microsoft.com)

## 0.0.0-canary.316

Fri, 21 May 2021 21:40:00 GMT

### Changes

- [Fabric] Add support for PlatformColor (30809111+acoates-ms@users.noreply.github.com)
- Fixes bug in BatchingEventEmitter (erozell@outlook.com)
- folly update (agnel@microsoft.com)

## 0.0.0-canary.315

Fri, 21 May 2021 05:17:18 GMT

### Patches

- Bump react-native-platform-override to v1.4.14 (ngerlem@microsoft.com)

### Changes

- Integrate Apr 28 (base of 0.65) Nightly RN Build (ngerlem@microsoft.com)

## 0.0.0-canary.314

Wed, 19 May 2021 05:06:54 GMT

### Changes

- Fix transitive dependencies for C# nuget-based apps (jthysell@microsoft.com)

## 0.0.0-canary.313

Tue, 18 May 2021 05:05:13 GMT

### Changes

- Fabric: Add support view View.opacity and View.borderRadius (30809111+acoates-ms@users.noreply.github.com)
- Fabric: Add support for Image events, blurRadius and tintColor (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.312

Mon, 17 May 2021 05:11:32 GMT

### Changes

- Exit early during text transform upward tree traversal. (igklemen@microsoft.com)

## 0.0.0-canary.311

Sat, 15 May 2021 05:06:21 GMT

### Changes

- Enabling Hermes Inspector (anandrag@microsoft.com)

## 0.0.0-canary.310

Fri, 14 May 2021 05:06:39 GMT

### Changes

- Use memory mapping for ScriptStore::tryGetPreparedScript (julio.rocha@microsoft.com)

## 0.0.0-canary.309

Thu, 13 May 2021 05:11:48 GMT

### Changes

- Hook up view component codegen (30809111+acoates-ms@users.noreply.github.com)
- Emit TextInput onChangeText before onSelectionChange (erozell@outlook.com)

## 0.0.0-canary.308

Tue, 11 May 2021 05:06:47 GMT

### Changes

- Enable C++20 builds (asklar@microsoft.com)
- Generate cgmanifest.json for downloaded source dependencies (jthysell@microsoft.com)
- Combine ReactRootView and ReactRootControl (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.307

Sun, 09 May 2021 05:06:22 GMT

### Changes

- Fix warnings and improve C++ includes (vmorozov@microsoft.com)
- Move fmt project into 'Dependencies (External)' folder (vmorozov@microsoft.com)

## 0.0.0-canary.306

Sat, 08 May 2021 05:05:56 GMT

### Changes

- Update Button Styling for Windows (34109996+chiaramooney@users.noreply.github.com)
- Remove legacy UWP WebSocket module (julio.rocha@microsoft.com)

## 0.0.0-canary.305

Fri, 07 May 2021 05:07:30 GMT

### Changes

- Fix ReactContext::DispatchEvent (vmorozov@microsoft.com)

## 0.0.0-canary.304

Wed, 05 May 2021 16:27:31 GMT

### Changes

- Rename remaining react::uwp namespaces to Microsoft::ReactNative (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.303

Tue, 04 May 2021 05:10:45 GMT

### Changes

- Fix Text foreground overwritten by backgroundColor. (igklemen@microsoft.com)
- If initial value is set, updated TextInput.value changes will not be reflected (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.302

Sat, 01 May 2021 05:05:57 GMT

### Changes

- Forked folly for SDL compliance (agnel@microsoft.com)
- Update brush cache when theme changes (asklar@microsoft.com)

## 0.0.0-canary.301

Fri, 30 Apr 2021 05:06:16 GMT

### Changes

- Allow `lineHeight` settings less than font height (erozell@outlook.com)
- Remove incorrect mapping from virtual key 192 (erozell@outlook.com)

## 0.0.0-canary.300

Thu, 29 Apr 2021 05:07:20 GMT

### Changes

- Adds 'autoFocus' prop to TextInput (erozell@outlook.com)
- Integrate April 22 RN Nightly Build (ngerlem@microsoft.com)
- Fix MSBuild Bundling When Path Contains Spaces (ngerlem@microsoft.com)
- Remove Forking Due to "acceptsKeyboardFocus" Invariant Checks (ngerlem@microsoft.com)
- Remove ARM32 Support (ngerlem@microsoft.com)
- Update to latest @types/react-native (ngerlem@microsoft.com)
- Remove version from ExperimentalFeatures.props links (ngerlem@microsoft.com)

## 0.0.0-canary.299

Wed, 28 Apr 2021 05:07:02 GMT

### Changes

- Changes required to run in a Reunion app (asklar@microsoft.com)
- Very early fabric implementation (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.298

Tue, 27 Apr 2021 05:09:48 GMT

### Changes

- Update Microsoft.ChakraCore to 1.11.24 (jthysell@microsoft.com)
- Fix CI after change to Format library (dannyvv@microsoft.com)

## 0.0.0-canary.297

Sat, 24 Apr 2021 05:06:52 GMT

### Changes

- Replace fmt stub with real implementation (30809111+acoates-ms@users.noreply.github.com)
- Adds declarative props to clear/submit TextInput (erozell@outlook.com)
- Integration Apr 1 - Apr 15 (34109996+chiaramooney@users.noreply.github.com)
- Remove unused ChakraNativeModules files (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.296

Fri, 23 Apr 2021 05:08:07 GMT

### Changes

- restore some SDL warnings (agnel@microsoft.com)

## 0.0.0-canary.295

Wed, 21 Apr 2021 05:06:31 GMT

### Changes

- restore some SDL warnings (agnel@microsoft.com)

## 0.0.0-canary.294

Tue, 20 Apr 2021 05:06:21 GMT

### Changes

- fix filter project merge (asklar@microsoft.com)

## 0.0.0-canary.293

Sat, 17 Apr 2021 05:08:13 GMT

### Changes

- Layout wrongly overwrites width/height coming from view manager (asklar@microsoft.com)

## 0.0.0-canary.292

Fri, 16 Apr 2021 05:08:38 GMT

### Changes

- Integrate 4/1 nightly RN build. (igklemen@microsoft.com)
- Calling UIManager.dispatchViewManagerCommand should trigger updates (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.291

Thu, 15 Apr 2021 05:09:36 GMT

### Changes

- Fix XAML Visibility for `display:none` (agnel@microsoft.com)
- re-enabling 4267 & 4100 (agnel@microsoft.com)

## 0.0.0-canary.290

Wed, 14 Apr 2021 05:08:14 GMT

### Changes

- Enable any platform color to be used in PlatformColor() (asklar@microsoft.com)

## 0.0.0-canary.289

Tue, 13 Apr 2021 05:07:37 GMT

### Changes

- Fixes bug where raw text update overwrites all text (erozell@outlook.com)
- Add functionality to setAccessibilityFocus method (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.288

Sat, 10 Apr 2021 05:06:27 GMT

### Changes

- Allow swapping to System Chakra at runtime. (julio.rocha@microsoft.com)
- Fixes textTransform recursion (erozell@outlook.com)
- Integrate 3/18 nightly RN build. (igklemen@microsoft.com)

## 0.0.0-canary.287

Thu, 08 Apr 2021 05:07:22 GMT

### Changes

- Fix onKeyDown/onKeyUp events not firing after reload (stecrain@microsoft.com)

## 0.0.0-canary.286

Tue, 06 Apr 2021 05:05:03 GMT

### Changes

- Revert "Fix touch event crash (#6692)" (igklemen@microsoft.com)

## 0.0.0-canary.285

Fri, 02 Apr 2021 05:07:19 GMT

### Changes

- Add onKeyDown/onKeyUp to Pressable. (igklemen@microsoft.com)

## 0.0.0-canary.284

Thu, 01 Apr 2021 05:07:27 GMT

### Changes

- Update to new Folly version (asklar@microsoft.com)

## 0.0.0-canary.283

Sun, 28 Mar 2021 05:06:13 GMT

### Changes

- Implement JSI getOwnPropertyDescriptor (asklar@microsoft.com)

## 0.0.0-canary.282

Fri, 26 Mar 2021 21:27:59 GMT

### Changes

- Fix some doc typos, generate docs in CI (asklar@microsoft.com)

## 0.0.0-canary.281

Fri, 26 Mar 2021 05:06:37 GMT

### Changes

- Enable libraries to use NuGet too (avoid mdmerge MDM2009 error) (asklar@microsoft.com)
- Suppress onLayout event when layout has not changed (erozell@outlook.com)

## 0.0.0-canary.280

Thu, 25 Mar 2021 05:06:57 GMT

### Changes

- Fix app template to use app.json's name for main component name (jthysell@microsoft.com)

## 0.0.0-canary.279

Tue, 23 Mar 2021 05:06:08 GMT

### Changes

- Fix c++20 issues (asklar@microsoft.com)

## 0.0.0-canary.278

Fri, 19 Mar 2021 05:12:09 GMT

### Changes

- Add retries to Folly download since it sometimes fails in CI (asklar@microsoft.com)
- Make BaseWebSocketResource destructor noexcept (julio.rocha@microsoft.com)
- Enable overriding WinUI and SDK versions via ExperimentalFeatures.props (asklar@microsoft.com)

## 0.0.0-canary.277

Thu, 18 Mar 2021 05:08:24 GMT

### Changes

- Add doc comments to IDL files (vmorozov@microsoft.com)

## 0.0.0-canary.276

Wed, 17 Mar 2021 05:18:22 GMT

### Changes

- Fix redbox on boot when using web debugging (30809111+acoates-ms@users.noreply.github.com)
- Minor docs update for ReactDispatcherHelper (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.275

Tue, 16 Mar 2021 05:07:08 GMT

### Changes

- AzDO image now installs uwp package 6.2.11, not 6.2.10; Update Codegen UnitTest (asklar@microsoft.com)

## 0.0.0-canary.274

Sun, 14 Mar 2021 05:06:38 GMT

### Changes

- update to newer cppwinrt, 2-3% reduction in binary size (asklar@microsoft.com)

## 0.0.0-canary.273

Sat, 13 Mar 2021 05:08:04 GMT

### Changes

- Add method support for Xaml Islands (34109996+chiaramooney@users.noreply.github.com)
- Change TextInput cursor behavior (erozell@outlook.com)

## 0.0.0-canary.272

Fri, 12 Mar 2021 05:07:46 GMT

### Changes

- Include Hermes NuGet Package By Default (ngerlem@microsoft.com)
- Raise Instance notifications in JSDispatcher thread (vmorozov@microsoft.com)

## 0.0.0-canary.271

Thu, 11 Mar 2021 05:07:32 GMT

### Changes

- Enable view managers to listen for JS event attach/detach (asklar@microsoft.com)
- Fixes case where focus commands may be ignored (erozell@outlook.com)
- Enabling codesigning via ESRP (jthysell@microsoft.com)

## 0.0.0-canary.270

Wed, 10 Mar 2021 05:10:47 GMT

### Changes

- More doc formatting (asklar@microsoft.com)

## 0.0.0-canary.269

Tue, 09 Mar 2021 22:34:34 GMT

### Changes

- beachball fixes (jthysell@microsoft.com)

## 0.0.0-canary.268

Tue, 09 Mar 2021 21:16:42 GMT

### Changes

- beachball sync (jthysell@microsoft.com)
- Fix rnw-dependencies.ps1: VS Enterprise, require 18362 sdk, add cppwinrt vsix for rnw devs (asklar@microsoft.com)

## 0.0.0-canary.265

Tue, 09 Mar 2021 18:00:37 GMT

### Changes

- Integrate 6/3 RN nigtly build. (igklemen@microsoft.com)
- Clarify IJSValueWriter/IJSValueReader docs (asklar@microsoft.com)
- fix bad merge (asklar@microsoft.com)
- Disable warning 4103 in MemoryMappedBufferTests.cpp (julio.rocha@microsoft.com)
- Clarify IJSValueWriter/IJSValueReader docs (asklar@microsoft.com)
- Integrate 2/20 (igklemen@microsoft.com)

## 0.0.0-canary.264

Mon, 08 Mar 2021 20:49:18 GMT

### Changes

- Avoid re-registering render callbacks when coalescing single element queue (ngerlem@microsoft.com)

## 0.0.0-canary.263

Fri, 05 Mar 2021 16:31:03 GMT

### Changes

- remove stale appium comment (igklemen@microsoft.com)
- Fix right click warning. (igklemen@microsoft.com)
- Remove unnecessary exceptions to unblock some partners (asklar@microsoft.com)
- Coalesce ScrollView Messages (ngerlem@microsoft.com)
- Remove ChakraExecutor (non-JSI) (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.262

Thu, 04 Mar 2021 05:05:53 GMT

### Patches

- Bump react-native-platform-override to v1.4.13 (dannyvv@microsoft.com)

### Changes

- Some XAML events do not have a sender (e.g. Loaded) (asklar@microsoft.com)
- Update WinAppDriver version requirement (asklar@microsoft.com)
- Fixes registration name for TextInput onScroll (erozell@outlook.com)
- Integrate 2/9 nightly RN build. (igklemen@microsoft.com)
- Ensure root views are properly unloaded (#7221) (skyle@fb.com)
- Narrow fix for tintColor and repeat images (erozell@outlook.com)
- Fix RN runtimeExecutor use of std::thread (asklar@microsoft.com)

## 0.0.0-canary.261

Tue, 02 Mar 2021 05:06:32 GMT

### Changes

- Fix announceForAccessibility (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.260

Fri, 26 Feb 2021 05:06:35 GMT

### Changes

- Revert "Fix DispatchEvent for events that don't have a sender (#7207)" (asklar@microsoft.com)

## 0.0.0-canary.259

Thu, 25 Feb 2021 05:05:52 GMT

### Changes

- Some XAML events do not have a sender (e.g. Loaded) (asklar@microsoft.com)
- [Image] add svg data uri support (email not defined)

## 0.0.0-canary.258

Tue, 23 Feb 2021 05:06:42 GMT

### Changes

- Fixes race conditions for ReactImage (erozell@outlook.com)
- Fix websocket crash when bundler goes away (asklar@microsoft.com)

## 0.0.0-canary.257

Sat, 20 Feb 2021 05:06:12 GMT

### Changes

- Include RuntimeExecutor.h in nuget (30809111+acoates-ms@users.noreply.github.com)
- [Perf] Make DesktopWindowMessage a struct (asklar@microsoft.com)
- Drop WebSocketModule integration tests (julio.rocha@microsoft.com)

## 0.0.0-canary.256

Thu, 18 Feb 2021 05:07:11 GMT

### Changes

- Improve Microsoft.ReactNative compilation speed (vmorozov@microsoft.com)
- Fix DevMenuControl.xbf copy conflict (vmorozov@microsoft.com)
- Set up mechanism to forward window messages from [WinUI 3] xaml islands. Update AppTheme and DeviceInfo module. (asklar@microsoft.com)
- Integrate 1/31 Nightly RN Build (ngerlem@microsoft.com)
- Add IViewManagerCreateWithProperties to allow VMs to change behavior at create time (asklar@microsoft.com)
- Integrate rnw-dependencies into react-native doctor (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.255

Sun, 14 Feb 2021 05:06:10 GMT

### Changes

- Update WinUI 3 package to Preview 4 (asklar@microsoft.com)

## 0.0.0-canary.254

Fri, 12 Feb 2021 05:19:35 GMT

### Changes

- Fixed typo in template which breaks C# autolinking (jthysell@microsoft.com)
- Fix all package typos (jthysell@microsoft.com)
- Fix cursor resetting in TextInput. (igklemen@microsoft.com)

## 0.0.0-canary.253

Thu, 11 Feb 2021 05:08:29 GMT

### Patches

- Bump react-native-platform-override to v1.4.12 (ngerlem@microsoft.com)

### Changes

- Minor doc update (30809111+acoates-ms@users.noreply.github.com)
- Make modules use the app's buildFlags.props (asklar@microsoft.com)
- Improve compile time by increasing paralelism (dannyvv@microsoft.com)
- Rename "BuildFlags.props" to "ExperimentalFeatures.props" (ngerlem@microsoft.com)

## 0.0.0-canary.252

Wed, 10 Feb 2021 05:06:37 GMT

### Changes

- Build apps for either/or WinUI 3 or XAML (asklar@microsoft.com)

## 0.0.0-canary.251

Tue, 09 Feb 2021 05:07:37 GMT

### Changes

- [Fix] ScrollView.ScrollToEnd not working for vertical lists (igklemen@microsoft.com)
- Bump just-scripts from 1.3.2 to 1.3.3 (dannyvv@microsoft.com)
- Doxysaurus tool to generate docs for  C++ (vmorozov@microsoft.com)

## 0.0.0-canary.250

Mon, 08 Feb 2021 05:05:41 GMT

### Changes

- Fix Switch.onChange (igklemen@microsoft.com)

## 0.0.0-canary.249

Thu, 04 Feb 2021 05:05:58 GMT

### Changes

- Initialize ETW provider only once (asklar@microsoft.com)

## 0.0.0-canary.248

Wed, 03 Feb 2021 05:05:12 GMT

### Changes

- Fix template for WinUI3 C# App by expanding namespace of argument in AppOnActivated (dannyvv@microsoft.com)
- AllAnimations only exists on RS5 (asklar@microsoft.com)
- Fix deep linking activation (vmorozov@microsoft.com)

## 0.0.0-canary.247

Tue, 02 Feb 2021 05:05:37 GMT

### Changes

- Allow custom view managers to be able to trigger our logic to run native layout (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.246

Sat, 30 Jan 2021 05:06:38 GMT

### Changes

- App crashes at startup on RS3 because of RS4+ API usage (asklar@microsoft.com)

## 0.0.0-canary.245

Fri, 29 Jan 2021 05:05:32 GMT

### Changes

- Remove disabling 4018 4055 4146 4242 (asklar@microsoft.com)

## 0.0.0-canary.244

Thu, 28 Jan 2021 05:06:47 GMT

### Patches

- Bump react-native-platform-override to v1.4.10 (dannyvv@microsoft.com)
- Bump react-native-windows-codegen to v1.1.14 (dannyvv@microsoft.com)

### Changes

- Leverage default config support in Just library and factor out common tasks (dannyvv@microsoft.com)

## 0.0.0-canary.243

Wed, 27 Jan 2021 05:06:36 GMT

### Patches

- Bump react-native-windows-codegen to v1.1.13 (ngerlem@microsoft.com)
- Bump react-native-platform-override to v1.4.9 (ngerlem@microsoft.com)

### Changes

- Update comments for IJSValueReader and IJSValueWriter (vmorozov@microsoft.com)
- use lifted DispatcherQueue (asklar@microsoft.com)
- Show TS Stack Traces on Uncaught CLI Exception (ngerlem@microsoft.com)
- Remove usage of deprecated API (asklar@microsoft.com)

## 0.0.0-canary.242

Tue, 26 Jan 2021 05:06:39 GMT

### Patches

- Bump react-native-platform-override to v1.4.8 (dannyvv@microsoft.com)

### Changes

- Update @types package versions in package.json from dependabot updates to yarn.lock (dannyvv@microsoft.com)
- Background/Foreground app state handlers should be registered from the xaml thread (asklar@microsoft.com)
- Rewrite E2ETest Specs (Removes Python Dependency) (ngerlem@microsoft.com)
- Integrate 1/21 Nightly RN Build (ngerlem@microsoft.com)

## 0.0.0-canary.241

Sat, 23 Jan 2021 05:08:20 GMT

### Changes

- react-native-windows package should include jest preset/setup files (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.240

Fri, 22 Jan 2021 05:07:27 GMT

### Changes

- Add new .net native and UWP runtime versions (asklar@microsoft.com)

## 0.0.0-canary.239

Thu, 21 Jan 2021 18:54:54 GMT

### Changes

- Update V8 and Hermes package versions (tudor.mihai@microsoft.com)

## 0.0.0-canary.238

Mon, 18 Jan 2021 05:08:29 GMT

### Changes

- Last year, we had plumbed the Systrace sections and events in the core react native to windows code and fired ETW events. But, it was hard for people to use because we used manifest based ETW events. This change converts the event triggering code to use Tracelogging APIs (aka self describing events) which doesn't require the manifest to be registered on the host machine to inspect traces.
 Post this change, the systrace events can be inspected on any windows machines where the RNW based apps are running by issuing the following commands, 
wpr.exe -start rnw.wprp
wpr.exe -stop rnw.etl
wpa.exe rnw.etl

This works for Win32 apps too, say Office. (mganandraj@outlook.com)

## 0.0.0-canary.237

Sun, 17 Jan 2021 05:08:07 GMT

### Changes

- Install .net core 3.1 for CodeGen project (asklar@microsoft.com)

## 0.0.0-canary.236

Sat, 16 Jan 2021 05:05:46 GMT

### Changes

- Fix missing commit from python dep (asklar@winse.microsoft.com)
- Fix ReactNotificationService for notifications between app and modules (vmorozov@microsoft.com)
- Treat WS protocols as scalar/array (julio.rocha@microsoft.com)
- Reduce number of windesktop forked files. (julio.rocha@microsoft.com)
- Add Python dependency to rnw-dependencies.ps1 (asklar@microsoft.com)

## 0.0.0-canary.235

Fri, 15 Jan 2021 05:07:01 GMT

### Patches

- Bump react-native-platform-override to v0.4.7 (canli@microsoft.com)

### Changes

- Add JSValue constructor for std::optional<T> (vmorozov@microsoft.com)
- Simplify Microsoft.ReactNative.IntegrationTests (vmorozov@microsoft.com)
- Updated doc comments in IReactNotificationService.idl (vmorozov@microsoft.com)
- Update clang-format version to 1.5.0 (vmorozov@microsoft.com)

## 0.0.0-canary.234

Thu, 14 Jan 2021 05:05:22 GMT

### Changes

- Move CallInvoker.h to TurboModule folder (vmorozov@microsoft.com)
- Fix unused variable warning in AbiCallInvoker (vmorozov@microsoft.com)
- Integrate RN nightly 13/1 build. (igklemen@microsoft.com)

## 0.0.0-canary.233

Wed, 13 Jan 2021 05:05:37 GMT

### Changes

- #6715 Add Workaround to Resolve textDecorationLine Bug (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.232

Tue, 12 Jan 2021 05:07:53 GMT

### Changes

- #6217 : Add Clearer Error Msg for YGValues (34109996+chiaramooney@users.noreply.github.com)
- Integrate 1/6 Nightly RN Build (ngerlem@microsoft.com)
- Integrate 1/7 Nightly RN Build (ngerlem@microsoft.com)

## 0.0.0-canary.230

Tue, 05 Jan 2021 05:06:42 GMT

### Changes

- Enable support for C++ TurboModules (vmorozov@microsoft.com)

## 0.0.0-canary.229

Tue, 29 Dec 2020 05:06:55 GMT

### Changes

- Fix newline issues in new cli project generated files (jthysell@microsoft.com)

## 0.0.0-canary.228

Thu, 24 Dec 2020 05:06:00 GMT

### Changes

- Consolidate JSI projects (julio.rocha@microsoft.com)

## 0.0.0-canary.227

Wed, 23 Dec 2020 05:07:22 GMT

### Changes

- Disable JSUpToDateCheck in design builds, ensure projects like e2etest don't spit out the sentinel files to the root of the drive (asklar@winse.microsoft.com)
- Check whether dependencies have been installed (asklar@winse.microsoft.com)
- Update Nuget to 2.5.0 (34109996+chiaramooney@users.noreply.github.com)

## 0.0.0-canary.226

Sat, 19 Dec 2020 05:06:39 GMT

### Changes

- Make package config more strict (dannyvv@microsoft.com)

## 0.0.0-canary.225

Fri, 18 Dec 2020 19:23:58 GMT

### Changes

- Specify full path when bundling (asklar@winse.microsoft.com)
- Fix tabIndex property for Button (igklemen@microsoft.com)
- Show HRESULT code as part of error message (julio.rocha@microsoft.com)
- In Xaml, IsTabStop makes a control be able to receive focus or not so we also need to set it when IsFocusable is set. (lamdoan@microsoft.com)
- Fix RedBox on topMouseLeave event. (igklemen@microsoft.com)
- Add onPressIn / onPressOut events to TextInput (igklemen@microsoft.com)
- Fix facebook::jsi::Runtime lifetime for ABI JSI (vmorozov@microsoft.com)

## 0.0.0-canary.224

Wed, 09 Dec 2020 05:07:19 GMT

### Changes

- Fix getting host objects and functions in JSI ABI (vmorozov@microsoft.com)

## 0.0.0-canary.223

Tue, 08 Dec 2020 03:20:37 GMT

### Changes

- Split out Universal build in Build and Test and have the Build run on the windev build agents (dannyvv@microsoft.com)
- TagProperty only exists on FrameworkElement and hyperlinks aren't FE (asklar@microsoft.com)
- Integrate 12/2 Nightly Build (ngerlem@microsoft.com)
- Fix multicore build, missing dependency on Folly (dannyvv@microsoft.com)
- Upgrade Min WinUI Version to 2.5 (34109996+chiaramooney@users.noreply.github.com)
- Fix destruction of UIManager in UI thread (vmorozov@microsoft.com)

## 0.0.0-canary.221

Thu, 03 Dec 2020 21:43:48 GMT

### Changes

- Fix version (ngerlem@microsoft.com)
- Update V8 package version; pass debuggerBreakOnNextLine property (tudor.mihai@microsoft.com)

## 0.0.0

Thu, 03 Dec 2020 05:06:17 GMT

### Changes

- Fix getting JsiRuntime for host functions (vmorozov@microsoft.com)

## 0.0.0-canary.220

Tue, 01 Dec 2020 05:05:07 GMT

### Changes

- document react_struct (igklemen@microsoft.com)

## 0.0.0-canary.219

Thu, 26 Nov 2020 05:06:06 GMT

### Changes

- Refactor ReactContext API (vmorozov@microsoft.com)

## 0.0.0-canary.218

Wed, 25 Nov 2020 05:06:16 GMT

### Changes

- Add error for users who try to build apps/libs via project instead of solution (jthysell@microsoft.com)

## 0.0.0-canary.217

Tue, 24 Nov 2020 05:08:17 GMT

### Changes

- Fix links in some docs, mark APIs as deprecated or experimental as appropriate (asklar@microsoft.com)
- Don't run bundling when doing intellisense builds (asklar@microsoft.com)
- Add more eslint rules (ngerlem@microsoft.com)

## 0.0.0-canary.216

Sun, 22 Nov 2020 05:06:06 GMT

### Changes

- fix invalidation bug and use Canvas.Top/Left (kmelmon@microsoft.com)
- fix panels with transforms leaking (stecrain@microsoft.com)

## 0.0.0-canary.215

Sat, 21 Nov 2020 05:05:40 GMT

### Changes

- Add ReactContext::ExecuteJsi method to use JSI in NativeModules (vmorozov@microsoft.com)

## 0.0.0-canary.214

Fri, 20 Nov 2020 05:08:43 GMT

### Changes

- WinUI 3 Preview 3 support (asklar@microsoft.com)
- Update lib template to default prefer RNW dir of consuming app (jthysell@microsoft.com)
- Integrate 11/18 RN Nightly Build 🎉 (ngerlem@microsoft.com)

## 0.0.0-canary.213

Thu, 19 Nov 2020 17:13:10 GMT

### Changes

- Update Nuget publish to not overwrite the created anycpu version (dannyvv@microsoft.com)
- Use lessthrow_await_adapter for WebSocketJSExecutor::ConnectAsync (julio.rocha@microsoft.com)

## 0.0.0-canary.212

Thu, 19 Nov 2020 05:06:10 GMT

### Changes

- Exclude Beast WebSocket from build by default. (julio.rocha@microsoft.com)
- fix typo (igklemen@microsoft.com)
- Add Yellowbox warnings for WIndows Variants of Lean Core Components (ngerlem@microsoft.com)

## 0.0.0-canary.211

Wed, 18 Nov 2020 03:10:51 GMT

### Changes

- CornerRadius only exists on RS5, restore the behavior to gracefully degrade on older OS releases (asklar@microsoft.com)
- Check for VS >= 16.5 (ngerlem@microsoft.com)

## 0.0.0-canary.209

Tue, 17 Nov 2020 05:05:00 GMT

### Changes

- Embed documentation of WinRT APIs in the winmd (asklar@microsoft.com)
- JSDispatcher should use JSCallInvoker internally (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.208

Mon, 16 Nov 2020 17:37:03 GMT

### Changes

- Fix publish (dannyvv@microsoft.com)

## 0.0.0-canary.207

Mon, 16 Nov 2020 14:39:19 GMT

### Changes

- Fix Publish pipeline due to moved file (dannyvv@microsoft.com)

## 0.0.0-canary.206

Mon, 16 Nov 2020 05:06:18 GMT

### Changes

- Update Managed ref assemblies to be AnpCpu (dannyvv@microsoft.com)

## 0.0.0-canary.205

Sat, 14 Nov 2020 05:04:43 GMT

### Changes

- Add a custom WinRT attribute to be used to store documentation strings for WinRT types (asklar@microsoft.com)
- Add win32 exports required for internal usage (email not defined)
- Fix appstate module (30809111+acoates-ms@users.noreply.github.com)
- Add Targets to check that developers have run yarn install before building (dannyvv@microsoft.com)

## 0.0.0-canary.203

Thu, 12 Nov 2020 05:05:57 GMT

### Changes

- Add Keyboard Events to TextWin32 (krsiler@microsoft.com)

## 0.0.0-canary.202

Wed, 11 Nov 2020 05:05:29 GMT

### Changes

- Remove Build-Time Native Code Patching (ngerlem@microsoft.com)

## 0.0.0-canary.201

Tue, 10 Nov 2020 05:05:13 GMT

### Changes

- Exclude *projectimports.zip from devmode metro config (asklar@microsoft.com)
- add force_layout to TextInput (igklemen@microsoft.com)

## 0.0.0-canary.200

Sat, 07 Nov 2020 05:04:58 GMT

### Changes

- Fix Bundling With "react-native-windows-init --useDevMode" (ngerlem@microsoft.com)
- Couple of minor cleanups to prep for fabric PR (30809111+acoates-ms@users.noreply.github.com)
- Fix PR validation by removing legacy generated header file (dannyvv@microsoft.com)
- Clear Unused Native Module Specs (ngerlem@microsoft.com)

## 0.0.0-canary.196

Wed, 04 Nov 2020 05:10:08 GMT

### Changes

- Autolinking fixes for C++ / C# interop (jthysell@microsoft.com)

## 0.0.0-canary.195

Tue, 03 Nov 2020 16:52:55 GMT

### Changes

- Update Microsoft.ReactNative NuGet Package to only contain release bits (dannyvv@microsoft.com)
- Add ReactNativeHost::FromContext method (vmorozov@microsoft.com)

## 0.0.0-canary.194

Sun, 01 Nov 2020 05:05:46 GMT

### Changes

- Update V8 and Hermes package versions (tudor.mihai@microsoft.com)

## 0.0.0-canary.193

Sat, 31 Oct 2020 05:06:50 GMT

### Changes

- Initialize UIManager turbomodule eagerly (30809111+acoates-ms@users.noreply.github.com)
- Integrate 10/5 Nightly RN Build (ngerlem@microsoft.com)

## 0.0.0-canary.192

Fri, 30 Oct 2020 05:07:51 GMT

### Changes

- Enable Hermes Bytecode Compilation and SourceMap Creation as Part of Build (ngerlem@microsoft.com)
- Update Template Metro Config to Enable Inline Requires By Default (ngerlem@microsoft.com)
- Integrate 9/17 Nightly RN Build (ngerlem@microsoft.com)

## 0.0.0-canary.191

Thu, 29 Oct 2020 05:05:49 GMT

### Changes

- Better error handling of Views inside Text components (30809111+acoates-ms@users.noreply.github.com)
- Allow Hermes to be used in C++ projects without modifying source code (ngerlem@microsoft.com)
- Integrate Additional RNTester Refactoring (9/2 Nightly RN Build) (ngerlem@microsoft.com)

## 0.0.0-canary.190

Wed, 28 Oct 2020 05:04:32 GMT

### Changes

- Implement backgroundColor for Text. (igklemen@microsoft.com)
- Move UIManager to JSI (30809111+acoates-ms@users.noreply.github.com)
- Followup from #6289 (30809111+acoates-ms@users.noreply.github.com)
- [Win32] Export createUIManagerModule that takes a uiQueue (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.189

Tue, 27 Oct 2020 05:04:48 GMT

### Changes

- Don't require elevation just to check dev dependencies (asklar@microsoft.com)

## 0.0.0-canary.188

Sat, 24 Oct 2020 05:07:36 GMT

### Changes

- fix tab ordering on ScrollViewer, TextInput, and Picker (kmelmon@microsoft.com)
- Integrate RNTester Redesign (8/26 Nightly Build) (ngerlem@microsoft.com)
- Fix failing unit tests (vmorozov@microsoft.com)
- Ensure that destruction of animation nodes happen on UI thread (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.187

Fri, 23 Oct 2020 05:04:37 GMT

### Changes

- Enable onFocus() and onBlur() callbacks on Pressable. Allow calling .focus() and .blur() on Pressable. (igklemen@microsoft.com)

## 0.0.0-canary.186

Thu, 22 Oct 2020 05:06:28 GMT

### Changes

- Fix ReactContext::EmitJSEvent arg passing (vmorozov@microsoft.com)
- raise change event when dimensions change (kmelmon@microsoft.com)
- Integrate 8/25 Nightly RN Build (ngerlem@microsoft.com)
- Move UIManager to NM2 infra (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.185

Wed, 21 Oct 2020 05:05:24 GMT

### Changes

- Fix Crash when Logbox shown on pre-19H1 (ngerlem@microsoft.com)
- Make native modules to use JS queue (vmorozov@microsoft.com)
- Drop Issue Requirement from Override Manifest Schema Validation (ngerlem@microsoft.com)

## 0.0.0-canary.184

Tue, 20 Oct 2020 05:03:56 GMT

### Changes

- Switch was generating spurious events which could result on two events (on/off) being sent before the first event was fully handled (gill.peacegood@axsy.com)
- Update Chakra JSI implementation (vmorozov@microsoft.com)
- Sync native module functions are wrapping the result in an array, which it shouldnt (30809111+acoates-ms@users.noreply.github.com)

## 0.0.0-canary.181

Sat, 10 Oct 2020 05:04:10 GMT

### Changes

- Fixed missing folly headers on publish (jthysell@microsoft.com)

## 0.0.0-canary.180

Fri, 09 Oct 2020 05:06:32 GMT

### Changes

- removed no longer used polyester controls (chiara.mooney@gmail.com)
- Change order of JavaScript tests to get failures earlier (dannyvv@microsoft.com)
- Integrate 8/20 Nightly RN Build (Extract RNTester) (ngerlem@microsoft.com)
- Update System.Private.Uri version for C# codegen for unittest (dannyvv@microsoft.com)
- Consolidate WebSocketModules (julio.rocha@microsoft.com)
- update folly version to fix folly bug 1454 (asklar@winse.microsoft.com)

## 0.0.0-canary.179

Tue, 06 Oct 2020 05:04:27 GMT

### Changes

- Remove ILegacyReactInstance, and react::uwp::IReactInstance (30809111+acoates-ms@users.noreply.github.com)
- Update System.Private.Uri version for C# codegen (dannyvv@microsoft.com)

## 0.0.0-canary.178

Sun, 04 Oct 2020 05:04:25 GMT

### Changes

- Remove the other TimingModule Assertion (ngerlem@microsoft.com)

## 0.0.0-canary.177

Sat, 03 Oct 2020 05:04:45 GMT

### Changes

- Fix native modules not being re-initialized on reload (tn0502@gmail.com)
- Integrate 8/19 Nightly RN Build (ngerlem@microsoft.com)
- Allow Default baseVersion in Override Manfests (ngerlem@microsoft.com)

## 0.0.0-canary.176

Fri, 02 Oct 2020 05:05:22 GMT

### Changes

- Expose getters for some instance settings on reactcontext (30809111+acoates-ms@users.noreply.github.com)
- Integrate 8/5 Nightly RN Build (ngerlem@microsoft.com)
- Image - fix pre-1903 crash (email not defined)
- Integrate 8/17 Nightly RN Build (ngerlem@microsoft.com)
- Use lessthrow_await_adapter in Desktop WebSocket resource (julio.rocha@microsoft.com)

## 0.0.0-canary.175

Thu, 01 Oct 2020 05:08:11 GMT

### Changes

- Integrate 7/29 Nightly Build (ngerlem@microsoft.com)
- Remove Microsoft user names from sourcecode (dannyvv@microsoft.com)
- ESLint Fixup (ngerlem@microsoft.com)

## 0.0.0-canary.174

Wed, 30 Sep 2020 05:06:49 GMT

### Changes

- Simplify react::uwp::IReactInstance (vmorozov@microsoft.com)
- Initial ABI-safe JSI implementation (vmorozov@microsoft.com)
- Add react-native-platform-override macOS Support (nick@nickgerleman.com)
- integrate RN 7/7 build (igklemen@microsoft.com)

## 0.0.0-canary.173

Tue, 29 Sep 2020 05:05:53 GMT

### Changes

- Remove Special UI When Debugger Attached (ngerlem@microsoft.com)
- Reduce Microsoft.ReactNative PCH By 155MB-260MB (ngerlem@microsoft.com)
- Remove TestMessageQueueThread. (julio.rocha@microsoft.com)
- Don't reload the ReactNativeHost multiple times (ryan.fowler@singlewire.com)

## 0.0.0-canary.172

Sat, 26 Sep 2020 05:04:21 GMT

### Changes

- Use WinRT HTTP module (julio.rocha@microsoft.com)
- resizing the xaml island should dismiss any flyouts in it (asklar@winse.microsoft.com)

## 0.0.0-canary.171

Fri, 25 Sep 2020 05:05:40 GMT

### Changes

- Supply UniversalApiContract for Platform.Version (ngerlem@microsoft.com)
- Build fixes from folly update (30809111+acoates-ms@users.noreply.github.com)
- Add -NoProfile to powershell invocations to ensure deterministic script execution where user profiles do not have the ability to break or change the build outputs (dannyvv@microsoft.com)
- Add -UseBasicParsing to all powershell Invoke-WebRequest calls to avoid dependency on IE (dannyvv@microsoft.com)

## 0.0.0-canary.169

Wed, 23 Sep 2020 05:04:55 GMT

### Changes

- Handle ReactPromise correctly (zihanc@microsoft.com)
- Remove LocationObserverModule (ngerlem@microsoft.com)

## 0.0.0-canary.168

Tue, 22 Sep 2020 04:46:10 GMT

### Changes

- Make Alert track its xamlroot's size changes (asklar@winse.microsoft.com)
- Run Non-UI-Thread Core Modules on the JS Thread (ngerlem@microsoft.com)
- Don't Elongate Frame-Based Timers (ngerlem@microsoft.com)
- Upgrade react-native Typings (ngerlem@microsoft.com)

## 0.0.0-canary.167

Mon, 21 Sep 2020 05:06:22 GMT

### Changes

- Fixup eslint config (ngerlem@microsoft.com)
- Remove Sporaddic Assert on Instance Reload from TimingModule (ngerlem@microsoft.com)

## 0.0.0-canary.166

Sun, 20 Sep 2020 05:05:06 GMT

### Changes

- use string_view in folly (asklar@winse.microsoft.com)

## 0.0.0-canary.165

Sat, 19 Sep 2020 05:05:08 GMT

### Changes

- Adding new native module template support to react-native-windows-init (jthysell@microsoft.com)

## 0.0.0-canary.164

Fri, 18 Sep 2020 05:05:24 GMT

### Changes

- Update Nuget packages (dannyvv@microsoft.com)
- Port REACT_MODULE() from react-native-windows to react-native-macos (2/4) (zihanc@microsoft.com)
- Fix rnw-dependencies for cases where the installer is installed but not VS itself (asklar@winse.microsoft.com)

## 0.0.0-canary.163

Thu, 17 Sep 2020 05:05:02 GMT

### Changes

- Enable Desktop binary WS messages (julio.rocha@microsoft.com)
- Re-enable RNTesterIntegrationTests::Logging (julio.rocha@microsoft.com)

## 0.0.0-canary.162

Wed, 16 Sep 2020 05:05:28 GMT

### Changes

- WinRTWebSocket: Drop concurrent_queue. (julio.rocha@microsoft.com)
- Update folly (asklar@winse.microsoft.com)
- Enable reload while editing of files in vnext/src (acoates-ms@noreply.github.com)

## 0.0.0-canary.161

Tue, 15 Sep 2020 05:05:15 GMT

### Changes

- Fix issue loading offline bundle after failing to load from packager (acoates-ms@noreply.github.com)
- Use x86 program files to locate UWP SDK (asklar@microsoft.com)
- Port REACT_MODULE() from react-native-windows to react-native-macos (1/4) (zihanc@microsoft.com)

## 0.0.0-canary.160

Mon, 14 Sep 2020 22:03:37 GMT

### Changes

- Reconcile package versions (ngerlem@microsoft.com)

## 0.0.0-canary.159

Sat, 12 Sep 2020 05:08:52 GMT

### Changes

- Integrate nightly 7/1 RN build (igklemen@microsoft.com)
- Increase WebSocketJSExecutor Retry Count (ngerlem@microsoft.com)
- Re-enable WebSocket SSL test (julio.rocha@microsoft.com)
- remove deprecated AppTheme code (email not defined)

## 0.0.0-canary.158

Thu, 10 Sep 2020 05:05:10 GMT

### Changes

- Fix Text borders not rendering. (igklemen@microsoft.com)
- Make Chrome optional in rnw-deps (asklar@winse.microsoft.com)
- Fix Closing a UWP Websocket (ngerlem@microsoft.com)

## 0.0.0-canary.157

Wed, 09 Sep 2020 05:06:35 GMT

### Changes

- Enable @typescript-eslint/no-floating-promises (ngerlem@microsoft.com)

## 0.0.0-canary.156

Sat, 05 Sep 2020 05:06:01 GMT

### Changes

- yellowbox AppTheme (email not defined)
- Update V8 and Hermes package versions (tudor.mihai@microsoft.com)

## 0.0.0-canary.155

Thu, 03 Sep 2020 05:05:02 GMT

### Changes

- Initial AccessibilityInfo implementation (acoates-ms@noreply.github.com)

## 0.0.0-canary.154

Wed, 02 Sep 2020 05:05:16 GMT

### Changes

- Keep Templates in react-native-windows Package (ngerlem@microsoft.com)
- Integrate 6-18 Nightly RN Build (ngerlem@microsoft.com)
- Integrate 6/25 Nightly RN Build (ngerlem@microsoft.com)

## 0.0.0-canary.153

Tue, 01 Sep 2020 05:05:10 GMT

### Changes

- Fix 5870: Dont check for inheritance, but do explicit type check (dannyvv@microsoft.com)

## 0.0.0-canary.152

Sat, 29 Aug 2020 05:06:29 GMT

### Changes

- Add Desktop ARM64 support (julio.rocha@microsoft.com)
- Fix fast refresh (acoates-ms@noreply.github.com)
- Remove ShadowNodes left in UIManager dtor (email not defined)

## 0.0.0-canary.151

Fri, 28 Aug 2020 05:06:54 GMT

### Changes

- Launch application for all ActivationKinds (ryan.fowler@singlewire.com)
- Fixed templates so C++ apps can consume C# native modules (jthysell@microsoft.com)
- Add verification to ensure nuget and npm version match. (dannyvv@microsoft.com)

## 0.0.0-canary.150

Thu, 27 Aug 2020 05:05:29 GMT

### Changes

- Remove acceptsKeyboardFocus (for real this time) (ngerlem@microsoft.com)
- Harden ReactInstanceWin::NativeUIManager to return null when instance is being torn down (acoates-ms@noreply.github.com)

## 0.0.0-canary.149

Wed, 26 Aug 2020 05:07:06 GMT

### Changes

- Fix C# interop serialization for JsValueObject (dannyvv@microsoft.com)
- Add API to turn off 3D perspective to enable controls that don't work in 3D (asklar@winse.microsoft.com)
- Fix bugs from acceptsKeyboardFocus to focusable deprecation (ngerlem@microsoft.com)

## 0.0.0-canary.147

Mon, 24 Aug 2020 05:04:58 GMT

### Changes

- Ensure install of VS desktop/C++ workload (asklar@winse.microsoft.com)

## 0.0.0-canary.146

Sat, 22 Aug 2020 05:07:27 GMT

### Changes

- Remove dead mousemove code (ngerlem@microsoft.com)
- Integrate 6/11 Nightly Build (ngerlem@microsoft.com)

## 0.0.0-canary.145

Fri, 21 Aug 2020 05:04:58 GMT

### Changes

- Integrate 6/4 Nightly RN Build (ngerlem@microsoft.com)
- Upgrade to OpenSSL 1.0.2p.5 (julio.rocha@microsoft.com)
- Revert "Use explicit calling convention for IWebSocketResource::Make (#5778)" (asklar@winse.microsoft.com)
- Integrate 5/28 Nightly RN Build (ngerlem@microsoft.com)

## 0.0.0-canary.144

Thu, 20 Aug 2020 05:05:23 GMT

### Changes

- Move DevMenu to use XAML markup file (asklar@winse.microsoft.com)
- Integrate 5/16 Nightly RN Build (ngerlem@microsoft.com)
- Export IWebSocketResource::Make as __cdecl (julio.rocha@microsoft.com)

## 0.0.0-canary.143

Wed, 19 Aug 2020 05:04:41 GMT

### Changes

- Update nuspec copyright header to use xml entity as some of the powershell processing we do messed up the encoding (dannyvv@microsoft.com)
- Update V8 package version (tudor.mihai@microsoft.com)

## 0.0.0-canary.142

Tue, 18 Aug 2020 05:06:49 GMT

### Changes

- fix instability in VisitAllPages test (kmelmon@microsoft.com)

## 0.0.0-canary.141

Sat, 15 Aug 2020 05:05:18 GMT

### Changes

- Bump V8 package version (tudor.mihai@microsoft.com)
- remove textbox for tooltips in hyperlinks as that can mess up word-wrapping (asklar@microsoft.com)
- Restore Previous Behavior Allowing onMouseEnter and onMouseLeave on Touchables (ngerlem@microsoft.com)
- Integrate 5/4 nightly build. (igklemen@microsoft.com)

## 0.0.0-canary.140

Fri, 14 Aug 2020 05:05:34 GMT

### Changes

- Integrate 4/29 Nightly Build (ngerlem@microsoft.com)
- Print out Wininet error strings (asklar@microsoft.com)
- Remove reinterpret_cast in DevSupportManager (asklar@winse.microsoft.com)
- Fix crash in ViewViewManager (asklar@winse.microsoft.com)
- Fix teardown crash in WebSocketJSExecutor (asklar@microsoft.com)

## 0.0.0-canary.139

Thu, 13 Aug 2020 05:07:00 GMT

### Changes

- Fix Errant "Nested elements in TextInput are currently unsupported on Windows" Yellowbox Warnings (ngerlem@microsoft.com)
- Add licene metadata to nuget package for nuget.org compliance (dannyvv@microsoft.com)
- Use thread compositor in ReactImage (asklar@microsoft.com)

## 0.0.0-canary.138

Wed, 12 Aug 2020 05:05:16 GMT

### Changes

- Expose instance life cycle events (email not defined)
- Implement textTransform (asklar@microsoft.com)
- Integrate 4/22 Nightly Build (ngerlem@microsoft.com)
- Remove compiler flags disabling FH4 (ngerlem@microsoft.com)

## 0.0.0-canary.137

Tue, 11 Aug 2020 07:36:05 GMT

### Changes

- Add Get/SetRuntimeOptionInt. (julio.rocha@microsoft.com)
- Update ChakraCore to 1.11.20 (jthysell@microsoft.com)
- Make C# CodeGen the default (dannyvv@microsoft.com)
- Keep dependencies in sync with react-native (ngerlem@microsoft.com)
- add transparent background to fix hit-testing issue (kmelmon@microsoft.com)
- change to member as static DOs aren't safe in multi window apps (kmelmon@microsoft.com)
- Fix label of RedBox reload button (email not defined)
- Disable Hermes by default (tudor.mihai@microsoft.com)

## 0.0.0-canary.136

Thu, 06 Aug 2020 05:05:16 GMT

### Changes

- Split IViewManager into core and ui-dependent parts to remove dependency on XAML from Core projects (asklar@microsoft.com)

## 0.0.0-canary.135

Wed, 05 Aug 2020 05:05:11 GMT

### Changes

- Use string object for tooltips instead of textblocks since that breaks wordwrap etc (asklar@microsoft.com)
- Handle MessageWebSocket constructor exceptions (julio.rocha@microsoft.com)
- Fix Crash Using accessibilityValue Without Web Debugging (ngerlem@microsoft.com)
- Add option to devmenu to configure bundler (email not defined)

## 0.0.0-canary.134

Fri, 31 Jul 2020 05:05:10 GMT

### Changes

- WinUI 3 islands support (asklar@microsoft.com)

## 0.0.0-canary.133

Thu, 30 Jul 2020 05:04:47 GMT

### Changes

- Share packager connection between instances to same packager (email not defined)

## 0.0.0-canary.132

Wed, 29 Jul 2020 05:04:59 GMT

### Changes

- Update codegen targets for source mode to use property instead of items (dannyvv@microsoft.com)

## 0.0.0-canary.131

Tue, 28 Jul 2020 05:06:13 GMT

### Changes

- Separate local-cli into its own package (ngerlem@microsoft.com)
- Clang tidy, wave 2 (asklar@microsoft.com)
- Deploy apps in CI because we want to ensure we are catching cli deployment issues (asklar@microsoft.com)

## 0.0.0-canary.130

Sun, 26 Jul 2020 05:06:58 GMT

### Changes

- Integrate Up To The Base of React Native 0.63 (ngerlem@microsoft.com)

## 0.0.0-canary.129

Sat, 25 Jul 2020 05:04:34 GMT

### Changes

- clang tidy, wave 1 (asklar@microsoft.com)

## 0.0.0-canary.128

Fri, 24 Jul 2020 05:05:51 GMT

### Changes

- Stop placing Microsoft.ReactNative.Cxx in the Microsoft.ReactNative nuget package (dannyvv@microsoft.com)
- Update V8 package version (tudorm@microsoft.com)

## 0.0.0-canary.127

Thu, 23 Jul 2020 05:04:42 GMT

### Changes

- move legacy tests to end of list (kmelmon@microsoft.com)

## 0.0.0-canary.126

Wed, 22 Jul 2020 05:04:42 GMT

### Changes

- move e2etest pages into rntester (kmelmon@microsoft.com)
- Implement Image tintColor style prop (email not defined)
- move to winui3 preview 2 (asklar@microsoft.com)
- Use compositor in TLS (asklar@microsoft.com)

## 0.0.0-canary.125

Tue, 21 Jul 2020 05:05:04 GMT

### Changes

- Remove ReactWindows-Universal.sln and update publish.yml to use Microsoft.React-native.sln (dannyvv@microsoft.com)
- Display expected answers and default one (sam@elborai.me)
- Update e2e-testing.md (dannyvv@microsoft.com)
- Add windows adk to machine setup script (for build lab) (dannyvv@microsoft.com)

## 0.0.0-canary.124

Sat, 18 Jul 2020 05:04:20 GMT

### Changes

- Fix layout deploy (asklar@microsoft.com)
- Enabeling SourceLink support. (dannyvv@microsoft.com)
- Add fix for msbuild long paths in fixup script (dannyvv@microsoft.com)

## 0.0.0-canary.123

Fri, 17 Jul 2020 05:06:31 GMT

### Changes

- Codesign Microsoft.ReactNative binaries and nuget package (disabled) (jthysell@microsoft.com)

## 0.0.0-canary.122

Thu, 16 Jul 2020 05:04:45 GMT

### Changes

- Implement Image blurRadius (email not defined)
- Add support for `Task` and `Task<T>` async methods for C# native modules. (dannyvv@microsoft.com)
- Add debugging output for image load failures (asklar@microsoft.com)
- Have Desktop int. tests consume DLL. (julio.rocha@microsoft.com)

## 0.0.0-canary.121

Wed, 15 Jul 2020 05:04:55 GMT

### Changes

- Move some templates to shared location. (dannyvv@microsoft.com)

## 0.0.0-canary.120

Tue, 14 Jul 2020 05:05:25 GMT

### Changes

- don't error out on errors from installing dependent framework packages (asklar@microsoft.com)
- Start using xamlroot's compositor when available for islands to work. This enables most of playground win32 for rnw-on-winui3 for a pre-preview 2 build (asklar@microsoft.com)

## 0.0.0-canary.119

Sun, 12 Jul 2020 05:05:04 GMT

### Changes

- Move index file to flow (acoates@microsoft.com)

## 0.0.0-canary.118

Sat, 11 Jul 2020 05:09:38 GMT

### Changes

- Move contents of ReactDirectories.props to Directory.build.props (ngerlem@microsoft.com)
- Define Set/Get FeatureGate (julio.rocha@microsoft.com)
- Create nuget package for Microsoft.ReacNative.Cxx (dannyvv@microsoft.com)
- [Image] Remove resizemode assert (email not defined)
- Automatically Pull In New Files from RNTester and IntegrationTests (ngerlem@microsoft.com)

## 0.0.0-canary.117

Fri, 10 Jul 2020 05:06:06 GMT

### Changes

- Make IWebSocketResource methods noexcept. (julio.rocha@microsoft.com)
- run-windows cannot find built app with default init app (acoates@microsoft.com)
- Create nuget package for Managed CodeGen (dannyvv@microsoft.com)

## 0.0.0-canary.116

Wed, 08 Jul 2020 05:04:59 GMT

### Changes

- Dont try to parseJson unless redbox error starts with { (acoates@microsoft.com)
- Deploy dependencies when registering from layout (asklar@microsoft.com)

## 0.0.0-canary.115

Wed, 08 Jul 2020 01:27:37 GMT

### Changes

- Add a bunch of deps we are using but not declaring (acoates@microsoft.com)
- Fix #4809: Remove the /flow folder from the shipping npm package (dannyvv@microsoft.com)
- Rever to new experimentalNuGetDependency Naming (ngerlem@microsoft.com)

## 0.0.0-canary.114

Tue, 07 Jul 2020 05:05:23 GMT

### Changes

- Enable experimental usage of Microsoft.ReactNative.Managed as a nuget package (dannyvv@microsoft.com)

## 0.0.0-canary.113

Mon, 06 Jul 2020 23:11:46 GMT

### Changes

- Add Support for Binary Overrides to react-native-platform-override (ngerlem@microsoft.com)
- Create a Programmatic API for react-native-platform-override (ngerlem@microsoft.com)

## 0.0.0-canary.112

Fri, 03 Jul 2020 05:05:03 GMT

### Changes

- Enforce null/undefined safety for the CLI (ngerlem@microsoft.com)
- Fix #4810: Remove the /vnext/etc/react-native-windows.api.md file from the shipping npm package (dannyvv@microsoft.com)
- Remove github actions workflow for CI and publish (dannyvv@microsoft.com)
- Include "nuget.exe" as Package Dependency of react-native-windows (ngerlem@microsoft.com)
- Replace Custom Generator Prompt With Inquirer (ngerlem@microsoft.com)
- Cleanup VS Installation Related CLI code (ngerlem@microsoft.com)
- add guard to ensure only one version of XAML is loaded (asklar@microsoft.com)

## 0.0.0-canary.111

Thu, 02 Jul 2020 05:05:06 GMT

### Changes

- Migrate 'AppState' to turbo module (zihanc@microsoft.com)
- Migrate 'DeviceInfo' to turbo module (zihanc@microsoft.com)
- Migrate 'I18nManager' to turbo module (zihanc@microsoft.com)

## 0.0.0-canary.110

Wed, 01 Jul 2020 05:06:19 GMT

### Changes

- Fix compile warnings (dannyvv@microsoft.com)
- Remove delayload dependencies on some winrt apisets, to reduce warning count (dannyvv@microsoft.com)
- Migrate 'DevSettings' to turbo module (zihanc@microsoft.com)
- Migrate 'LogBox' to turbo module (zihanc@microsoft.com)
- Implement REACT_CONSTANT as getConstants sync method for turbo module (zihanc@microsoft.com)
- Fix a few more casing typos (dannyvv@microsoft.com)
- Share eslint and Typescript configs across packages (ngerlem@microsoft.com)
- Migrate the local-cli to TypeScript (ngerlem@microsoft.com)
- Migrate "Alert" to turbo module (zihanc@microsoft.com)

## 0.0.0-canary.109

Tue, 30 Jun 2020 05:06:03 GMT

### Changes

- Call AppPolicyGetWindowingModel dynamically since it's WACK-banned (asklar@microsoft.com)

## 0.0.0-canary.108

Mon, 29 Jun 2020 05:04:57 GMT

### Changes

- Removed references to ReactWindowsCore (julio.rocha@microsoft.com)

## 0.0.0-canary.107

Sun, 28 Jun 2020 05:04:51 GMT

### Changes

- Fix casing typos in NuGet and MSBuild (dannyvv@microsoft.com)
- Remove Include/ReactUWP files (vmorozov@microsoft.com)
- Fix build errors for codegen unittest project when building in VS2019 (dannyvv@microsoft.com)

## 0.0.0-canary.106

Sat, 27 Jun 2020 03:52:38 GMT

### Changes

- Add Enterprise vs2019 support to rnw-dependencies (dannyvv@microsoft.com)

## 0.0.0-canary.104

Fri, 26 Jun 2020 23:59:27 GMT

### Changes

- Upgrade React Native to 3/22 Nightly Build (ngerlem@microsoft.com)

## 0.0.0-canary.103

Fri, 26 Jun 2020 20:17:03 GMT

### Changes

- Add a null check on reload callback (acoates@microsoft.com)
- Unify storage for sourceBundleHost/Port and debugHost (acoates@microsoft.com)
- Remove ReactUWP project folder (vmorozov@microsoft.com)
- Fix empty host getting passed to HMR client when SourceBundleHost not specified (acoates@microsoft.com)

## 0.0.0-canary.102

Thu, 25 Jun 2020 14:32:50 GMT

### Changes

- WinUI3 Preview 1 (asklar@microsoft.com)

## 0.0.0-canary.101

Thu, 25 Jun 2020 00:07:54 GMT

### Changes

- Use Deterministic NuGet Binary (ngerlem@microsoft.com)

## 0.0.0-canary.100

Wed, 24 Jun 2020 00:07:20 GMT

### Changes

- Fix warnings of signed/unsigned comparrison mismatches on x86 builds (dannyvv@microsoft.com)
- update csproj to use versions from winui.props (asklar@microsoft.com)
- Fix JSValueReaderGenerator runtime error for read-only properties (vmorozov@microsoft.com)

## 0.0.0-canary.99

Tue, 23 Jun 2020 00:05:47 GMT

### Changes

- start moving away from config and use a sentinel file instead (asklar@microsoft.com)

## 0.0.0-canary.98

Sat, 20 Jun 2020 00:05:18 GMT

### Changes

- Auto-linking for native modules (source-based) (jthysell@microsoft.com)
- Implement AccessibilityValue from RN 62 (igklemen@microsoft.com)
- Complete BundleUrl should be provided to JSExecutor when using fastrefresh without remote debugging (acoates@microsoft.com)
- turbo modules should be replacable (zihanc@microsoft.com)

## 0.0.0-canary.97

Fri, 19 Jun 2020 00:07:58 GMT

### Changes

- Move the addition of folly.natvis to ReactWin32.nuspec (warleu@microsoft.com)
- Fix building vcxproj files outside of solution (dannyvv@microsoft.com)

## 0.0.0-canary.96

Thu, 18 Jun 2020 00:07:44 GMT

### Changes

- Create Scripts for the Release Process (ngerlem@microsoft.com)
- Run NativeModules 2.0 in JS thread (vmorozov@microsoft.com)
- Update C++/WinRT to version 2.0.200615.7 (vmorozov@microsoft.com)
- version agnostic msbuild log viewer (asklar@microsoft.com)

## 0.0.0-canary.95

Wed, 17 Jun 2020 00:05:39 GMT

### Changes

- Unify DevSupportManager and WebSocketJSExecutor (acoates@microsoft.com)
- Rename "master" packages to "canary" (ngerlem@microsoft.com)
- Don't lint target folder and don't flow check node_modules packages (dannyvv@microsoft.com)

## 0.0.0-master.94

Tue, 16 Jun 2020 00:05:48 GMT

### Changes

-  Upgrade to boost 1.72.0. (julio.rocha@microsoft.com)
- Prevent Switches from Accidentally Becoming Disabled (ngerlem@microsoft.com)
- use default brush for border (kmelmon@microsoft.com)

## 0.0.0-master.93

Sat, 13 Jun 2020 00:09:11 GMT

### Changes

- Implement logbox (acoates@microsoft.com)
- Add Microsoft.ReactNative.Cxx to the nugets. (acoates@microsoft.com)
- Fix file lock issue wiht msbuild /bl flag and the metro bundler (dannyvv@microsoft.com)

## 0.0.0-master.92

Fri, 12 Jun 2020 00:33:44 GMT

### Changes

- Fix support for `--namespace` on react-native-windows init for cpp (dannyvv@microsoft.com)

## 0.0.0-master.91

Thu, 11 Jun 2020 00:05:14 GMT

### Changes

- Add support for redbox's on xamlislands (acoates@microsoft.com)
- Manually set Lib and Include paths for Hermes (julio.rocha@microsoft.com)
- More rnw-dependencies improvements (asklar@microsoft.com)

## 0.0.0-master.90

Wed, 10 Jun 2020 00:05:10 GMT

### Changes

- implement --proxy in CLI (igklemen@microsoft.com)
- Don't crash when using animations in RS3-RS4, just no-op (asklar@microsoft.com)
- Add support for Alert module with Xaml Islands (acoates@microsoft.com)
- fix onPress for nested Text (igklemen@microsoft.com)
- translate PS exception into error code (asklar@microsoft.com)

## 0.0.0-master.89

Tue, 09 Jun 2020 00:06:03 GMT

### Changes

- Use yoga config to align with ios/android (acoates@microsoft.com)

## 0.0.0-master.88

Mon, 08 Jun 2020 00:05:53 GMT

### Changes

- Add Integration and Component tests to CI (vmorozov@microsoft.com)

## 0.0.0-master.87

Sun, 07 Jun 2020 00:05:23 GMT

### Changes

- Remove SharedProject (dannyvv@microsoft.com)
- Update template gen to use mustache (dannyvv@microsoft.com)
- Install MSBuild log viewer (asklar@microsoft.com)
- DevMenu should only show up when DeveloperSupport is on (acoates@microsoft.com)
- Remove legacy ReactInstanceSettings struct (vmorozov@microsoft.com)

## 0.0.0-master.86

Sat, 06 Jun 2020 00:05:20 GMT

### Changes

- Expose turbo module registry API (zihanc@microsoft.com)
- Ensure Image.windows.js is an exact copy of Image.ios.js (ngerlem@microsoft.com)

## 0.0.0-master.85

Fri, 05 Jun 2020 00:06:16 GMT

### Changes

- Adding compile time Code generation for Managed React Native modules for Windows (dannyvv@microsoft.com)
- Move devmenu out of RootControl, implement more of DevSettings (acoates@microsoft.com)
- Fix SampleApp run-windows with deploy (dannyvv@microsoft.com)

## 0.0.0-master.84

Thu, 04 Jun 2020 00:05:05 GMT

### Changes

- Fix ReloadInstance crash caused by unloaded instance (vmorozov@microsoft.com)
- Re-enable RNTester integration tests. (julio.rocha@microsoft.com)

## 0.0.0-master.83

Wed, 03 Jun 2020 00:05:25 GMT

### Changes

- Deprecate acceptsKeyboardFocus (kaigu@microsoft.com)
- Remove react-native-community/cli dependency from template (acoates@microsoft.com)
- Code Cleanup: Some easy lint fixes (dannyvv@microsoft.com)
- Allow paremeterization of buildLogDirectory for msbuild task when using run-windows (dannyvv@microsoft.com)
- Minor autolinking template update prep (jthysell@microsoft.com)

## 0.0.0-master.82

Tue, 02 Jun 2020 00:07:29 GMT

### Changes

- Enable ReactNativeHost integration test (vmorozov@microsoft.com)

## 0.0.0-master.81

Mon, 01 Jun 2020 00:05:31 GMT

### Changes

- Update projects to use shared props/targets (dannyvv@microsoft.com)

## 0.0.0-master.80

Sun, 31 May 2020 00:05:21 GMT

### Changes

- blocklist all ProjectImports.zip (asklar@microsoft.com)
- docs CI (asklar@microsoft.com)

## 0.0.0-master.79

Sat, 30 May 2020 00:04:58 GMT

### Changes

- Remove references to ReactWindowsCore projects (julio.rocha@microsoft.com)
- Add XamlUIService with ElementFromReactTag (acoates@microsoft.com)
- Fixes CLI C# app not deploying (jthysell@microsoft.com)

## 0.0.0-master.78

Fri, 29 May 2020 00:09:08 GMT

### Changes

- Remove unused ABI definitions (vmorozov@microsoft.com)
- Update shared props to have csc emit absolute paths on errors and warnings (dannyvv@microsoft.com)
- add support for long paths to rnw-dependencies.ps1 (asklar@microsoft.com)

## 0.0.0-master.77

Thu, 28 May 2020 00:05:30 GMT

### Changes

- set up react application to use an app's reactrootview (asklar@microsoft.com)

## 0.0.0-master.76

Wed, 27 May 2020 00:05:42 GMT

### Changes

- Allow developers to independently set hostname and port. (12337821+nasadigital@users.noreply.github.com)
- Move I18nManager to spec based native module (acoates@microsoft.com)
- Add UIDispatcher property to ReactInstanceSettings and IReactContext (vmorozov@microsoft.com)

## 0.0.0-master.74

Sat, 23 May 2020 00:04:45 GMT

### Changes

- Implemented support for native module std::weak_ptr (vmorozov@microsoft.com)
- Fix deploy issue causing 2nd+ builds to break due to bug in appxrecipe which gets imported (asklar@microsoft.com)
- Drop LazySupportManager (julio.rocha@microsoft.com)
- Fix ReactInstance error state to avoid crashes (vmorozov@microsoft.com)
- Move DeviceInfo and AppState to new native module impl (acoates@microsoft.com)

## 0.0.0-master.73

Fri, 22 May 2020 00:05:31 GMT

### Changes

- Work around regression in app packaging in VS 16.5-16.6 (asklar@microsoft.com)
- Do not emit click events for buttons other than left. (igklemen@microsoft.com)
- Fixed Microsoft.ReactNative build in VS 16.6.0 (vmorozov@microsoft.com)
- fix for animation bug (kmelmon@microsoft.com)
- dont overwrite msbuild log when deploying (asklar@microsoft.com)
- Fix spacing and extra dot in copyright of the property sheets (dannyvv@microsoft.com)
- Standardize version of Microsoft.NETCore.UniversalWindowsPlatform to 6.2.9 (dannyvv@microsoft.com)
- Remove unneeded reference form Microsoft.ReactNative.Managed (dannyvv@microsoft.com)

## 0.0.0-master.72

Thu, 21 May 2020 00:04:53 GMT

### Changes

- deploy from layout (asklar@microsoft.com)
- ReactNotificationService to allow communications between native modules (vmorozov@microsoft.com)

## 0.0.0-master.71

Wed, 20 May 2020 00:04:49 GMT

### Changes

- Implement Keybpoarding/Gamepad Activation for Pressability (ngerlem@microsoft.com)
- Reduce need for custom metro configs (acoates@microsoft.com)
- Update the react-native-windows-init template to use the managed library the default (instead of the shared csproj file). (dannyvv@microsoft.com)

## 0.0.0-master.70

Tue, 19 May 2020 00:05:07 GMT

### Changes

- Fixes for bundle loading and back handler crash using xaml islands (acoates@microsoft.com)
- Remove legacy ReactUWP (acoates@microsoft.com)
- Support 0..n args in native module callbacks (vmorozov@microsoft.com)
- Adapt ViewWin32, etc to "accessibilityState" (ngerlem@microsoft.com)

## 0.0.0-master.69

Sun, 17 May 2020 00:04:22 GMT

### Changes

- ReactNonAbiValue for IReactPropertyBag non-ABI values (vmorozov@microsoft.com)
- Prevent hard crash on invalid jsx (button inside text e.g.) (asklar@microsoft.com)
- Fixed ReactContext CallJSFunction and EmitJSEvent (vmorozov@microsoft.com)

## 0.0.0-master.68

Sat, 16 May 2020 00:04:28 GMT

### Changes

- some projects have target instead of bin folders (asklar@microsoft.com)
- .\JustMyXaml.ps1 (asklar@microsoft.com)

## 0.0.0-master.67

Fri, 15 May 2020 00:04:44 GMT

### Changes

- winui3 option for app project template (asklar@microsoft.com)
- Reduce PCH Sizes (ngerlem@microsoft.com)
- Remove unused lifecycle events in ReactNativeHost (kaigu@microsoft.com)
- Move pch files into a Pch subfolder. (vmorozov@microsoft.com)
- exact match of WinAppDriver required (asklar@microsoft.com)

## 0.0.0-master.66

Thu, 14 May 2020 00:04:37 GMT

### Changes

- add rnw-dependencies.ps1 (asklar@microsoft.com)
- Use DispatcherQueue instead of CoreDispatcher for Mso::DispatchQueue (vmorozov@microsoft.com)
- Allow storing non-WinRT types in ReactPropertyBag (vmorozov@microsoft.com)
- revert dfc57fcf2504f57baab20f550b36a618eaa99e56 (kmelmon@microsoft.com)
- don't exit the powershell session and pause for keyboard input if interactive (asklar@microsoft.com)

## 0.0.0-master.65

Wed, 13 May 2020 00:04:21 GMT

### Changes

- add ReactNativeHost to Win32 C++/WinRT ABI (aeulitz@microsoft.com)
- Fixed ReactContext copy/move semantic (vmorozov@microsoft.com)
- Use spec file for DevSettings NativeModule (acoates@microsoft.com)

## 0.0.0-master.64

Tue, 12 May 2020 00:04:39 GMT

### Changes

- Fire onLoad event when a bitmap image is opeed (lamdoan@microsoft.com)
- Expose ability for apps to provide their own RedBox implementation (acoates@microsoft.com)

## 0.0.0-master.63

Sun, 10 May 2020 00:05:02 GMT

### Changes

- Reenable V8 for desktop projects (tudorm@microsoft.com)

## 0.0.0-master.62

Sat, 09 May 2020 00:04:42 GMT

### Changes

- Autolinking (jthysell@microsoft.com)
- Implemented PropertyBag for ReactContext and ReactInstanceSettings (vmorozov@microsoft.com)
- Align local metro config with future CLI changes (acoates@microsoft.com)
- separate desktop from uwp ReactWindowsCore since desktop uses V8 (asklar@microsoft.com)
- Set C# langversion of templates back to 7.3 from 8.0 (dannyvv@microsoft.com)
- Correct binary message tagging (julio.rocha@microsoft.com)
- Added Microsoft.ReactNative.IntegrationTests project to Microsoft.ReactNative.sln (vmorozov@microsoft.com)

## 0.0.0-master.61

Fri, 08 May 2020 00:05:16 GMT

### Changes

- Promote awaitable DispatchQueue callback to member field (julio.rocha@microsoft.com)
- Upgrade the shared managed project to a proper csharp library. (dannyvv@microsoft.com)
- Ensure InitializeCore is run before app code (acoates@microsoft.com)

## 0.0.0-master.60

Thu, 07 May 2020 00:05:07 GMT

### Changes

- Don't delete nuget.exe if using locally-installed (e.g. chocolatey) (asklar@microsoft.com)
- Only bundle when not running Intellisense builds (asklar@microsoft.com)
- Disable CxxFrameHandler4 (ngerlem@microsoft.com)
- Switch package layout to use `files` in `package.json` rather than `.npmignore` (dannyvv@microsoft.com)

## 0.0.0-master.59

Wed, 06 May 2020 00:05:03 GMT

### Changes

- WinUI 3 Alpha support in RNW (asklar@microsoft.com)
- Treat yes the same as y in template overwrite prompt (acoates@microsoft.com)

## 0.0.0-master.58

Tue, 05 May 2020 00:04:31 GMT

### Changes

- Make generated msbuild project compile in parralel (/m) (dannyvv@microsoft.com)
- fix appPackage path (kaigu@microsoft.com)

## 0.0.0-master.57

Sun, 03 May 2020 00:04:42 GMT

### Changes

- Implement WinRTWebSocketResource unit tests (julio.rocha@microsoft.com)

## 0.0.0-master.56

Sat, 02 May 2020 00:05:12 GMT

### Changes

- - Change MouseEnter/MouseLeave behavior to match web behavior - Improve performance of frequently-called mouse move handler (aschultz@microsoft.com)
- Delay load ChakraCore.dll (tudorm@microsoft.com)

## 0.0.0-master.55

Fri, 01 May 2020 00:04:15 GMT

### Changes

- Removed the ref count work around from classes derived from ReactApplications (vmorozov@microsoft.com)
- Minor cleanup: Remove unused namespace from C# files (dannyvv@microsoft.com)

## 0.0.0-master.54

Thu, 30 Apr 2020 18:40:40 GMT

### Changes

- Expose YellowBox functionality to native code (asklar@microsoft.com)
- .net projects need more work to build a package layout (asklar@microsoft.com)
- Package Fixes (ngerlem@microsoft.com)

## 0.0.0-master.53

Thu, 30 Apr 2020 00:04:27 GMT

### Changes

- auto-detect RTL and push into root view (kmelmon@microsoft.com)
- Refactor TestHook out of ViewManagerBase and special case layout properties (asklar@microsoft.com)
- Expose Debug macro for hresult_error. Start catching these... (asklar@microsoft.com)
- Try uninstalling without elevation in case since it is not needed for layout installs (debug) (asklar@microsoft.com)

## 0.0.0-master.52

Wed, 29 Apr 2020 00:04:54 GMT

### Changes

- Start forking namespace and includes for WUX->MUX move (asklar@microsoft.com)
- Update react version (kaigu@microsoft.com)
- Exclude unittests and proposals from being published in the npm package (dannyvv@microsoft.com)

## 0.0.0-master.51

Tue, 28 Apr 2020 00:04:13 GMT

### Changes

- Added C# ReactContext for Module Initialize method (vmorozov@microsoft.com)
- Use readme file from root of repo for react-native-windows (acoates@microsoft.com)

## 0.0.0-master.50

Mon, 27 Apr 2020 00:04:59 GMT

### Changes

- Added C++ ReactContext for Module Initialize method (vmorozov@microsoft.com)

## 0.0.0-master.49

Sun, 26 Apr 2020 00:04:59 GMT

### Changes

- Use separate brush for text control border (kaigu@microsoft.com)
- Fix typo causing activity indicators to be sad and colorless (asklar@microsoft.com)
- Disable copying V8 dll to target output; we need a clearer way to distinguish uwp vs. win32 in the build system but this will do for now to unblock #4475 (tudorm@microsoft.com)

## 0.0.0-master.48

Sat, 25 Apr 2020 00:05:26 GMT

### Changes

- Better error reporting and elevating if necessary in CLI (asklar@microsoft.com)
- Detect when we have more than one SLN as it may not be obvious to the user. Add --sln option to CLI. (asklar@microsoft.com)
- Install from layout in Debug builds (asklar@microsoft.com)

## 0.0.0-master.47

Fri, 24 Apr 2020 00:04:41 GMT

### Changes

- Pass XamlView's through ReactUwp View Managers by Const Ref (ngerlem@microsoft.com)
- fix RTL (kmelmon@microsoft.com)
- Use spec file for clipboard module (acoates@microsoft.com)
- Fix Missing Include in DevSupportManagerUwp (ngerlem@microsoft.com)
- Fixed .Net Native crash for custom struct deserialization (vmorozov@microsoft.com)

## 0.0.0-master.46

Thu, 23 Apr 2020 00:04:37 GMT

### Changes

- Hook up to packager websocket to allow 'r' to reload instance (acoates@microsoft.com)
- Handle syntax errors in RedBox (asklar@microsoft.com)
- Publish ship and debug bits in the nuget (acoates@microsoft.com)
- Implement String ViewManager Command IDs (ngerlem@microsoft.com)

## 0.0.0-master.45

Wed, 22 Apr 2020 00:04:29 GMT

### Changes

- Make default template build non-dev bundle when not using debug configuration (acoates@microsoft.com)
- Implemented C++ TurboModule compile time spec validation (vmorozov@microsoft.com)
- Fix devtools connection to match RN0.62 (acoates@microsoft.com)

## 0.0.0-master.44

Sun, 19 Apr 2020 00:04:29 GMT

### Changes

- fix include paths (kmelmon@microsoft.com)

## 0.0.0-master.43

Sat, 18 Apr 2020 00:04:34 GMT

### Changes

- Allow enabling of direct debugging through the CLI. (12337821+nasadigital@users.noreply.github.com)
- Implelent Shared StatusBarManagerModule and Do Module Cleanup (ngerlem@microsoft.com)
- Implement AppearanceModule (ngerlem@microsoft.com)
- Add support for React Native BackHandler API (jahiggin@microsoft.com)
- remove AccessibilityStates (kmelmon@microsoft.com)
- Fix issue with yoga layout in x64 release (acoates@microsoft.com)

## 0.0.0-master.42

Fri, 17 Apr 2020 00:04:27 GMT

### Changes

- run_wdio.js will run the tests but also set the exit code to zero/non-zero on success/failure respectively. This is important to break the CI/PR build on test failures, which we weren't doing until now. (asklar@winse.microsoft.com)
- Add msbuild.ProjectImports.zip to default blocklist to avoid metro error on run-windows (acoates@microsoft.com)
- implement accessibilityState (kmelmon@microsoft.com)

## 0.0.0-master.41

Wed, 15 Apr 2020 23:02:16 GMT

### Changes

- Fix PickerWindows (and DatePickerExample Page) (ngerlem@microsoft.com)

## 0.0.0-master.40

Wed, 15 Apr 2020 22:26:36 GMT

### Changes

- Use a custom resolver wrapper to allow metro to run for multiple platforms at once (acoates@microsoft.com)

## 0.0.0-master.39

Wed, 15 Apr 2020 19:18:34 GMT

### Changes

- Rename DeveloperSettings.SourceBundlePath -> SourceBundleName (rezha@microsoft.com)

## 0.0.0-master.38

Wed, 15 Apr 2020 07:53:39 GMT

### Changes

- fix bug where not specifying height on TextInput causes 0 height (kmelmon@microsoft.com)

## 0.0.0-master.37

Tue, 14 Apr 2020 19:34:42 GMT

### Changes

- [generator] Use `npx` for consistency (eloy.de.enige@gmail.com)

## 0.0.0-master.36

Tue, 14 Apr 2020 18:14:12 GMT

### Changes

- Elevate to install app certificate if necessary (asklar@microsoft.com)

## 0.0.0-master.35

Tue, 14 Apr 2020 14:59:17 GMT

### Changes

- Upgrade to React Native 0.62 (ngerlem@microsoft.com)

## 0.0.0-master.34

Tue, 14 Apr 2020 02:46:30 GMT

### Changes

- add missing headers to proj file (kmelmon@microsoft.com)

## 0.0.0-master.33

Mon, 13 Apr 2020 18:45:40 GMT

### Changes

- Remove Folly ContinueOnError (ngerlem@microsoft.com)

## 0.0.0-master.32

Mon, 13 Apr 2020 07:51:05 GMT

### Changes

- Refactor View managers to detect unimplemented props (asklar@microsoft.com)

## 0.0.0-master.31

Sat, 11 Apr 2020 02:36:32 GMT

### Changes

- Improve RedBox ux, and don't require elevation unless it's the first time running the build (and need to enable dev mode) (asklar@microsoft.com)

## 0.0.0-master.30

Fri, 10 Apr 2020 22:03:49 GMT

### Changes

- Simplified C++ macros and improved their comments (vmorozov@microsoft.com)

## 0.0.0-master.29

Fri, 10 Apr 2020 14:44:13 GMT

### Changes

- Don't set readyState on connection error (julio@rochsquadron.net)

## 0.0.0-master.28

Fri, 10 Apr 2020 06:15:31 GMT

### Changes

- Improve inner loop and error reporting (local CLI) (asklar@microsoft.com)

## 0.0.0-master.27

Thu, 09 Apr 2020 21:36:07 GMT

### Changes

- Enable managed unit tests (jthysell@microsoft.com)

## 0.0.0-master.26

Thu, 09 Apr 2020 17:16:44 GMT

### Changes

- Creating new Microsoft.ReactNative.sln without legacy ReactUWP (jthysell@microsoft.com)

## 0.0.0-master.25

Wed, 08 Apr 2020 19:59:18 GMT

### Changes

- Remove using namespace in ReactPackageProvider.h (kaigu@microsoft.com)

## 0.0.0-master.24

Wed, 08 Apr 2020 17:48:10 GMT

### Changes

- Rework more publish logic - produce nugets in PRs (acoates@microsoft.com)

## 0.0.0-master.23

Wed, 08 Apr 2020 13:58:29 GMT

### Changes

- Apply version numbers to Microsoft.ReactNative (acoates@microsoft.com)

## 0.0.0-master.22

Wed, 08 Apr 2020 00:50:14 GMT

### Changes

- Optimizing VS component installer to speed up CI builds (jthysell@microsoft.com)

## 0.0.0-master.21

Tue, 07 Apr 2020 21:11:39 GMT

### Changes

- placeholderTextColor for secureTextEntry on TextInput (dzndlhov@microsoft.com)

## 0.0.0-master.20

Tue, 07 Apr 2020 20:21:01 GMT

### Changes

- Fix issue adding react-native-windows to a package in a monorepo (acoates@microsoft.com)

## 0.0.0-master.19

Tue, 07 Apr 2020 18:46:38 GMT

### Patches

- Start of implementation for nuget template (acoates@microsoft.com)

## 0.0.0-master.18

Tue, 07 Apr 2020 07:15:14 GMT

### Changes

- Enabling arm64 where possible (jthysell@microsoft.com)

## 0.0.0-master.17

Tue, 07 Apr 2020 06:29:14 GMT

### Changes

- Clean up normalization (ngerlem@microsoft.com)

## 0.0.0-master.16

Tue, 07 Apr 2020 00:48:37 GMT

### Changes

- undefined (julio@rochsquadron.net)

## 0.0.0-master.15

Mon, 06 Apr 2020 21:15:49 GMT

### Changes

- Update V8 package version (tudorm@microsoft.com)

## 0.0.0-master.14

Sat, 04 Apr 2020 05:07:07 GMT

### Changes

- Clean Up Directory Logic to Fix Publish (ngerlem@microsoft.com)

## 0.0.0-master.13
Thu, 02 Apr 2020 23:27:21 GMT

### Changes

- Fix VS 2019 16.5 build errors (jthysell@microsoft.com)
## 0.0.0-master.12
Thu, 02 Apr 2020 22:39:22 GMT

### Changes

- Improve popups (aschultz@microsoft.com)
## 0.0.0-master.11
Thu, 02 Apr 2020 18:40:22 GMT

### Changes

- Switching to VS 2019 and v142 tools (jthysell@microsoft.com)
## 0.0.0-master.10
Wed, 01 Apr 2020 21:47:08 GMT

### Changes

- Fix crash when calling measure on non-framework element (acoates@microsoft.com)
## 0.0.0-master.9
Wed, 01 Apr 2020 14:24:03 GMT

### Changes

- Fixed Mso test crash (vmorozov@microsoft.com)
## 0.0.0-master.8
Wed, 01 Apr 2020 05:12:32 GMT

### Changes

- Set $(ReactNativeWindowsDir) before it is used (vmorozov@microsoft.com)
## 0.0.0-master.7
Tue, 31 Mar 2020 21:49:07 GMT

### Changes

- Update MSBuild Tasks to use MSBuild x64 (jthysell@microsoft.com)
## 0.0.0-master.6
Tue, 31 Mar 2020 20:21:56 GMT

### Changes

- 1. Make changes in response to Vladimir's feedback in the PR for bb8c00133... 2. Fix a dumb bug in multiRemove; the parameterized query variable was not being bound so nothing ever got deleted (hpratt@microsoft.com)
## 0.0.0-master.5
Tue, 31 Mar 2020 02:03:05 GMT

### Changes

- Allow user to specify direct debugging port (daseramo@microsoft.com)
## 0.0.0-master.4
Mon, 30 Mar 2020 22:21:02 GMT

### Changes

- Updated C++/WinRT to 2.0.200316.3 and Min Windows to RS3+ (10.0.16299.0) (vmorozov@microsoft.com)
## 0.0.0-master.3
Fri, 27 Mar 2020 20:29:40 GMT

### Changes

- Fix direct debugging (acoates@microsoft.com)
## 0.0.0-master.2
Thu, 26 Mar 2020 23:11:17 GMT

### Changes

- Tests for NativeModule registration without attributes (vmorozov@microsoft.com)
## 0.0.0-master.1
Thu, 26 Mar 2020 22:33:20 GMT

### Changes

- 0.0.0 Master Versioning Scheme (ngerlem@microsoft.com)
## 0.61.0-beta.75
Thu, 26 Mar 2020 19:54:26 GMT

### Changes

- Add a timeout to catch hangs during cert generation (acoates@microsoft.com)
## 0.61.0-beta.74
Thu, 26 Mar 2020 16:02:57 GMT

### Changes

- Allow NativeModules events to have 0..n arguments (vmorozov@microsoft.com)
## 0.61.0-beta.73
Thu, 26 Mar 2020 14:54:10 GMT

### Changes

- Enable basic V8 direct debugging (tudorm@microsoft.com)
## 0.61.0-beta.72
Thu, 26 Mar 2020 05:34:25 GMT

### Changes

- Fix hang on react-native-init when run from a non-elevated prompt (acoates@microsoft.com)
## 0.61.0-beta.71
Tue, 24 Mar 2020 07:05:57 GMT

### Changes

- Do not enter loaded state when an error occurs during web bundle loadJSBundles (acoates@microsoft.com)
## 0.61.0-beta.70
Mon, 23 Mar 2020 21:05:53 GMT

### Changes

- Fixed crash when trying to load invalid image uri (jthysell@microsoft.com)
## 0.61.0-beta.69
Mon, 23 Mar 2020 14:55:40 GMT

### Changes

- Implemented Linking module protocol activation (vmorozov@microsoft.com)
## 0.61.0-beta.68
Sat, 21 Mar 2020 00:52:27 GMT

### Changes

- Update V8 package (tudorm@microsoft.com)
## 0.61.0-beta.67
Thu, 19 Mar 2020 04:03:12 GMT

### Changes

- Add stub devStettingModule to react.uwp (acoates@microsoft.com)
## 0.61.0-beta.66
Wed, 18 Mar 2020 23:06:37 GMT

### Changes

- remove unused stubs (kmelmon@microsoft.com)
## 0.61.0-beta.65
Wed, 18 Mar 2020 22:00:44 GMT

### Changes

- Changed C# JSValue API to match C++ version (vmorozov@microsoft.com)
## 0.61.0-beta.64
Wed, 18 Mar 2020 20:19:18 GMT

### Changes

- Fix ReactInstanceWin::GetBundleRootPath (jthysell@microsoft.com)
## 0.61.0-beta.63
Wed, 18 Mar 2020 04:50:36 GMT

### Changes

- remove react-native-windows-extended (kmelmon@microsoft.com)
## 0.61.0-beta.62
Tue, 17 Mar 2020 23:28:32 GMT

### Changes

- Set TabIndex to 0 for Pickers (jagorrin@microsoft.com)
## 0.61.0-beta.61
Tue, 17 Mar 2020 22:54:20 GMT

### Changes

- Enable fast refresh (acoates@microsoft.com)
## 0.61.0-beta.60
Tue, 17 Mar 2020 01:55:59 GMT

### Changes

- Set TabIndex to 0 for ScrollViewers (jagorrin@microsoft.com)
## 0.61.0-beta.59
Mon, 16 Mar 2020 19:54:21 GMT

### Changes

- Remove cli.js (kaigu@microsoft.com)
## 0.61.0-beta.58
Sat, 14 Mar 2020 03:04:21 GMT

### Changes

- Add cli.js (kaigu@microsoft.com)
## 0.61.0-beta.57
Fri, 13 Mar 2020 17:37:53 GMT

### Changes

- Build unit tests in ReactWindows-Universal solution (jthysell@microsoft.com)
- Address PR comments (dida@ntdev.microsoft.com)
- Code-Gen nativeModules.g.h for auto-linking (dida@ntdev.microsoft.com)
## 0.61.0-beta.56
Thu, 12 Mar 2020 19:18:01 GMT

### Changes

- Use redbox for native errors (acoates@microsoft.com)
## 0.61.0-beta.55
Thu, 12 Mar 2020 00:01:14 GMT

### Changes

- Fix JSValueObject operator[] (vmorozov@microsoft.com)
## 0.61.0-beta.54
Wed, 11 Mar 2020 19:32:20 GMT

### Changes

- Fully implement ExceptionsManagerModule (acoates@microsoft.com)
## 0.61.0-beta.53
Wed, 11 Mar 2020 18:14:12 GMT

### Changes

- Code review feedback (acoates@microsoft.com)
## 0.61.0-beta.52
Wed, 11 Mar 2020 16:18:00 GMT

### Changes

- Fix crash in timers during instance shutdown, and in systrace (acoates@microsoft.com)
## 0.61.0-beta.51
Tue, 10 Mar 2020 21:51:40 GMT

### Changes

- Bundle command clean-up (jthysell@microsoft.com)
## 0.61.0-beta.50
Tue, 10 Mar 2020 00:33:15 GMT

### Changes

- Strip out color markers from redbox error messages (acoates@microsoft.com)
## 0.61.0-beta.49
Mon, 09 Mar 2020 20:08:13 GMT

### Changes

- Fix Support For SysTraceSection (ngerlem@microsoft.com)
## 0.61.0-beta.48
Mon, 09 Mar 2020 18:53:03 GMT

### Changes

- Add initial redbox implementation (acoates@microsoft.com)
## 0.61.0-beta.47
Sat, 07 Mar 2020 19:35:40 GMT

### Changes

- Add XamlHelpers (kaigu@microsoft.com)
## 0.61.0-beta.46
Sat, 07 Mar 2020 02:35:07 GMT

### Changes

- Add Override Manifest for Native Code (ngerlem@microsoft.com)
## 0.61.0-beta.45
Sat, 07 Mar 2020 01:43:31 GMT

### Changes

- Remove Most cxxreact Patches and Executor Sandboxing Code (ngerlem@microsoft.com)
- Deprecated JSValue typed value access functions (vmorozov@microsoft.com)
## 0.61.0-beta.44
Sat, 07 Mar 2020 01:08:09 GMT

### Changes

- Dont show loading/redbox in ship mode (acoates@microsoft.com)
## 0.61.0-beta.43
Sat, 07 Mar 2020 00:30:45 GMT

### Changes

- Bundle commands should work if you dont have react-native installed globally (acoates@microsoft.com)
## 0.61.0-beta.42
Fri, 06 Mar 2020 23:55:14 GMT

### Changes

- Add JS engine selection to Playground (tudorm@microsoft.com)
## 0.61.0-beta.41
Fri, 06 Mar 2020 22:46:28 GMT

### Changes

- Support dependency config for RNW (dida@ntdev.microsoft.com)
## 0.61.0-beta.40
Fri, 06 Mar 2020 19:29:08 GMT

### Changes

- Fix include filters (jthysell@microsoft.com)
## 0.61.0-beta.39
Thu, 05 Mar 2020 23:13:07 GMT

### Changes

- undefined (ngerlem@microsoft.com)
- Configure vnext validate-overrides to check both override manifests (ngerlem@microsoft.com)
## 0.61.0-beta.38
Thu, 05 Mar 2020 18:30:29 GMT

### Changes

- Added TryAddAttributedModule in addition to AddAttributedModules (vmorozov@microsoft.com)
## 0.61.0-beta.37
Thu, 05 Mar 2020 05:33:57 GMT

### Changes

- Move ViewPanel import from PropertyUtils to FrameworkElementViewManager (jagorrin@microsoft.com)
## 0.61.0-beta.36
Thu, 05 Mar 2020 03:41:34 GMT

### Changes

- Enable V8 support for win32 (no defaults changed) (tudorm@microsoft.com)
## 0.61.0-beta.35
Thu, 05 Mar 2020 00:11:30 GMT

### Changes

- Support RNW project config (dida@ntdev.microsoft.com)
## 0.61.0-beta.34
Wed, 04 Mar 2020 08:47:08 GMT

### Changes

- CI Enforce that Overrides are Recorded Up to Date (ngerlem@microsoft.com)
## 0.61.0-beta.33
Wed, 04 Mar 2020 08:11:46 GMT

### Changes

- Moved header files from ReactUWP\Utils to include\ReactUWP\Utils. Updated project references. (lamdoan@microsoft.com)
## 0.61.0-beta.32
Tue, 03 Mar 2020 19:02:31 GMT

### Changes

- Remove CMakeLists (ngerlem@microsoft.com)
## 0.61.0-beta.31
Mon, 02 Mar 2020 22:47:03 GMT

### Changes

- More Override Manifest Functionality (Unit Tests Coming Next Iteration) (ngerlem@microsoft.com)
## 0.61.0-beta.30
Mon, 02 Mar 2020 21:53:02 GMT

### Changes

- Upgrade just-scripts and add root test script (ngerlem@microsoft.com)
- Add descriptions to dev menu items (acoates@microsoft.com)
## 0.61.0-beta.29
Mon, 02 Mar 2020 20:59:31 GMT

### Changes

- Fix a couple of places in run-windows that has incorrect assumptions on install layout (acoates@microsoft.com)
## 0.61.0-beta.28
Thu, 27 Feb 2020 23:11:13 GMT

### Changes

- Set IsTabStop to false when tabIndex is negative (lamdoan@microsoft.com)
- TextBox should have a default tabIndex of 0 (lamdoan@microsoft.com)
## 0.61.0-beta.27
Wed, 26 Feb 2020 18:33:35 GMT

### Changes

- Fixed call of methods with two callbacks (vmorozov@microsoft.com)
## 0.61.0-beta.26
Wed, 26 Feb 2020 17:21:19 GMT

### Changes

- Standup first TurboModule (acoates@microsoft.com)
## 0.61.0-beta.25
Wed, 26 Feb 2020 10:17:18 GMT

### Changes

- Fix concurrency issue in NetworkingModule (lamdoan@microsoft.com)
## 0.61.0-beta.24
Tue, 25 Feb 2020 21:50:32 GMT

### Changes

- Plumb directdebugging options through debug menu and instance loading (acoates@microsoft.com)
## 0.61.0-beta.23
Tue, 25 Feb 2020 03:42:21 GMT

### Changes

- Declare MessageQueueThread in header that uses it (acoates@microsoft.com)
## 0.61.0-beta.22
Sat, 22 Feb 2020 00:21:17 GMT

### Changes

- Force coroutine method parameters pass by value (vmorozov@microsoft.com)
## 0.61.0-beta.21
Fri, 21 Feb 2020 23:40:21 GMT

### Changes

- Add a Win32 playground app to RNW (hpratt@microsoft.com)
## 0.61.0-beta.20
Fri, 21 Feb 2020 16:46:52 GMT

### Changes

- Fix ReactNativeHost without package providers (vmorozov@microsoft.com)
## 0.61.0-beta.19
Fri, 21 Feb 2020 01:27:13 GMT

### Changes

- Fix some reliability isssues for current AsyncStorage implementation (dida@ntdev.microsoft.com)
- Upgrade ChakraCore Debugger to 0.0.0.43 (julio.rocha@microsoft.com)
- Update metro configs to support node 12 on windows (acoates)
## 0.61.0-beta.17
Thu, 20 Feb 2020 19:20:15 GMT

### Changes

- Bump min. Windows Desktop supported version to 8. (julio.rocha@microsoft.com)
## 0.61.0-beta.16
Thu, 20 Feb 2020 16:09:49 GMT

### Changes

- Avoid having native modules without methods (vmorozov@microsoft.com)
## 0.61.0-beta.15
Thu, 20 Feb 2020 01:52:30 GMT

### Changes

- Use verdaccio to validate react native init (acoates@microsoft.com)
## 0.61.0-beta.14
Wed, 19 Feb 2020 23:34:40 GMT

### Changes

- Implemented NativeModule initialization with IReactContext (vmorozov@microsoft.com)
## 0.61.0-beta.13
Wed, 19 Feb 2020 22:45:15 GMT

### Changes

- Revert "Drop StdCall in favor of Cdecl for x86. (#4115)" (ngerlem@microsoft.com)
## 0.61.0-beta.12
Wed, 19 Feb 2020 07:10:21 GMT

### Changes

- Use Cdecl for x86. (julio.rocha@microsoft.com)
## 0.61.0-beta.11
Wed, 19 Feb 2020 02:24:03 GMT

### Changes

- Remove useIncrementalUpdates assert from Networking module (mcota@microsoft.com)
## 0.61.0-beta.10
Tue, 18 Feb 2020 21:13:20 GMT

### Changes

- Fix issues with relative IntDir breaking builds (aschultz@microsoft.com)
## 0.61.0-beta.9
Sat, 15 Feb 2020 01:46:09 GMT

### Changes

- update devDependencies to use latest TS types (kmelmon@microsoft.com)
## 0.61.0-beta.8
Fri, 14 Feb 2020 21:40:52 GMT

### Changes

- Downngraded OpenSSL to 1.0.2-p.2. (julio.rocha@microsoft.com)
## 0.61.0-beta.7
Thu, 13 Feb 2020 21:30:14 GMT

### Changes

- Force Interpretation of Code as UTF-8 When no BOM Present (ngerlem@microsoft.com)
## 0.61.0-beta.6
Thu, 13 Feb 2020 05:48:00 GMT

### Changes

- Fixed Microsoft.ReactNative compiler warnings and start treating warnings as errors (vmorozov@microsoft.com)
## 0.61.0-beta.5
Thu, 13 Feb 2020 01:37:12 GMT

### Changes

- Set doc generation to output to new path. Update docs to include recent changes. (aschultz@microsoft.com)
## 0.61.0-beta.4
Wed, 12 Feb 2020 21:40:06 GMT

### Changes

- Fixed Developer menu and Live Reaload (vmorozov@microsoft.com)
## 0.61.0-beta.3
Wed, 12 Feb 2020 11:16:52 GMT

### Changes

- Provide a Minimal PlatformConstants Implementation (ngerlem@microsoft.com)
## 0.61.0-beta.2
Wed, 12 Feb 2020 00:46:46 GMT

### Changes

- Fix scroll indicators being shown when not required (jagorrin@microsoft.com)
- Added async code to native module test methods (vmorozov@microsoft.com)
## 0.61.0-beta.1
Tue, 11 Feb 2020 01:21:44 GMT

### Changes

- Fix Dimension returning DIP instead of physical pixels (dida@ntdev.microsoft.com)
- Added Microsoft.ReactNative dependency on Mso (vmorozov@microsoft.com)
- Merge IntegrationTests and RNTester with Stock React Native 60.0.6 (nick@nickgerleman.com)
- Add Flow Check Suppressions (nick@nickgerleman.com)
- Export loadScriptFromString from react-native-win32 (acoates@microsoft.com)
- Export Instance->getModuleRegistry from react-native-win32.dll (acoates@microsoft.com)
- More Patches, IntegrationTests and RNTester Cleanup (nick@nickgerleman.com)
- Use unforked react-native 0.60.6 (nick@nickgerleman.com)
- Implemented ReactHost for Microsoft.ReactNative (vmorozov@microsoft.com)
- Implemented ReactPromise<void> (vmorozov@microsoft.com)
- Enable screen reader announcements for accessibilityLiveRegion (jagorrin@microsoft.com)
- Enabled C++/WinRT heap enforcement (vmorozov@microsoft.com)
- upgrade to 61 (kmelmon@microsoft.com)
## 0.60.0-vnext.133
Thu, 30 Jan 2020 23:29:21 GMT

### Changes

- Allow Any Prerelease Version 0f 0.60 as Peer Dependency (nick@nickgerleman.com)
## 0.60.0-vnext.132
Thu, 30 Jan 2020 22:08:51 GMT

### Changes

- Simple fixes to IReactContext.cpp and add a writer helper function for direct event type constant (dida@ntdev.microsoft.com)
## 0.60.0-vnext.131
Thu, 30 Jan 2020 21:10:31 GMT

### Changes

- Add callstack to the error message when a JS error occurs. (kinhln@microsoft.com)
## 0.60.0-vnext.130
Thu, 30 Jan 2020 09:17:27 GMT

### Changes

- Add as Windows Overrides (nick@nickgerleman.com)
## 0.60.0-vnext.129
Thu, 30 Jan 2020 01:22:53 GMT

### Changes

- Share RCTNetworking Library Between windows and windesktop (nick@nickgerleman.com)
## 0.60.0-vnext.128
Wed, 29 Jan 2020 01:55:04 GMT

### Changes

- Fix Crash When Running CLI Projects (nick@nickgerleman.com)
## 0.60.0-vnext.127
Tue, 28 Jan 2020 18:08:35 GMT

### Changes

- Make the native build oblivous to the differences between microsoft/react-native and facebook/react-native with patches (nick@nickgerleman.com)
## 0.60.0-vnext.126
Tue, 28 Jan 2020 16:46:27 GMT

### Changes

- Add Yoga Patch from microsoft/react-native (nick@nickgerleman.com)
## 0.60.0-vnext.125
Tue, 28 Jan 2020 06:50:47 GMT

### Changes

- copy IntegrationTests from fork (kmelmon@microsoft.com)
## 0.60.0-vnext.124
Sat, 25 Jan 2020 21:45:06 GMT

### Changes

- Removed pch.h from shared items projects (vmorozov@microsoft.com)
## 0.60.0-vnext.123
Fri, 24 Jan 2020 22:33:56 GMT

### Changes

- Fork RNTester script and update 'React' to 'react' (email not defined)
## 0.60.0-vnext.122
Fri, 24 Jan 2020 21:21:47 GMT

### Changes

- Update to react-native@0.60.0-microsoft.40 (acoates@microsoft.com)
## 0.60.0-vnext.121
Thu, 23 Jan 2020 18:42:26 GMT

### Changes

- Logging and Tracing OSS_RN Removal (nick@nickgerleman.com)
## 0.60.0-vnext.120
Thu, 23 Jan 2020 06:39:59 GMT

### Changes

- Update Folly Build Logic (nick@nickgerleman.com)
## 0.60.0-vnext.119
Thu, 23 Jan 2020 00:16:13 GMT

### Changes

- Apply React Native Patches for All Consumers of ReackPackageDirectories (nick@nickgerleman.com)
## 0.60.0-vnext.118
Wed, 22 Jan 2020 07:24:31 GMT

### Changes

- Remove OSS_RN Specialization in unistd.h Stub (nick@nickgerleman.com)
## 0.60.0-vnext.117
Wed, 22 Jan 2020 03:15:49 GMT

### Changes

- Added ARM64 variant to Universal projects. (julio.rocha@microsoft.com)
- Added Mso library required for ReactHost (vmorozov@microsoft.com)
## 0.60.0-vnext.116
Wed, 22 Jan 2020 01:31:33 GMT

### Changes

- VM: Adding support for JSValue for ViewManager APIs (jthysell@microsoft.com)
- Upgrade OpenSSL NuGet to 1.1.1-d.2. (julio.rocha@microsoft.com)
## 0.60.0-vnext.115
Thu, 16 Jan 2020 05:34:40 GMT

### Changes

- Add initial set of React Native Patches (nick@nickgerleman.com)
## 0.60.0-vnext.114
Thu, 16 Jan 2020 03:02:14 GMT

### Changes

- convert haste imports to use relative requires (kmelmon@microsoft.com)
## 0.60.0-vnext.113
Wed, 15 Jan 2020 21:22:45 GMT

### Changes

- Upgrade to OpenSSL 1.1.1d/0. (julio.rocha@microsoft.com)
## 0.60.0-vnext.112
Thu, 09 Jan 2020 23:20:10 GMT

### Changes

- Header Refactoring Around jsireact to Unblock ms/rn (nick@nickgerleman.com)
## 0.60.0-vnext.111
Thu, 09 Jan 2020 22:06:05 GMT

### Changes

- Add GetFacebookReactInstance :: uwpInstance -> react::Instance (zihanc@microsoft.com)
- Added unit tests for Events with JSValue args (jthysell@microsoft.com)
## 0.60.0-vnext.110
Wed, 08 Jan 2020 23:03:25 GMT

### Changes

- Image - basic svg support (mcota@microsoft.com)
## 0.60.0-vnext.109
Wed, 08 Jan 2020 01:43:57 GMT

### Changes

- Fixing bugs when using .NetNative (jthysell@microsoft.com)
## 0.60.0-vnext.108
Tue, 07 Jan 2020 19:44:17 GMT

### Changes

- Fix RNTester bundle (#2728) (acoates@microsoft.com)
## 0.60.0-vnext.107
Mon, 06 Jan 2020 21:29:21 GMT

### Changes

- Call StartAnimatiom on m_scaleCombined for ScaleX / ScaleY animations (thshea@microsoft.com)
## 0.60.0-vnext.106
Mon, 30 Dec 2019 22:14:37 GMT

### Changes

- Avoid app crash because content is not bundled for the first time (licanhua@live.com)
## 0.60.0-vnext.105
Fri, 27 Dec 2019 17:01:20 GMT

### Changes

- Changed Microsoft.ReactNative to be independent from ReactUWP project (vmorozov@microsoft.com)
## 0.60.0-vnext.104
Sat, 21 Dec 2019 03:41:33 GMT

### Changes

- Export ability to query native module names (ngerlem@microsoft.com)
## 0.60.0-vnext.103
Sat, 21 Dec 2019 00:18:22 GMT

### Changes

- Fix RNTester bundle (#2728) (acoates@microsoft.com)
## 0.60.0-vnext.102
Fri, 20 Dec 2019 19:01:50 GMT

### Changes

- Provide source uri in SourceCode module when using livereload (acoates@microsoft.com)
## 0.60.0-vnext.101
Fri, 20 Dec 2019 18:19:02 GMT

### Changes

- Get flow clean, and turn on flow check during build (acoates@microsoft.com)
## 0.60.0-vnext.100
Fri, 20 Dec 2019 05:18:08 GMT

### Changes

- Fix cornerRadius issue for TextInput and some updates to TreeDump (dida@ntdev.microsoft.com)
## 0.60.0-vnext.99
Thu, 19 Dec 2019 18:44:51 GMT

### Changes

- Removed Bridge sub-namespace in favor of Microsoft.ReactNative (vmorozov@microsoft.com)
## 0.60.0-vnext.98
Wed, 18 Dec 2019 21:47:15 GMT

### Changes

- port windowsbrush changes from Microsoft fork of react-native (kmelmon@microsoft.com)
## 0.60.0-vnext.97
Wed, 18 Dec 2019 01:40:40 GMT

### Changes

- Conditionally use BitmapImage (email not defined)
## 0.60.0-vnext.96
Mon, 16 Dec 2019 21:22:31 GMT

### Changes

- TreeDump for E2E test and fix for image border issue (dida@ntdev.microsoft.com)
## 0.60.0-vnext.95
Fri, 13 Dec 2019 17:32:38 GMT

### Changes

- Fix toggle debugger setting issue with ReactApplication (dida@ntdev.microsoft.com)
## 0.60.0-vnext.94
Thu, 12 Dec 2019 22:18:13 GMT

### Changes

- Updating react-native to version: 0.60.0-microsoft.31 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.93
Thu, 12 Dec 2019 00:17:06 GMT

### Changes

- Strongly typed value serialization and deserialization using IJSValueReader, JSValue, and IJSValueWriter (vmorozov@microsoft.com)
## 0.60.0-vnext.92
Wed, 11 Dec 2019 23:31:47 GMT

### Changes

- Submitting the ETW schema resouce dll and the register script (anandrag@microsoft.com)
## 0.60.0-vnext.91
Mon, 09 Dec 2019 18:40:45 GMT

### Changes

- Aligning Microsoft.Windows.CppWinRT Versions (jthysell@microsoft.com)
## 0.60.0-vnext.90
Fri, 06 Dec 2019 21:56:22 GMT

### Changes

- Update E2ETest to use ReactApplication (dida@ntdev.microsoft.com)
## 0.60.0-vnext.89
Fri, 06 Dec 2019 19:14:55 GMT

### Changes

- Updating react-native to version: 0.60.0-microsoft.28 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.88
Fri, 06 Dec 2019 17:14:06 GMT

### Changes

- Updating react-native to version: 0.60.0-microsoft.26 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.87
Thu, 05 Dec 2019 19:54:18 GMT

### Changes

- Add support for custom ViewManagers with children (jthysell@microsoft.com)
## 0.60.0-vnext.86
Tue, 03 Dec 2019 23:21:34 GMT

### Changes

- Add WinUI (licanhua@live.com)
## 0.60.0-vnext.85
Mon, 02 Dec 2019 17:34:30 GMT

### Changes

- Updating react-native to version: 0.60.0-microsoft.24 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.84
Tue, 26 Nov 2019 00:13:20 GMT

### Changes

- View Manager Event Support (jthysell@microsoft.com)
## 0.60.0-vnext.83
Mon, 25 Nov 2019 21:54:38 GMT

### Changes

- Properly support ScrollView KeyboardDismissMode (dida@ntdev.microsoft.com)
## 0.60.0-vnext.82
Mon, 25 Nov 2019 21:23:52 GMT

### Changes

- Revert "Add Winui 2.2 framework package (#3622)" (licanhua@live.com)
## 0.60.0-vnext.81
Sat, 23 Nov 2019 08:02:20 GMT

### Changes

- Add WinUI (licanhua@live.com)
- Support ScrollView pagingEnabled (dida@ntdev.microsoft.com)
- Add react-native run-windows --info (licanhua@live.com)
- manually bump to vnext.80 (kmelmon@microsoft.com)
## 0.60.0-vnext.79
Fri, 22 Nov 2019 20:45:17 GMT

### Changes

- Commit ecd4456c... was wrong. `ABI::Windows::ApplicationModel::IPackage::get_Current` will, when called without package identity, return `HRESULT_FROM_WIN32(APPMODEL_ERROR_NO_PACKAGE)`, not just `APPMODEL_ERROR_NO_PACKAGE` (which is a win32 error code, not an hresult). 🤦‍♂️ (hpratt@microsoft.com)
## 0.60.0-vnext.78
Fri, 22 Nov 2019 04:47:41 GMT

### Changes

- remove ReleaseBundle and DebugBundle (licanhua@live.com)
## 0.60.0-vnext.77
Fri, 22 Nov 2019 00:48:20 GMT

### Changes

- Support keyboardDismissMode on-drag for ScrollView (dida@ntdev.microsoft.com)
## 0.60.0-vnext.76
Thu, 21 Nov 2019 21:53:08 GMT

### Changes

- Merge remote-tracking branch 'upstream/master' (hpratt@microsoft.com)
## 0.60.0-vnext.75
Thu, 21 Nov 2019 01:46:31 GMT

### Changes

- Fix layout children position issue when outer border exists (dida@ntdev.microsoft.com)
- Updating react-native to version: 0.60.0-microsoft.23 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.74
Wed, 20 Nov 2019 18:56:27 GMT

### Changes

- Updating react-native to version: 0.60.0-microsoft.22 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.73
Tue, 19 Nov 2019 22:36:29 GMT

### Changes

- Updating react-native to version: 0.60.0-microsoft.21 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.72
Mon, 18 Nov 2019 22:41:41 GMT

### Changes

- Stop requiring Platform.cpp from MS/RN (acoates@microsoft.com)
## 0.60.0-vnext.71
Fri, 15 Nov 2019 18:17:47 GMT

### Changes

- Add TurboModule and JsCallInvoker files to ReactCommon only when targeting to microsoft/react-native (zihanc@microsoft.com)
## 0.60.0-vnext.70
Tue, 12 Nov 2019 04:50:06 GMT

### Changes

- Updating react-native to version: 0.60.0-microsoft.20 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.69
Mon, 11 Nov 2019 22:01:18 GMT

### Changes

- Workaround for flyout centering problem (kenander@microsoft.com)
## 0.60.0-vnext.68
Sat, 09 Nov 2019 01:27:15 GMT

### Changes

- Native Module Setup Guide * Added NativeModuleSetup.md, #3623 * Added link to new guide in NativeModules.md, ViewManagers.md * Updated ProjectStructure.md with Microsoft.ReactNative projects * Removed PropertySheets in SampleApps and CLI solutions (jthysell@microsoft.com)
## 0.60.0-vnext.67
Fri, 08 Nov 2019 00:30:50 GMT

### Changes

- ViewManager Command Updates * Added command to CustomUserControlViewManagerCPP, #3600 * Added support for simpler C# view manager commands signatures * Added support for object properties for view managers, #3613 * Added documentation for C++ view manager * Added documentation for ViewManager commands, #3599 (jthysell@microsoft.com)
## 0.60.0-vnext.66
Thu, 07 Nov 2019 17:37:11 GMT

### Changes

- Support refreshControl (dida@ntdev.microsoft.com)
## 0.60.0-vnext.65
Wed, 06 Nov 2019 13:58:14 GMT

### Changes

- Merging upstream changes (anandrag@microsoft.com)
## 0.60.0-vnext.64
Wed, 06 Nov 2019 06:59:22 GMT

### Changes

- Updating react-native to version: 0.60.0-microsoft.16 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.63
Wed, 06 Nov 2019 01:56:47 GMT

### Changes

- Native Modules: Updated samples and docs to show how to use events (jthysell@microsoft.com)
## 0.60.0-vnext.62
Tue, 05 Nov 2019 23:11:52 GMT

### Changes

- VM: Split up IViewManager into optional interfaces #3565 (jthysell@microsoft.com)
## 0.60.0-vnext.61
Fri, 01 Nov 2019 23:40:12 GMT

### Changes

- Updating react-native to version: 0.60.0-microsoft.15 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.60
Fri, 01 Nov 2019 21:25:27 GMT

### Changes

- Support snapToStart and snapToEnd for ScrollView (dida@ntdev.microsoft.com)
## 0.60.0-vnext.59
Fri, 01 Nov 2019 18:09:07 GMT

### Changes

- Call native animation callbacks only once (asklar@microsoft.com)
## 0.60.0-vnext.58
Thu, 31 Oct 2019 18:11:20 GMT

### Changes

- Updating react-native to version: 0.60.0-microsoft.14 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.57
Thu, 31 Oct 2019 16:59:45 GMT

### Changes

- Add todo stub for FacadeType::Progress in AnimatedNode (adamgor@microsoft.com)
## 0.60.0-vnext.56
Wed, 30 Oct 2019 22:56:11 GMT

### Changes

- Set a default 3D perspective (asklar@microsoft.com)
## 0.60.0-vnext.55
Wed, 30 Oct 2019 17:12:12 GMT

### Changes

- fix build error (enm10k@gmail.com)
## 0.60.0-vnext.54
Tue, 29 Oct 2019 23:29:07 GMT

### Changes

- Fix crash in RS5 due to missing facade property (asklar@winse.microsoft.com)
## 0.60.0-vnext.53
Tue, 29 Oct 2019 19:36:34 GMT

### Changes

- Support Keyboard events (dida@ntdev.microsoft.com)
## 0.60.0-vnext.52
Tue, 29 Oct 2019 01:31:27 GMT

### Changes

- Update the CLI templates to use Microsoft.ReactNative (jthysell@microsoft.com)
## 0.60.0-vnext.51
Mon, 28 Oct 2019 23:51:07 GMT

### Changes

- Move closer to allowing JSI with OSS RN (acoates@microsoft.com)
## 0.60.0-vnext.50
Sat, 26 Oct 2019 21:50:14 GMT

### Changes

- Fix remote debugger for Playground app. Now you can pass  the hostname:port of a running metro bundler instance and it will connect correctly (asklar@winse.microsoft.com)
## 0.60.0-vnext.49
Sat, 26 Oct 2019 02:55:31 GMT

### Changes

- Updating react-native to version: 0.60.0-microsoft.13 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.48
Fri, 25 Oct 2019 23:07:25 GMT

### Changes

- Custom View Managers E2E (jthysell@microsoft.com)
## 0.60.0-vnext.47
Fri, 25 Oct 2019 21:43:48 GMT

### Changes

- go back to native implementation for getPropertyNames (stecrain@microsoft.com)
## 0.60.0-vnext.46
Fri, 25 Oct 2019 20:56:10 GMT

### Changes

- Updating react-native to version: 0.60.0-microsoft.12 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.45
Fri, 25 Oct 2019 01:44:45 GMT

### Changes

- make run-windows work on x86 machines (asklar@winse.microsoft.com)
## 0.60.0-vnext.44
Thu, 24 Oct 2019 18:04:40 GMT

### Changes

- fix assert/missing else when setting alignSelf to null (adamgor@microsoft.com)
## 0.60.0-vnext.43
Thu, 24 Oct 2019 09:06:03 GMT

### Changes

- Register 2x NYI stubs for NativeAnimatedModule (adamgor@microsoft.com)
## 0.60.0-vnext.42
Wed, 23 Oct 2019 20:38:22 GMT

### Changes

- Updating react-native to version: 0.60.0-microsoft.11 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.41
Tue, 22 Oct 2019 03:28:58 GMT

### Changes

- Updating react-native to version: 0.60.0-microsoft.9 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.40
Tue, 22 Oct 2019 01:01:42 GMT

### Changes

- Fix build issue with react-native run-windows (kmelmon@microsoft.com)
## 0.60.0-vnext.39
Fri, 18 Oct 2019 21:22:01 GMT

### Changes

- Fix run-windows app installation hang (dida@ntdev.microsoft.com)
## 0.60.0-vnext.38
Fri, 18 Oct 2019 20:36:35 GMT

### Changes

- add developer menu property (kmelmon@microsoft.com)
## 0.60.0-vnext.37
Thu, 17 Oct 2019 23:10:13 GMT

### Changes

- Updating react-native to version: 0.60.0-microsoft.8 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.36
Thu, 17 Oct 2019 20:58:22 GMT

### Changes

- Fix two issues: 1) you cannot animated 2 subchannels of the same property with different animations. to fix this we animated yet another property set for translation and scale owned by the props nodes and use one animation to animate all of the subchannels for the uiElement. 2) Reference parameter names which started with a multi digit number are unsupported so i added an n to the start of each name, which was previously just the node's tag. (stpete@microsoft.com)
## 0.60.0-vnext.35
Thu, 17 Oct 2019 16:18:52 GMT

### Changes

- Support autoCapitalize Characters (dida@ntdev.microsoft.com)
## 0.60.0-vnext.34
Thu, 17 Oct 2019 02:48:28 GMT

### Changes

- Support onSubmitEditing event (dida@ntdev.microsoft.com)
## 0.60.0-vnext.33
Thu, 17 Oct 2019 00:14:32 GMT

### Changes

- exclude Generated Files (kmelmon@microsoft.com)
## 0.60.0-vnext.32
Wed, 16 Oct 2019 02:19:39 GMT

### Changes

- Extend flyout shadow fix to Popups (kenander@microsoft.com)
## 0.60.0-vnext.31
Tue, 15 Oct 2019 23:45:52 GMT

### Changes

- Reduced and simplified sample native modules (jthysell@microsoft.com)
## 0.60.0-vnext.30
Tue, 15 Oct 2019 22:35:30 GMT

### Changes

- Updating react-native to version: 0.60.0-microsoft.7 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.29
Tue, 15 Oct 2019 13:17:22 GMT

### Changes

- dont new up exceptions (adamgor@microsoft.com)
## 0.60.0-vnext.28
Mon, 14 Oct 2019 23:02:23 GMT

### Changes

- Microsoft.ReactNative attribute-based NativeModules (jthysell@microsoft.com)
## 0.60.0-vnext.27
Sat, 12 Oct 2019 16:49:47 GMT

### Changes

- add tests (kmelmon@microsoft.com)
## 0.60.0-vnext.26
Fri, 11 Oct 2019 22:15:37 GMT

### Changes

- add Common.vcxproj to CLI solutions (kmelmon@microsoft.com)
## 0.60.0-vnext.25
Fri, 11 Oct 2019 20:47:08 GMT

### Changes

- Support caretHidden (dida@ntdev.microsoft.com)
## 0.60.0-vnext.24
Fri, 11 Oct 2019 10:21:12 GMT

### Changes

- add support for offline bundles (kmelmon@microsoft.com)
## 0.60.0-vnext.23
Wed, 09 Oct 2019 18:17:42 GMT

### Changes

- Add support for forever animations. (stpete@microsoft.com)
## 0.60.0-vnext.22
Wed, 09 Oct 2019 15:13:21 GMT

### Changes

- Updating react-native to version: 0.60.0-microsoft.5 (53619745+rnbot@users.noreply.github.com)
## 0.60.0-vnext.21
Tue, 08 Oct 2019 18:33:16 GMT

### Changes

- re-enable Chakra Core on UWP (stecrain@microsoft.com)
## 0.60.0-vnext.20
Mon, 07 Oct 2019 21:46:39 GMT

### Changes

- Bump V8 and Hermes JSI package versions (tudorm@microsoft.com)
## 0.60.0-vnext.19
Fri, 04 Oct 2019 19:04:20 GMT

### Changes

- Update ChakraCore to v1.11.13 (acoates@microsoft.com)
## 0.60.0-vnext.18
Fri, 04 Oct 2019 16:32:45 GMT

### Changes

- Update to react-native@0.60.0-microsoft.3 (acoates@microsoft.com)
## 0.60.0-vnext.17
Thu, 03 Oct 2019 22:17:13 GMT

### Changes

- change file (randyfl@microsoft.com)
- Support contextMenuHidden (dida@ntdev.microsoft.com)
- Remove react-native as a haste root, as all the files should be in react-native-windows (acoates@microsoft.com)
- Connect DeviceInfo dimensions with root element (dida@ntdev.microsoft.com)
## 0.60.0-vnext.16
Tue, 01 Oct 2019 18:17:42 GMT

### Changes

- Turn ControlFlowGuard on by default (acoates@microsoft.com)
- The customer provided examples revealed a few of issues.  One, we were dubble counding the starting value of animatiosn in some cases. Two we were incorrectly relying on JS to tell us to flatten our animated values. Three we were detaching the expression animations that tied the property to the UIElement and in certain cases the JS thread does not inform us that we need to rebuild this cuppling.  There is an open issue with this final part #3280 (stpete@microsoft.com)
## 0.60.0-vnext.11
Mon, 30 Sep 2019 18:28:23 GMT

### Changes

- Update to folly 2019.09.30.00 (acoates@microsoft.com)
## 0.60.0-vnext.10
Mon, 30 Sep 2019 16:21:08 GMT

### Changes

- Bump up to latest published version. (#3275) (julio.rocha@microsoft.com)
## 0.60.0-vnext.9
Sat, 28 Sep 2019 01:21:33 GMT

### Changes

- add support for cpp template app (email not defined)
## 0.60.0-vnext.8
Sat, 28 Sep 2019 00:21:32 GMT

### Changes

- Fix build break when using latest Visual Studio compiler versions (acoates@microsoft.com)
## 0.60.0-vnext.7
Fri, 27 Sep 2019 17:40:33 GMT

### Changes

- Allow focus transfer to Flyout on Open (kenander@microsoft.com)
## 0.60.0-vnext.6
Fri, 27 Sep 2019 17:34:59 GMT

### Changes

- change file (randyfl@microsoft.com)
## 0.60.0-vnext.5
Fri, 27 Sep 2019 00:08:28 GMT

### Changes

- Allow focus transfer to Flyout on Open (kenander@microsoft.com)
## 0.60.0-vnext.4
Wed, 25 Sep 2019 18:32:05 GMT

### Changes

- Enabling Systrace/ETW plumbing by default. The tracing will be controlled by whether the provider is enabled or not (anandrag@microsoft.com)
## 0.60.0-vnext.3
Tue, 24 Sep 2019 23:29:18 GMT

### Changes

- Create stub StatusBarManager to avoid crash when using <StatusBar> (acoates@microsoft.com)
## 0.60.0-vnext.2
Tue, 24 Sep 2019 19:11:20 GMT

### Changes

- Update to react-native 0.60 (acoates@microsoft.com)
## 0.59.0-vnext.190
Thu, 19 Sep 2019 17:02:46 GMT

### Changes

- Support keyboardType for TextInput (dida@ntdev.microsoft.com)
## 0.59.0-vnext.189
Wed, 18 Sep 2019 18:18:37 GMT

### Changes

- Add the SpringAnimationDriver (stpete@microsoft.com)
## 0.59.0-vnext.188
Tue, 17 Sep 2019 17:42:42 GMT

### Changes

- Refined logic for handling Flyout shadows (kenander@microsoft.com)
## 0.59.0-vnext.187
Tue, 17 Sep 2019 11:32:39 GMT

### Changes

- Simplify NuGet packing YAML. (julio@rochsquadron.net)
## 0.59.0-vnext.186
Tue, 17 Sep 2019 05:17:28 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.82 (53619745+rnbot@users.noreply.github.com)
## 0.59.0-vnext.185
Sat, 14 Sep 2019 14:09:03 GMT

### Changes

- Add PackageCertificatePassword attribute to MyApp.csproj to solve the build issue in VS2019 due to temp pfx certificate issue (dida@ntdev.microsoft.com)
## 0.59.0-vnext.184
Fri, 13 Sep 2019 21:56:22 GMT

### Changes

- Support live reload for developer menu (dida@ntdev.microsoft.com)
## 0.59.0-vnext.183
Fri, 13 Sep 2019 15:59:25 GMT

### Changes

- MultiLine TextInput should accepts Enter key (dida@ntdev.microsoft.com)
## 0.59.0-vnext.182
Thu, 12 Sep 2019 23:51:35 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.79 (53619745+rnbot@users.noreply.github.com)
- Updating react-native to version: 0.59.0-microsoft.80 (53619745+rnbot@users.noreply.github.com)
## 0.59.0-vnext.179
Wed, 11 Sep 2019 18:44:17 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.77 (53619745+rnbot@users.noreply.github.com)
## 0.59.0-vnext.178
Tue, 10 Sep 2019 23:25:37 GMT

### Changes

- Fix onPress not firing for Touchable* keyboard events (thshea@microsoft.com)
## 0.59.0-vnext.177
Tue, 10 Sep 2019 19:16:08 GMT

### Changes

- Fix Login E2E test failure (dida@ntdev.microsoft.com)
## 0.59.0-vnext.176
Tue, 10 Sep 2019 00:44:04 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.74 (53619745+rnbot@users.noreply.github.com)
## 0.59.0-vnext.175
Mon, 09 Sep 2019 21:39:46 GMT

### Changes

- Alphabetize def files. (yicyao@microsoft.com)
## 0.59.0-vnext.174
Mon, 09 Sep 2019 19:22:09 GMT

### Changes

- Put desktop unit tests into namespaces. (yicyao@microsoft.com)
## 0.59.0-vnext.173
Sat, 07 Sep 2019 20:17:19 GMT

### Changes

- Support dynamic swapping TextBox/PasswordBox view for SecureTextEntry property (dida@ntdev.microsoft.com)
## 0.59.0-vnext.172
Fri, 06 Sep 2019 18:03:18 GMT

### Changes

- Fix issue with using getInt instead of asDouble for JSI (jthysell@microsoft.com)
## 0.59.0-vnext.171
Thu, 05 Sep 2019 17:37:33 GMT

### Changes

- ReactUWP def cleanup and unit test fixes (jthysell@microsoft.com)
## 0.59.0-vnext.170
Tue, 03 Sep 2019 21:49:49 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.73 (53619745+rnbot@users.noreply.github.com)
## 0.59.0-vnext.169
Tue, 03 Sep 2019 20:24:37 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.72 (53619745+rnbot@users.noreply.github.com)
## 0.59.0-vnext.168
Fri, 30 Aug 2019 23:08:02 GMT

### Changes

- set IsTabStop = false for SnapPointManagingContentControl (stecrain@microsoft.com)
## 0.59.0-vnext.167
Fri, 30 Aug 2019 20:30:25 GMT

### Changes

- fix double-apply TransformMatrix bug (email not defined)
## 0.59.0-vnext.166
Fri, 30 Aug 2019 20:17:20 GMT

### Changes

- changed alert export (email not defined)
## 0.59.0-vnext.165
Fri, 30 Aug 2019 19:46:18 GMT

### Changes

- Fixed sampleapps build and updated CI (jthysell@microsoft.com)
## 0.59.0-vnext.164
Thu, 29 Aug 2019 22:14:06 GMT

### Changes

- changed alert export (email not defined)
## 0.59.0-vnext.163
Thu, 29 Aug 2019 20:21:10 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.71 (53619745+rnbot@users.noreply.github.com)
- change file (randyfl@microsoft.com)
## 0.59.0-vnext.162
Thu, 29 Aug 2019 19:38:17 GMT

### Changes

- Allow windowsbrush: color syntax to use non-SolidColor brushes (thshea@microsoft.com)
## 0.59.0-vnext.161
Thu, 29 Aug 2019 01:41:01 GMT

### Changes

- Use PreparedScriptStore for V8 in win32 (tudorm@microsoft.com)
## 0.59.0-vnext.160
Thu, 29 Aug 2019 01:33:54 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.70 (53619745+rnbot@users.noreply.github.com)
## 0.59.0-vnext.159
Wed, 28 Aug 2019 19:55:48 GMT

### Changes

- Added React.Windows.Desktop.Test project. (julio@rochsquadron.net)
- Add isOverlayEnabled (cknestri@microsoft.com)
## 0.59.0-vnext.158
Wed, 28 Aug 2019 18:34:51 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.69 (53619745+rnbot@users.noreply.github.com)
## 0.59.0-vnext.157
Wed, 28 Aug 2019 02:44:14 GMT

### Changes

- Let View process color objects (email not defined)
## 0.59.0-vnext.156
Tue, 27 Aug 2019 04:41:01 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.68 (53619745+rnbot@users.noreply.github.com)
## 0.59.0-vnext.155
Mon, 26 Aug 2019 21:10:00 GMT

### Changes

- Enable experimental V8 JSI Executor support (off by default) (tudorm@microsoft.com)
## 0.59.0-vnext.154
Sat, 24 Aug 2019 15:32:08 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.67 (53619745+rnbot@users.noreply.github.com)
## 0.59.0-vnext.153
Sat, 24 Aug 2019 04:24:35 GMT

### Changes

- Fix change log formatting (acoates@microsoft.com)
## 0.59.0-vnext.152
Sat, 24 Aug 2019 04:09:20 GMT

### Changes

- move cppwinrt less exception helper, use in DevSupportManager (andrewh@microsoft.com)
## 0.59.0-vnext.151
Fri, 23 Aug 2019 01:27:19 GMT

### Changes

- turn off RTTI (email not defined)

## 0.59.0-vnext.150
Thu, 22 Aug 2019 21:17:45 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.49 (53619745+rnbot@users.noreply.github.com)

## 0.59.0-vnext.149
Thu, 22 Aug 2019 15:43:48 GMT

### Changes

- Improve Networking error reporting (andrewh@microsoft.com)

## 0.59.0-vnext.148
Wed, 21 Aug 2019 20:44:12 GMT

### Changes

- Only send focus/blur from OriginalSource, remove Click event for enter/space (andrewh@microsoft.com)

## 0.59.0-vnext.147
Wed, 21 Aug 2019 06:12:54 GMT

### Changes

- add default message queue that uses CoreDispatcher (email not defined)

## 0.59.0-vnext.146
Wed, 21 Aug 2019 00:42:37 GMT

### Changes

- revert fix, not quite working (email not defined)

## 0.59.0-vnext.145
Tue, 20 Aug 2019 23:40:14 GMT

### Changes

- Light up Inspector debugging tool. (kinhln@microsoft.com)
- Remove old playground app (acoates@microsoft.com)

## 0.59.0-vnext.144
Tue, 20 Aug 2019 21:54:07 GMT

### Changes

- Minor fixes made in RN60 update that can be brought right to master (acoates@microsoft.com)

## 0.59.0-vnext.143
Tue, 20 Aug 2019 07:26:49 GMT

### Changes

- Don't use DefaultNativeMessageQueueThread in live reload (andrewh@microsoft.com)

## 0.59.0-vnext.142
Tue, 20 Aug 2019 03:02:53 GMT

### Changes

- add additional new warning disable to MsoFolly.h (andrewh@microsoft.com)

## 0.59.0-vnext.141
Mon, 19 Aug 2019 20:59:57 GMT

### Changes

- fix flyout full placement mode (kmelmon@microsoft.com)

## 0.59.0-vnext.140
Mon, 19 Aug 2019 16:43:43 GMT

### Changes

- Update placement mapping (cknestri@microsoft.com)
- Start API documentation (acoates@microsoft.com)
- Always use unforked version of folly + Update folly to v2019.08.12.00 (acoates@microsoft.com)
- resolved build error (email not defined)
- Improved fix for overlapping XAML theme shadows on Flyouts (kenander@microsoft.com)
- add batching queue (kmelmon@microsoft.com)
- restore accidental deletion (kmelmon@microsoft.com)
- Microsoft.ReactNative SampleApps (jthysell@microsoft.com)

## 0.59.0-vnext.139
Tue, 13 Aug 2019 19:56:52 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.43 (53619745+rnbot@users.noreply.github.com)
- Change windows template to not use cli wrapper (acoates@microsoft.com)

## 0.59.0-vnext.138
Mon, 12 Aug 2019 23:13:59 GMT

### Changes

- Rename platform uwp->windows (acoates@microsoft.com)

## 0.59.0-vnext.137
Mon, 12 Aug 2019 21:06:24 GMT

### Changes

- Improve output of run-windows command (acoates@microsoft.com)

## 0.59.0-vnext.136
Mon, 12 Aug 2019 20:02:04 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.42 (53619745+rnbot@users.noreply.github.com)

## 0.59.0-vnext.135
Sun, 11 Aug 2019 04:57:41 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.41 (53619745+rnbot@users.noreply.github.com)

## 0.59.0-vnext.134
Sat, 10 Aug 2019 19:21:55 GMT

### Changes

- Fix switch shimmy issue (ruaraki@microsoft.com)

## 0.59.0-vnext.133
Fri, 09 Aug 2019 22:37:48 GMT

### Changes

- use more specific typing for currentTheme, improve examples (andrewh@microsoft.com)

## 0.59.0-vnext.132
Fri, 09 Aug 2019 19:20:03 GMT

### Changes

- Update UwpPreparedScriptStore to use shared_ptrs (jthysell@microsoft.com)

## 0.59.0-vnext.131
Fri, 09 Aug 2019 06:07:04 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.40 (53619745+rnbot@users.noreply.github.com)

## 0.59.0-vnext.130
Fri, 09 Aug 2019 04:18:45 GMT

### Changes

- Added list, listitem roles to ViewAccessibility.uwp.js (jthysell@microsoft.com)

## 0.59.0-vnext.129
Fri, 09 Aug 2019 03:27:03 GMT

### Changes

- Fix Sample/index.tsx layout, set Tag as Name in debug (andrewh@microsoft.com)

## 0.59.0-vnext.128
Thu, 08 Aug 2019 23:35:13 GMT

### Changes

- fix hit-testing bug (kmelmon@microsoft.com)

## 0.59.0-vnext.127
Thu, 08 Aug 2019 22:19:50 GMT

### Changes

- Add textDecoration support to Nested Text (dida@ntdev.microsoft.com)

## 0.59.0-vnext.126
Thu, 08 Aug 2019 20:57:44 GMT

### Changes

- Moving picker fix (decrowle@microsoft.com)

## 0.59.0-vnext.125
Wed, 07 Aug 2019 17:07:35 GMT

### Changes

- Adding accessibilityPosInSet and accessibilitySizeOfSet props to ViewWindows, #2894 (jthysell@microsoft.com)

## 0.59.0-vnext.124
Wed, 07 Aug 2019 16:00:25 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.38 (53619745+rnbot@users.noreply.github.com)

## 0.59.0-vnext.123
Tue, 06 Aug 2019 21:09:10 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.37 (53619745+rnbot@users.noreply.github.com)

## 0.59.0-vnext.122
Tue, 06 Aug 2019 18:30:23 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.36 (53619745+rnbot@users.noreply.github.com)

## 0.59.0-vnext.121
Tue, 06 Aug 2019 15:46:10 GMT

### Changes

- Modify how we setup build directories to better support monorepos (acoates@microsoft.com)

## 0.59.0-vnext.120
Tue, 06 Aug 2019 00:59:54 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.35 (53619745+rnbot@users.noreply.github.com)

## 0.59.0-vnext.119
Mon, 05 Aug 2019 17:37:47 GMT

### Changes

- Put back a couple of win32 dll exports (acoates@microsoft.com)
- Updating react-native to version: 0.59.0-microsoft.34 (53619745+rnbot@users.noreply.github.com)

## 0.59.0-vnext.118
Mon, 05 Aug 2019 06:09:37 GMT

### Changes

- Include additional jsi headers in nuget (acoates@microsoft.com)

## 0.59.0-vnext.117
Mon, 05 Aug 2019 00:09:47 GMT

### Changes

- Updating react-native to version: 0.59.0-microsoft.33 (53619745+rnbot@users.noreply.github.com)

## 0.59.0-vnext.116
Sat, 03 Aug 2019 17:26:50 GMT

### Changes

- change dev menu shortcut to ctrl+shift+D (kmelmon@microsoft.com)

## 0.59.0-vnext.115
Sat, 03 Aug 2019 04:30:38 GMT

### Changes

- change process.env.TEMP to os.tmpdir() (email not defined)
- fix onFocus/onBlur events for Touchables (andrewh@microsoft.com)
- New switch props (thumbColor and trackColor), and fix few bugs found in TextInputViewManager (dida@ntdev.microsoft.com)
- addedundefined developer menu (kmelmon@microsoft.com)
- fix image not firing on load. (stecrain@microsoft.com)
- Delay-load dependencies absent on Win7 (acoates@microsoft.com)
- Add the SpringAnimationDriver (stpete@microsoft.com)

## 0.59.0-vnext.110
Sun, 28 Jul 2019 12:44:00 GMT

### Changes

- Allow run-windows to be more flexible about project layout to support default c++ layouts (acoates@microsoft.com)

## 0.59.0-vnext.109
Fri, 26 Jul 2019 08:32:04 GMT

### Changes

- add null checks to fix crashes with reload / shutdown with pending text updates (andrewh@microsoft.com)

## 0.59.0-vnext.108
Fri, 26 Jul 2019 07:23:20 GMT

### Changes

- Fix for flyouts unexpectedly dismissing when opening picker (ruaraki@microsoft.com)

## 0.59.0-vnext.107
Fri, 26 Jul 2019 05:43:01 GMT

### Changes

- use win32 file api to avoid runtime broker slowing us down (stecrain@microsoft.com)

## 0.59.0-vnext.106
Thu, 25 Jul 2019 00:29:50 GMT

### Changes

- Fixes to ReactImage lifetime with downloading Images (acoates@microsoft.com)

## 0.59.0-vnext.105
Wed, 24 Jul 2019 21:03:23 GMT

### Changes

- Hookup beachball for publishing (acoates@microsoft.com)
