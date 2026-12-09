const test = require('brittle')
const { URLRequest } = require('bare-foundation')
const { Navigation, WebView } = require('.')

test('a web view takes a frame or none', (t) => {
  t.alike(new WebView(10, 20, 300, 200).frame, { x: 10, y: 20, width: 300, height: 200 })
  t.alike(new WebView().frame, { x: 0, y: 0, width: 0, height: 0 })

  t.exception.all(() => new WebView(10, 20), TypeError)
  t.exception.all(() => new WebView(10, 20, 300, '200'), TypeError)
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
})

test('a navigation cannot be created', (t) => {
  t.exception.all(() => new Navigation(), TypeError)
})
