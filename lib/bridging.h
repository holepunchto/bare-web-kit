#import <assert.h>
#import <js.h>
#import <stdlib.h>
#import <utf.h>

#import <Foundation/Foundation.h>

#import "registry.h"

static bool
bare_web_kit__read_bool(js_env_t *env, js_value_t *value, const char *name, bool *result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type != js_boolean) {
    err = js_throw_type_errorf(env, NULL, "Expected a boolean for '%s'", name);
    assert(err == 0);

    return false;
  }

  err = js_get_value_bool(env, value, result);
  assert(err == 0);

  return true;
}

static bool
bare_web_kit__read_string(js_env_t *env, js_value_t *value, const char *name, NSString **result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type != js_string) {
    err = js_throw_type_errorf(env, NULL, "Expected a string for '%s'", name);
    assert(err == 0);

    return false;
  }

  size_t len;
  err = js_get_value_string_utf8(env, value, NULL, 0, &len);
  assert(err == 0);

  utf8_t *data = malloc(len + 1);

  err = js_get_value_string_utf8(env, value, data, len + 1, NULL);
  assert(err == 0);

  *result = [[[NSString alloc] initWithBytesNoCopy:data length:len encoding:NSUTF8StringEncoding freeWhenDone:YES] autorelease];

  return true;
}

// A URL, or `nil` for `null` and `undefined`. JavaScript has already checked the
// URL, so it parses.
static bool
bare_web_kit__read_nullable_url(js_env_t *env, js_value_t *value, const char *name, NSURL **result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type == js_null || type == js_undefined) {
    *result = nil;

    return true;
  }

  NSString *string;
  if (!bare_web_kit__read_string(env, value, name, &string)) return false;

  *result = [NSURL URLWithString:string];

  return true;
}

static bool
bare_web_kit__read_double(js_env_t *env, js_value_t *value, const char *name, double *result) {
  int err;

  js_value_type_t type;
  err = js_typeof(env, value, &type);
  assert(err == 0);

  if (type != js_number) {
    err = js_throw_type_errorf(env, NULL, "Expected a number for '%s'", name);
    assert(err == 0);

    return false;
  }

  err = js_get_value_double(env, value, result);
  assert(err == 0);

  return true;
}

static js_value_t *
bare_web_kit__from_rect(js_env_t *env, CGRect rect) {
  int err;

  js_value_t *result;
  err = js_create_object(env, &result);
  assert(err == 0);

#define V(name, n) \
  { \
    js_value_t *val; \
    err = js_create_double(env, n, &val); \
    assert(err == 0); \
    err = js_set_named_property(env, result, name, val); \
    assert(err == 0); \
  }

  V("x", rect.origin.x)
  V("y", rect.origin.y)
  V("width", rect.size.width)
  V("height", rect.size.height)
#undef V

  return result;
}
