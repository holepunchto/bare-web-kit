#import <assert.h>
#import <bare.h>
#import <js.h>

#import <WebKit/WebKit.h>

#import "bridging.h"

static js_value_t *
bare_web_kit_web_view_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 5;
  js_value_t *argv[5];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 5);

  double x, y, width, height;
  if (!bare_web_kit__read_double(env, argv[0], "x", &x)) return NULL;
  if (!bare_web_kit__read_double(env, argv[1], "y", &y)) return NULL;
  if (!bare_web_kit__read_double(env, argv[2], "width", &width)) return NULL;
  if (!bare_web_kit__read_double(env, argv[3], "height", &height)) return NULL;

  js_value_t *result;

  void *configuration;
  if (bare_foundation_read_type(env, registry, argv[4], "configuration", [WKWebViewConfiguration class], &configuration) < 0) return NULL;

  @autoreleasepool {
    WKWebView *handle = [[[WKWebView alloc]
      initWithFrame:CGRectMake(x, y, width, height)
      configuration:(__bridge WKWebViewConfiguration *) configuration] autorelease];

    result = bare_foundation_bridge(env, registry, handle);
  }

  return result;
}

static js_value_t *
bare_web_kit_web_view_inspectable(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "handle", [WKWebView class], &handle) < 0) return NULL;

  js_value_t *result = NULL;

  @autoreleasepool {
    WKWebView *web_view = (__bridge WKWebView *) handle;

    if (@available(macOS 13.3, iOS 16.4, *)) {
      if (argc == 1) {
        err = js_get_boolean(env, web_view.inspectable, &result);
        assert(err == 0);
      } else {
        bool inspectable;
        if (!bare_web_kit__read_bool(env, argv[1], "inspectable", &inspectable)) return NULL;

        web_view.inspectable = inspectable;
      }
    } else {
      err = js_throw_error(env, NULL, "inspectable requires macOS 13.3 or iOS 16.4");
      assert(err == 0);

      return NULL;
    }
  }

  return result;
}

static js_value_t *
bare_web_kit_web_view_frame(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 5;
  js_value_t *argv[5];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1 || argc == 5);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "handle", [WKWebView class], &handle) < 0) return NULL;

  js_value_t *result = NULL;

  @autoreleasepool {
    WKWebView *web_view = (__bridge WKWebView *) handle;

    if (argc == 1) {
      result = bare_web_kit__from_rect(env, web_view.frame);
    } else {
      double x, y, width, height;

      if (!bare_web_kit__read_double(env, argv[1], "x", &x)) return NULL;
      if (!bare_web_kit__read_double(env, argv[2], "y", &y)) return NULL;
      if (!bare_web_kit__read_double(env, argv[3], "width", &width)) return NULL;
      if (!bare_web_kit__read_double(env, argv[4], "height", &height)) return NULL;

      web_view.frame = CGRectMake(x, y, width, height);
    }
  }

  return result;
}

static js_value_t *
bare_web_kit_web_view_remove_from_superview(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "handle", [WKWebView class], &handle) < 0) return NULL;

  @autoreleasepool {
    WKWebView *web_view = (__bridge WKWebView *) handle;

    [web_view removeFromSuperview];
  }

  return NULL;
}

static js_value_t *
bare_web_kit_web_view_load_request(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 2);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "handle", [WKWebView class], &handle) < 0) return NULL;

  void *request;
  if (bare_foundation_read_type(env, registry, argv[1], "request", [NSURLRequest class], &request) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    WKWebView *web_view = (__bridge WKWebView *) handle;

    result = bare_foundation_bridge(env, registry, [web_view loadRequest:(__bridge NSURLRequest *) request]);
  }

  return result;
}

static js_value_t *
bare_web_kit_web_view_load_html_string(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 3;
  js_value_t *argv[3];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 3);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "handle", [WKWebView class], &handle) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    NSString *string;
    if (!bare_web_kit__read_string(env, argv[1], "string", &string)) return NULL;

    NSURL *base_url;
    if (!bare_web_kit__read_nullable_url(env, argv[2], "baseURL", &base_url)) return NULL;

    WKWebView *web_view = (__bridge WKWebView *) handle;

    result = bare_foundation_bridge(env, registry, [web_view loadHTMLString:string baseURL:base_url]);
  }

  return result;
}

static js_value_t *
bare_web_kit_web_view_reload(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "handle", [WKWebView class], &handle) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    WKWebView *web_view = (__bridge WKWebView *) handle;

    result = bare_foundation_bridge(env, registry, [web_view reload]);
  }

  return result;
}

static js_value_t *
bare_web_kit_web_view_reload_from_origin(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "handle", [WKWebView class], &handle) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    WKWebView *web_view = (__bridge WKWebView *) handle;

    result = bare_foundation_bridge(env, registry, [web_view reloadFromOrigin]);
  }

  return result;
}

static js_value_t *
bare_web_kit_web_view_stop_loading(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "handle", [WKWebView class], &handle) < 0) return NULL;

  @autoreleasepool {
    WKWebView *web_view = (__bridge WKWebView *) handle;

    [web_view stopLoading];
  }

  return NULL;
}

// The layer is a Core Animation object, which crosses as a tag for
// `bare-core-animation` to wrap.
static js_value_t *
bare_web_kit_web_view_layer(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "handle", [WKWebView class], &handle) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    result = bare_foundation_bridge(env, registry, ((__bridge WKWebView *) handle).layer);
  }

  return result;
}

// A copy of the configuration, as WebKit returns.
static js_value_t *
bare_web_kit_web_view_configuration(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "handle", [WKWebView class], &handle) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    result = bare_foundation_bridge(env, registry, ((__bridge WKWebView *) handle).configuration);
  }

  return result;
}
