# bare-web-kit

WebKit for Bare on macOS and iOS. It gives you a web view that you can put in a window next to your other views.

The web view works with views from other addons, such as `bare-app-kit` on macOS and `bare-ui-kit` on iOS. Each API maps to one WebKit API under the same name, as [`docs/conventions.md`](docs/conventions.md) describes.

```
npm i bare-web-kit
```

## Usage

```js
const { Window } = require('bare-app-kit')
const { URLRequest } = require('bare-foundation')
const { WebView } = require('bare-web-kit')

const window = new Window(
  0,
  0,
  800,
  600,
  Window.StyleMask.Titled,
  Window.BackingStoreType.Buffered,
  false
)

const webView = new WebView(0, 0, 800, 600)

window.contentView.addSubview(webView)
window.makeKeyAndOrderFront()

webView.loadRequest(URLRequest.requestWithURL('https://example.com'))
```

To show HTML of your own, pass the URL that relative links resolve against, or `null` for none:

```js
webView.loadHTMLString('<h1>Hello</h1>', null)
```

## License

Apache-2.0
