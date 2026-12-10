const test = require('brittle')
const { URLRequest } = require('bare-foundation')
const CoreAnimationLayer = require('bare-core-animation/layer')
const { Navigation, WebView, WebViewConfiguration } = require('.')

test('a web view takes a frame or none', (t) => {
  t.alike(new WebView(10, 20, 300, 200).frame, { x: 10, y: 20, width: 300, height: 200 })
  t.alike(new WebView().frame, { x: 0, y: 0, width: 0, height: 0 })

  t.exception.all(() => new WebView(10, 20), TypeError)
  t.exception.all(() => new WebView(10, 20, 300, '200'), TypeError)
})

test('a web view is made with a configuration', (t) => {
  const configuration = new WebViewConfiguration()

  configuration.applicationNameForUserAgent = 'Test/1.0'
  configuration.suppressesIncrementalRendering = true

  const webView = new WebView(0, 0, 100, 100, configuration)

  t.is(webView.configuration.applicationNameForUserAgent, 'Test/1.0')
  t.is(webView.configuration.suppressesIncrementalRendering, true)
  t.not(webView.configuration, configuration, 'a copy')

  t.is(new WebView().configuration.suppressesIncrementalRendering, false, 'the default')

  t.exception.all(() => new WebView(0, 0, 100, 100, null), TypeError)
  t.exception.all(() => {
    configuration.applicationNameForUserAgent = 5
  }, TypeError)
})

test('a frame must have every field', (t) => {
  const webView = new WebView()

  webView.frame = { x: 1, y: 2, width: 3, height: 4 }

  t.alike(webView.frame, { x: 1, y: 2, width: 3, height: 4 })
  t.exception.all(() => {
    webView.frame = { width: 3, height: 4 }
  }, TypeError)
})

test('loading returns the navigation', (t) => {
  const webView = new WebView()

  t.ok(webView.loadHTMLString('<p>Hello</p>', null) instanceof Navigation, 'HTML')
  t.ok(
    webView.loadHTMLString('<p>Hello</p>', 'https://example.com') instanceof Navigation,
    'HTML with a base'
  )
  t.ok(
    webView.loadRequest(URLRequest.requestWithURL('https://example.com')) instanceof Navigation,
    'request'
  )
  t.is(webView.stopLoading(), webView, 'stopping returns the view')
})

test('loading takes only a request and a URL', (t) => {
  const webView = new WebView()

  t.exception.all(() => webView.loadRequest('https://example.com'), TypeError)
  t.exception.all(() => webView.loadRequest(null), TypeError)
  t.exception.all(() => webView.loadHTMLString(5, null), TypeError)
  t.exception.all(() => webView.loadHTMLString('<p>Hello</p>', 'not a url'))
  t.exception.all(() => webView.loadHTMLString('<p>Hello</p>'), TypeError)
})

test('a navigation cannot be created', (t) => {
  t.exception.all(() => new Navigation(), TypeError)
})

test('a web view is inspectable', (t) => {
  const webView = new WebView()

  webView.inspectable = true
  t.is(webView.inspectable, true)

  webView.inspectable = false
  t.is(webView.inspectable, false)

  t.exception.all(() => {
    webView.inspectable = 1
  }, TypeError)
})

test('the application name for the user agent can be null', (t) => {
  const configuration = new WebViewConfiguration()

  configuration.applicationNameForUserAgent = 'Test/1.0'
  configuration.applicationNameForUserAgent = null

  t.is(configuration.applicationNameForUserAgent, null)
  t.exception.all(() => {
    configuration.applicationNameForUserAgent = undefined
  }, TypeError)
})

test('suppressing incremental rendering takes a boolean', (t) => {
  const configuration = new WebViewConfiguration()

  t.exception.all(() => {
    configuration.suppressesIncrementalRendering = 1
  }, TypeError)
})

test('a web view has a Core Animation layer', (t) => {
  const webView = new WebView()

  t.ok(webView.layer instanceof CoreAnimationLayer)
  t.is(webView.layer, webView.layer, 'the same wrapper')
})

test('reloading returns the navigation or null', (t) => {
  const webView = new WebView()

  webView.loadHTMLString('<p>Hello</p>', null)

  for (const navigation of [webView.reload(), webView.reloadFromOrigin()]) {
    t.ok(navigation === null || navigation instanceof Navigation)
  }
})

test('removing a web view from its superview returns the view', (t) => {
  const webView = new WebView()

  t.is(webView.removeFromSuperview(), webView)
})

test('a web view method takes only a web view', (t) => {
  t.exception.all(() => WebView.prototype.reload.call(new WebViewConfiguration()), TypeError)
})

test('the application name keeps an unpaired surrogate', (t) => {
  const configuration = new WebViewConfiguration()

  configuration.applicationNameForUserAgent = 'a\ud800b'

  t.is(configuration.applicationNameForUserAgent, 'a\ud800b')
})
