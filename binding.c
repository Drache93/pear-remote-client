#include "build/_bare/node_modules/bare-headers/include/js.h"
#include <ApplicationServices/ApplicationServices.h>
#include <CoreGraphics/CGRemoteOperation.h>
#include <assert.h>
#include <bare.h>
#include <js.h>
#include <utf.h>

static js_value_t *
bare_mouse_move(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, NULL, NULL);
  assert(err == 0);

  assert(argc == 2);

  double x_pos;
  err = js_get_value_double(env, argv[0], &x_pos);
  assert(err == 0);

  double y_pos;
  err = js_get_value_double(env, argv[1], &y_pos);
  assert(err == 0);

  CGEventRef move = CGEventCreateMouseEvent(
    NULL, kCGEventMouseMoved, CGPointMake(x_pos, y_pos), kCGMouseButtonLeft
  );
  CGEventPost(kCGHIDEventTap, move);
  CFRelease(move);

  return NULL;
}

static js_value_t *
bare_mouse_down(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, NULL, NULL);
  assert(err == 0);

  assert(argc == 2);

  double x_pos;
  err = js_get_value_double(env, argv[0], &x_pos);
  assert(err == 0);

  double y_pos;
  err = js_get_value_double(env, argv[1], &y_pos);
  assert(err == 0);

  CGEventRef click_down =
    CGEventCreateMouseEvent(NULL, kCGEventLeftMouseDown, CGPointMake(x_pos, y_pos), kCGMouseButtonLeft);

  CGEventPost(kCGHIDEventTap, click_down);
  CFRelease(click_down);

  return NULL;
}

static js_value_t *
bare_mouse_up(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  err = js_get_callback_info(env, info, &argc, argv, NULL, NULL);
  assert(err == 0);

  assert(argc == 2);

  double x_pos;
  err = js_get_value_double(env, argv[0], &x_pos);
  assert(err == 0);

  double y_pos;
  err = js_get_value_double(env, argv[1], &y_pos);
  assert(err == 0);

  CGEventRef click_up = CGEventCreateMouseEvent(
    NULL, kCGEventLeftMouseUp, CGPointMake(x_pos, y_pos), kCGMouseButtonLeft
  );

  CGEventPost(kCGHIDEventTap, click_up);
  CFRelease(click_up);

  return NULL;
}

static js_value_t *
bare_key_press(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  err = js_get_callback_info(env, info, &argc, argv, NULL, NULL);
  assert(err == 0);

  assert(argc == 1);

  uint32 key_code;
  err = js_get_value_uint32(env, argv[0], &key_code);
  assert(err == 0);

  CGEventRef down = CGEventCreateKeyboardEvent(NULL, (CGKeyCode) key_code, true);
  CGEventRef up = CGEventCreateKeyboardEvent(NULL, (CGKeyCode) key_code, false);
  CGEventPost(kCGHIDEventTap, down);
  CGEventPost(kCGHIDEventTap, up);
  CFRelease(down);
  CFRelease(up);

  return NULL;
}

static js_value_t *
bare_addon_exports(js_env_t *env, js_value_t *exports) {
  int err;

#define V(name, fn) \
  { \
    js_value_t *val; \
    err = js_create_function(env, name, -1, fn, NULL, &val); \
    assert(err == 0); \
    err = js_set_named_property(env, exports, name, val); \
    assert(err == 0); \
  }

  V("mouseMove", bare_mouse_move)
  V("mouseUp", bare_mouse_up)
  V("mouseDown", bare_mouse_down)
  V("keyPress", bare_key_press)
#undef V

  return exports;
}

BARE_MODULE(bare_addon, bare_addon_exports)
