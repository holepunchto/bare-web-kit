import EventEmitter from 'bare-events'
import CoreAnimationLayer = require('bare-core-animation/layer')
import { tag, handle, Handle, Wrapper } from 'bare-foundation-registry'
import WebKitNavigation = require('./navigation')
import WebKitWebViewConfiguration = require('./web-view-configuration')

/**
 * A view that shows web content with WebKit, as a `WKWebView`. Add it to a view from another
 * addon, such as `bare-app-kit` or `bare-ui-kit`, to show it.
 */
interface WebKitWebView extends EventEmitter {
  /** The position and size of the view in its superview. */
  frame: WebKitWebView.Rect

  /** The Core Animation layer of the view, or `null` until it has one, as on macOS. */
  readonly layer: CoreAnimationLayer | null

  /** A copy of the configuration the view was made with. */
  readonly configuration: WebKitWebViewConfiguration

  /**
   * Whether Safari's Web Inspector can inspect the view. Needs macOS 13.3 or iOS 16.4.
   * @throws An `Error` on an older system.
   */
  inspectable: boolean

  /** Remove the view from its superview. */
  removeFromSuperview(): this

  /**
   * `loadRequest:`, with a `URLRequest` from `bare-foundation`. Returns the navigation, or `null`
   * if WebKit started none.
   */
  loadRequest(request: Wrapper): WebKitNavigation | null

  /**
   * `loadHTMLString:baseURL:`. Relative links resolve against `baseURL`, and `null` is
   * `about:blank`. A string that is not a URL throws, as `new URL()` does, and so does one that
   * `NSURL` cannot parse.
   */
  loadHTMLString(string: string, baseURL: URL | string | null): WebKitNavigation | null

  /** Load the current page again. */
  reload(): WebKitNavigation | null

  /** Load the current page again, without using the cache. */
  reloadFromOrigin(): WebKitNavigation | null

  /** Stop loading the current page. */
  stopLoading(): this

  readonly [tag]: number

  readonly [handle]: Handle
}

declare class WebKitWebView {
  /** `initWithFrame:configuration:`. */
  constructor(
    x: number,
    y: number,
    width: number,
    height: number,
    configuration: WebKitWebViewConfiguration
  )

  /** `initWithFrame:`. */
  constructor(x: number, y: number, width: number, height: number)

  /** `init`. */
  constructor()
}

declare namespace WebKitWebView {
  export interface Rect {
    x: number
    y: number
    width: number
    height: number
  }
}

export = WebKitWebView
