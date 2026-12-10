import { tag, handle, Handle } from 'bare-foundation-registry'

/** The settings a web view is made with, as a `WKWebViewConfiguration`. */
interface WebKitWebViewConfiguration {
  /** The name of the app in the user agent, or `null` for none. */
  applicationNameForUserAgent: string | null

  /** Whether the view waits for a page to load in full before it shows any of it. */
  suppressesIncrementalRendering: boolean

  readonly [tag]: number

  readonly [handle]: Handle
}

declare class WebKitWebViewConfiguration {
  /** `init`. */
  constructor()
}

export = WebKitWebViewConfiguration
