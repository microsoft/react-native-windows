/**
 * Copyright (c) Meta Platforms, Inc. and affiliates.
 *
 * This source code is licensed under the MIT license found in the
 * LICENSE file in the root directory of this source tree.
 *
 * @flow strict-local
 * @format
 */

import type {PartialViewConfigWithoutName} from './PlatformBaseViewConfig';

import ReactNativeStyleAttributes from '../Components/View/ReactNativeStyleAttributes';
import {
  boxShadowAttribute,
  colorAttribute,
  filterAttribute,
} from '../Components/View/ReactNativeStyleAttributes';
import {DynamicallyInjectedByGestureHandler} from './ViewConfigIgnore';

const bubblingEventTypes = {
  // Generic Events
  topPress: {
    phasedRegistrationNames: {
      bubbled: 'onPress',
      captured: 'onPressCapture',
    },
  },
  topChange: {
    phasedRegistrationNames: {
      bubbled: 'onChange',
      captured: 'onChangeCapture',
    },
  },
  topFocus: {
    phasedRegistrationNames: {
      bubbled: 'onFocus',
      captured: 'onFocusCapture',
    },
  },
  topBlur: {
    phasedRegistrationNames: {
      bubbled: 'onBlur',
      captured: 'onBlurCapture',
    },
  },
  topSubmitEditing: {
    phasedRegistrationNames: {
      bubbled: 'onSubmitEditing',
      captured: 'onSubmitEditingCapture',
    },
  },
  topEndEditing: {
    phasedRegistrationNames: {
      bubbled: 'onEndEditing',
      captured: 'onEndEditingCapture',
    },
  },
  topKeyPress: {
    phasedRegistrationNames: {
      bubbled: 'onKeyPress',
      captured: 'onKeyPressCapture',
    },
  },

  // Touch Events
  topTouchStart: {
    phasedRegistrationNames: {
      bubbled: 'onTouchStart',
      captured: 'onTouchStartCapture',
    },
  },
  topTouchMove: {
    phasedRegistrationNames: {
      bubbled: 'onTouchMove',
      captured: 'onTouchMoveCapture',
    },
  },
  topTouchCancel: {
    phasedRegistrationNames: {
      bubbled: 'onTouchCancel',
      captured: 'onTouchCancelCapture',
    },
  },
  topTouchEnd: {
    phasedRegistrationNames: {
      bubbled: 'onTouchEnd',
      captured: 'onTouchEndCapture',
    },
  },
  // Experimental/Work in Progress Pointer Events (not yet ready for use)
  // [Windows
  topAuxClick: {
    phasedRegistrationNames: {
      captured: 'onAuxClickCapture',
      bubbled: 'onAuxClick',
    },
  },
  // Windows]
  topClick: {
    phasedRegistrationNames: {
      captured: 'onClickCapture',
      bubbled: 'onClick',
    },
  },
  topPointerCancel: {
    phasedRegistrationNames: {
      captured: 'onPointerCancelCapture',
      bubbled: 'onPointerCancel',
    },
  },
  topPointerDown: {
    phasedRegistrationNames: {
      captured: 'onPointerDownCapture',
      bubbled: 'onPointerDown',
    },
  },
  topPointerMove: {
    phasedRegistrationNames: {
      captured: 'onPointerMoveCapture',
      bubbled: 'onPointerMove',
    },
  },
  topPointerUp: {
    phasedRegistrationNames: {
      captured: 'onPointerUpCapture',
      bubbled: 'onPointerUp',
    },
  },
  topPointerEnter: {
    phasedRegistrationNames: {
      captured: 'onPointerEnterCapture',
      bubbled: 'onPointerEnter',
      skipBubbling: true,
    },
  },
  topPointerLeave: {
    phasedRegistrationNames: {
      captured: 'onPointerLeaveCapture',
      bubbled: 'onPointerLeave',
      skipBubbling: true,
    },
  },
  topPointerOver: {
    phasedRegistrationNames: {
      captured: 'onPointerOverCapture',
      bubbled: 'onPointerOver',
    },
  },
  topPointerOut: {
    phasedRegistrationNames: {
      captured: 'onPointerOutCapture',
      bubbled: 'onPointerOut',
    },
  },
  topGotPointerCapture: {
    phasedRegistrationNames: {
      captured: 'onGotPointerCaptureCapture',
      bubbled: 'onGotPointerCapture',
    },
  },
  topLostPointerCapture: {
    phasedRegistrationNames: {
      captured: 'onLostPointerCaptureCapture',
      bubbled: 'onLostPointerCapture',
    },
  },

  topKeyDown: {
    // [Windows]
    phasedRegistrationNames: {
      captured: 'onKeyDownCapture',
      bubbled: 'onKeyDown',
    },
  },
  topKeyUp: {
    // [Windows]
    phasedRegistrationNames: {
      captured: 'onKeyUpCapture',
      bubbled: 'onKeyUp',
    },
  },
};

const directEventTypes = {
  topAccessibilityAction: {
    registrationName: 'onAccessibilityAction',
  },
  topAccessibilityTap: {
    registrationName: 'onAccessibilityTap',
  },
  topMagicTap: {
    registrationName: 'onMagicTap',
  },
  topAccessibilityEscape: {
    registrationName: 'onAccessibilityEscape',
  },
  topLayout: {
    registrationName: 'onLayout',
  },
  topSafeAreaInsetsChange: {
    registrationName: 'experimental_onSafeAreaInsetsChange',
  },
  onGestureHandlerEvent: DynamicallyInjectedByGestureHandler({
    registrationName: 'onGestureHandlerEvent',
  }),
  onGestureHandlerStateChange: DynamicallyInjectedByGestureHandler({
    registrationName: 'onGestureHandlerStateChange',
  }),
  // [Windows
  // Mouse enter/leave events
  topMouseEnter: {
    registrationName: 'onMouseEnter',
  },
  topMouseLeave: {
    registrationName: 'onMouseLeave',
  },
  // Windows]
};

const validAttributesForNonEventProps = {
  // View Props
  accessible: true,
  accessibilityActions: true,
  accessibilityLabel: true,
  accessibilityHint: true,
  accessibilityLanguage: true,
  accessibilityValue: true,
  accessibilityViewIsModal: true,
  accessibilityElementsHidden: true,
  accessibilityIgnoresInvertColors: true,
  accessibilityShowsLargeContentViewer: true,
  accessibilityLargeContentTitle: true,
  experimental_accessibilityOrder: true,
  testID: true,
  backgroundColor: colorAttribute,
  backfaceVisibility: true,
  opacity: true,
  shadowColor: colorAttribute,
  shadowOffset: {diff: require('../Utilities/differ/sizesDiffer').default},
  shadowOpacity: true,
  shadowRadius: true,
  needsOffscreenAlphaCompositing: true,
  overflow: true,
  shouldRasterizeIOS: true,
  transform: {diff: require('../Utilities/differ/matricesDiffer').default},
  transformOrigin: true,
  accessibilityRole: true,
  accessibilityState: true,
  'aria-busy': true,
  'aria-checked': true,
  'aria-disabled': true,
  'aria-expanded': true,
  'aria-hidden': true,
  'aria-label': true,
  'aria-labelledby': true,
  'aria-live': true,
  'aria-selected': true,
  'aria-valuemax': true,
  'aria-valuemin': true,
  'aria-valuenow': true,
  'aria-valuetext': true,
  tabIndex: true,
  nativeID: true,
  id: true,
  pointerEvents: true,
  removeClippedSubviews: true,
  role: true,
  borderRadius: true,
  borderColor: colorAttribute,
<<<<<<< Upstream
  borderBlockColor: colorAttribute,
  borderInlineColor: colorAttribute,
||||||| base
  borderBlockColor: colorAttribute,
=======
>>>>>>> Override
  borderCurve: true,
  borderWidth: true,
<<<<<<< Upstream
  borderBlockWidth: true,
  borderInlineWidth: true,
||||||| base
  borderBlockWidth: true,
=======
>>>>>>> Override
  borderStyle: true,
  hitSlop: {diff: require('../Utilities/differ/insetsDiffer').default},
  collapsable: true,
  collapsableChildren: true,
  experimental_filter: filterAttribute,
  boxShadow: boxShadowAttribute,
  mixBlendMode: true,
  isolation: true,

  borderTopWidth: true,
  borderTopColor: colorAttribute,
  borderRightWidth: true,
  borderRightColor: colorAttribute,
  borderBottomWidth: true,
  borderBottomColor: colorAttribute,
  borderLeftWidth: true,
  borderLeftColor: colorAttribute,
  borderStartWidth: true,
  borderStartColor: colorAttribute,
<<<<<<< Upstream
  borderBlockStartColor: colorAttribute,
  borderInlineStartWidth: true,
  borderInlineStartColor: colorAttribute,
||||||| base
  borderBlockStartColor: colorAttribute,
=======
>>>>>>> Override
  borderEndWidth: true,
  borderEndColor: colorAttribute,
<<<<<<< Upstream
  borderBlockEndColor: colorAttribute,
  borderInlineEndWidth: true,
  borderInlineEndColor: colorAttribute,
||||||| base
  borderBlockEndColor: colorAttribute,
=======
>>>>>>> Override

  borderTopLeftRadius: true,
  borderTopRightRadius: true,
  borderTopStartRadius: true,
  borderTopEndRadius: true,
  borderBottomLeftRadius: true,
  borderBottomRightRadius: true,
  borderBottomStartRadius: true,
  borderBottomEndRadius: true,
  borderEndEndRadius: true,
  borderEndStartRadius: true,
  borderStartEndRadius: true,
  borderStartStartRadius: true,
  display: true,
  zIndex: true,

  // ShadowView properties
  top: true,
  right: true,
  start: true,
  end: true,
  bottom: true,
  left: true,

  inset: true,
  insetBlock: true,
  insetBlockEnd: true,
  insetBlockStart: true,
  insetInline: true,
  insetInlineEnd: true,
  insetInlineStart: true,

  width: true,
  height: true,

  minWidth: true,
  maxWidth: true,
  minHeight: true,
  maxHeight: true,

  // Also declared as ViewProps
  // borderTopWidth: true,
  // borderRightWidth: true,
  // borderBottomWidth: true,
  // borderLeftWidth: true,
  // borderStartWidth: true,
  // borderEndWidth: true,
  // borderWidth: true,

  margin: true,
  marginBlock: true,
  marginBlockEnd: true,
  marginBlockStart: true,
  marginBottom: true,
  marginEnd: true,
  marginHorizontal: true,
  marginInline: true,
  marginInlineEnd: true,
  marginInlineStart: true,
  marginLeft: true,
  marginRight: true,
  marginStart: true,
  marginTop: true,
  marginVertical: true,

  padding: true,
  paddingBlock: true,
  paddingBlockEnd: true,
  paddingBlockStart: true,
  paddingBottom: true,
  paddingEnd: true,
  paddingHorizontal: true,
  paddingInline: true,
  paddingInlineEnd: true,
  paddingInlineStart: true,
  paddingLeft: true,
  paddingRight: true,
  paddingStart: true,
  paddingTop: true,
  paddingVertical: true,

  flex: true,
  flexGrow: true,
  rowGap: true,
  columnGap: true,
  gap: true,
  flexShrink: true,
  flexBasis: true,
  flexDirection: true,
  flexWrap: true,
  justifyContent: true,
  alignItems: true,
  alignSelf: true,
  alignContent: true,
  position: true,
  aspectRatio: true,
  boxSizing: true,

  // Also declared as ViewProps
  // overflow: true,
  // display: true,

  direction: true,

  accessibilityLevel: true, // [Windows]
  accessibilityLiveRegion: true, // [Windows]
  accessibilityPosInSet: true, // [Windows]
  accessibilitySetSize: true, // [Windows]
  accessibilityAnnotation: true, // [Windows]
  accessibilityItemType: true, // [Windows]
  accessibilityAccessKey: true, // [Windows]
  accessibilityDescription: true, // [Windows]
  disabled: true, // [Windows]
  focusable: true, // [Windows]
  keyDownEvents: true, // [Windows]
  keyUpEvents: true, // [Windows]
  tooltip: true, // [Windows]
  enableFocusRing: true, // [Windows]
  importantForAccessibility: true, // [Windows]

  style: ReactNativeStyleAttributes,
} as const;

// Props for bubbling and direct events
// [Windows
const validAttributesForEventProps = {
  // Windows]
  onLayout: true,
  experimental_onSafeAreaInsetsChange: true,
  onMagicTap: true,

  // Accessibility
  onAccessibilityAction: true,
  onAccessibilityEscape: true,
  onAccessibilityTap: true,

  // PanResponder handlers
  onMoveShouldSetResponder: true,
  onMoveShouldSetResponderCapture: true,
  onStartShouldSetResponder: true,
  onStartShouldSetResponderCapture: true,
  onResponderGrant: true,
  onResponderReject: true,
  onResponderStart: true,
  onResponderEnd: true,
  onResponderRelease: true,
  onResponderMove: true,
  onResponderTerminate: true,
  onResponderTerminationRequest: true,
  onShouldBlockNativeResponder: true,

  // Touch events
  onTouchStart: true,
  onTouchMove: true,
  onTouchEnd: true,
  onTouchCancel: true,

  // Pointer events
  onAuxClick: true, // [Windows]
  onAuxClickCapture: true, // [Windows]
  onClick: true,
  onClickCapture: true,
  onPointerUp: true,
  onPointerDown: true,
  onPointerCancel: true,
  onPointerEnter: true,
  onPointerMove: true,
  onPointerLeave: true,
  onPointerOver: true,
  onPointerOut: true,
  onGotPointerCapture: true,
  onLostPointerCapture: true,

  // [Windows
  // Mouse enter/leave events
  onMouseEnter: true,
  onMouseLeave: true,

  onKeyDown: true,
  onKeyUp: true,
  onPointerCancelCapture: true,

  onBlur: true,
  onFocus: true,
  // Windows]
  // [Windows
} as const;
// Windows]

/**
 * On iOS, view managers define all of a component's props.
 * All view managers extend RCTViewManager, and RCTViewManager declares these props.
 */
// [Windows
const PlatformBaseViewConfigWindows: PartialViewConfigWithoutName = {
  // Windows]
  bubblingEventTypes,
  directEventTypes,
  validAttributes: {
    ...validAttributesForNonEventProps,
    ...validAttributesForEventProps,
  },
};
// [Windows
export default PlatformBaseViewConfigWindows;
// Windows]
