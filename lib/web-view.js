const EventEmitter = require('bare-events')
const binding = require('../binding')
const registry = require('bare-foundation-registry')
const { adopt } = require('./handle')
const wrap = require('./wrap')
const CoreAnimationLayer = require('bare-core-animation/layer')
const { WRAP } = wrap
const WebKitNavigation = require('./navigation')
const WebKitWebViewConfiguration = require('./web-view-configuration')

module.exports = exports = class WebKitWebView extends EventEmitter {
  constructor(...args) {
    super()

    const tag = args[0] === WRAP ? args[1] : null

    this._tag = tag === null ? this._init(...args) : tag

    this._token = binding.claim(this._tag, this)
  }

  get [registry.tag]() {
    return this._tag
  }

  get [registry.handle]() {
    return binding.handle(this._tag)
  }

  // `initWithFrame:configuration:`, or `initWithFrame:` without a
  // configuration, or `init` without either.
  _init(...args) {
    if (args.length === 0) args = [0, 0, 0, 0]

    if (args.length === 4) args.push(new WebKitWebViewConfiguration())

    if (args.length !== 5) {
      throw new TypeError(
        `Expected nothing, a frame of 4 numbers, or a frame and a configuration, got ${args.length} arguments`
      )
    }

    const [x, y, width, height, configuration] = args

    return binding.webViewInit(x, y, width, height, adopt(configuration))
  }

  get configuration() {
    return wrap(WebKitWebViewConfiguration, binding.webViewConfiguration(this._tag))
  }

  get frame() {
    return binding.webViewFrame(this._tag)
  }

  set frame(frame) {
    const { x, y, width, height } = frame

    binding.webViewFrame(this._tag, x, y, width, height)
  }

  get layer() {
    return registry.wrap(binding, binding.webViewLayer(this._tag), CoreAnimationLayer)
  }

  get inspectable() {
    return binding.webViewInspectable(this._tag)
  }

  set inspectable(value) {
    binding.webViewInspectable(this._tag, value)
  }

  removeFromSuperview() {
    binding.webViewRemoveFromSuperview(this._tag)
    return this
  }

  loadRequest(request) {
    return wrap(
      WebKitNavigation,
      binding.webViewLoadRequest(this._tag, registry.adopt(binding, request))
    )
  }

  // `loadHTMLString:baseURL:`.
  loadHTMLString(string, baseURL) {
    return wrap(
      WebKitNavigation,
      binding.webViewLoadHTMLString(this._tag, string, fromURL(baseURL))
    )
  }

  reload() {
    return wrap(WebKitNavigation, binding.webViewReload(this._tag))
  }

  reloadFromOrigin() {
    return wrap(WebKitNavigation, binding.webViewReloadFromOrigin(this._tag))
  }

  stopLoading() {
    binding.webViewStopLoading(this._tag)
    return this
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WebKitWebView }
    }
  }
}

// An `NSURL` crosses as the string of a JavaScript `URL`, which checks it.
function fromURL(url) {
  if (typeof url !== 'string' && !(url instanceof URL)) return url

  return new URL(url).href
}
