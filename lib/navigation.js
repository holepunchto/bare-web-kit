const binding = require('../binding')
const registry = require('bare-foundation-registry')
const { WRAP } = require('./wrap')

module.exports = class WebKitNavigation {
  constructor(...args) {
    if (args[0] !== WRAP) throw new TypeError('Navigation cannot be created')

    this._tag = args[1]

    this._token = binding.claim(this._tag, this)
  }

  get [registry.tag]() {
    return this._tag
  }

  get [registry.handle]() {
    return binding.handle(this._tag)
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: WebKitNavigation }
    }
  }
}
