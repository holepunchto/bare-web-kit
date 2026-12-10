#import <assert.h>
#import <js.h>

#import <WebKit/WebKit.h>

#import "bridging.h"

static js_value_t *
bare_web_kit_web_view_configuration_init(js_env_t *env, js_callback_info_t *info) {
  int err;

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, NULL, NULL, NULL, (void **) &registry);
  assert(err == 0);

  js_value_t *result;

  @autoreleasepool {
    result = bare_foundation_bridge(env, registry, [[[WKWebViewConfiguration alloc] init] autorelease]);
  }

  return result;
}

static js_value_t *
bare_web_kit_web_view_configuration_application_name_for_user_agent(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "handle", [WKWebViewConfiguration class], &handle) < 0) return NULL;

  js_value_t *result = NULL;

  @autoreleasepool {
    WKWebViewConfiguration *configuration = (__bridge WKWebViewConfiguration *) handle;

    if (argc == 1) {
      result = bare_foundation_from_string(env, configuration.applicationNameForUserAgent);
    } else {
      js_value_type_t type;
      err = js_typeof(env, argv[1], &type);
      assert(err == 0);

      NSString *name = nil;

      if (type != js_null && !bare_web_kit__read_string(env, argv[1], "applicationNameForUserAgent", &name)) return NULL;

      configuration.applicationNameForUserAgent = name;
    }
  }

  return result;
}

static js_value_t *
bare_web_kit_web_view_configuration_suppresses_incremental_rendering(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1 || argc == 2);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "handle", [WKWebViewConfiguration class], &handle) < 0) return NULL;

  WKWebViewConfiguration *configuration = (__bridge WKWebViewConfiguration *) handle;

  js_value_t *result = NULL;

  if (argc == 1) {
    err = js_get_boolean(env, configuration.suppressesIncrementalRendering, &result);
    assert(err == 0);
  } else {
    bool suppresses;
    if (!bare_web_kit__read_bool(env, argv[1], "suppressesIncrementalRendering", &suppresses)) return NULL;

    configuration.suppressesIncrementalRendering = suppresses;
  }

  return result;
}
