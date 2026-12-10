const binding = require('../binding')
const registry = require('bare-foundation-registry')
const { WRAP } = require('./wrap')

module.exports = exports = class WebKitWebViewConfiguration {
  constructor(...args) {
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

  // `init`.
  _init() {
    return binding.webViewConfigurationInit()
  }

  get applicationNameForUserAgent() {
    return binding.webViewConfigurationApplicationNameForUserAgent(this._tag)
  }

  set applicationNameForUserAgent(name) {
    binding.webViewConfigurationApplicationNameForUserAgent(this._tag, name)
  }

  get suppressesIncrementalRendering() {
    return binding.webViewConfigurationSuppressesIncrementalRendering(this._tag)
  }

  set suppressesIncrementalRendering(suppresses) {
    binding.webViewConfigurationSuppressesIncrementalRendering(this._tag, suppresses)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WebKitWebViewConfiguration }
    }
  }
}
