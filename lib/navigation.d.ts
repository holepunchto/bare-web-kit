import { tag, handle, Handle } from 'bare-foundation-registry'

/** A page load that a web view started, as a `WKNavigation`. */
interface WebKitNavigation {
  readonly [tag]: number

  readonly [handle]: Handle
}

declare class WebKitNavigation {
  /** Throws a `TypeError`. Navigations are only made by WebKit. */
  protected constructor()
}

export = WebKitNavigation
