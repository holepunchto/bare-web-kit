# Conventions

Each API maps to one WebKit API, under the same name, and does not combine calls or invent names. This document describes how WebKit's API is translated to JavaScript, and where it diverges.

## Classes

A class keeps its name without the `WK` prefix, so `WKWebView` is `WebView`.

```js
const { WebView } = require('bare-web-kit')
```

An object lives as long as its wrapper, or as long as WebKit holds it, so nothing that manages memory is exposed.

Every wrapper can be passed to any addon that uses `bare-foundation-registry`, and every method takes a wrapper from such an addon where WebKit takes an object. A web view is added to a view from the addon of its platform, and a request comes from `bare-foundation`.

```js
const { URLRequest } = require('bare-foundation')

window.contentView.addSubview(webView)

webView.loadRequest(URLRequest.requestWithURL('https://example.com'))
```

## Initializers

The constructor of a class is its designated initializer, with its arguments flattened as for a method, and where WebKit has `init`, the constructor takes no arguments for it.

```js
// initWithFrame:
const webView = new WebView(0, 0, 800, 600)

// init
const empty = new WebView()
```

A class that WebKit only makes itself, such as `WKNavigation`, throws a `TypeError` when constructed.

## Properties

A property keeps its name and is a JavaScript property. A property whose getter WebKit names with `is`, such as `isInspectable`, keeps the name of the property, not of the getter.

```js
webView.inspectable = true
```

A property that holds a struct, such as a `CGRect`, takes and returns a plain object with the same field names. Every field must be given, as WebKit has no partial struct.

```js
webView.frame = { x: 0, y: 0, width: 800, height: 600 }
```

## Methods

A method is named after the first part of its selector, and its arguments keep their order. The labels of the other parts are dropped.

```js
// loadHTMLString:baseURL:
webView.loadHTMLString('<h1>Hello</h1>', null)
```

Selectors that share a first part share its name only where each extends the one before it, so the shorter ones are the longer ones with trailing arguments left out. Where they branch, each branch adds the label at which it leaves the others, and the selectors along a branch share that name in the same way. Selectors count across the class, its superclasses and its subclasses, so a binding added later never renames a method. Selectors WebKit has deprecated do not count, and nor do the accessors of a property, as a property is not a method.

An argument can be left out only where WebKit has a method without it.

A method returns what WebKit returns, such as the `Navigation` that `loadRequest:` starts. An instance method that returns nothing in WebKit returns the object it was called on, so calls can be chained.

```js
const navigation = webView.loadRequest(request)

webView.stopLoading().removeFromSuperview()
```

An argument of the wrong type throws a `TypeError` before WebKit is called. That includes an object of the wrong class, and `null` where WebKit does not take `nil`, which is wherever Swift's type for it is not optional.

```js
webView.loadRequest('https://example.com') // throws
```

## Values

Values cross like this:

- `nil` is `null`, both ways.
- An `NSString` is a JavaScript string.
- An `NSURL` is a JavaScript `URL`, and a method that takes one also takes a string. A string that is not a URL throws, as `new URL()` does.

A name keeps WebKit's casing, acronyms included: `loadHTMLString` and `baseURL`.

## Divergences

Some parts of WebKit are left out:

- A web view is made with the default `WKWebViewConfiguration`, as `initWithFrame:configuration:` is not bound.
- A property that needs a newer system than the one running, such as `inspectable` before macOS 13.3 and iOS 16.4, reads as `false` and ignores what it is set to, where WebKit would not have it.
