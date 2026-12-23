/*
 * The central computes WPM; the peripheral displays it. A global-locality
 * behavior carries the value across the split, once per WPM change (<= 1 Hz).
 */

#define DT_DRV_COMPAT zmk_behavior_wpm_relay

#include <zephyr/device.h>
#include <drivers/behavior.h>
#include <zmk/behavior.h>

#include "wpm_relay.h"

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

static int wpm_relay_init(const struct device *dev) { return 0; }

static int wpm_relay_pressed(struct zmk_behavior_binding *binding,
                             struct zmk_behavior_binding_event event) {
#if IS_ENABLED(CONFIG_ZMK_SPLIT) && !IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL)
    screen_peripheral_set_wpm(binding->param1);
#endif
    return ZMK_BEHAVIOR_OPAQUE;
}

static int wpm_relay_released(struct zmk_behavior_binding *binding,
                              struct zmk_behavior_binding_event event) {
    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api wpm_relay_api = {
    .locality = BEHAVIOR_LOCALITY_GLOBAL,
    .binding_pressed = wpm_relay_pressed,
    .binding_released = wpm_relay_released,
};

BEHAVIOR_DT_INST_DEFINE(0, wpm_relay_init, NULL, NULL, NULL, POST_KERNEL,
                        CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &wpm_relay_api);

#if IS_ENABLED(CONFIG_ZMK_SPLIT) && IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL)

#include <zephyr/kernel.h>
#include <zmk/event_manager.h>
#include <zmk/events/wpm_state_changed.h>

static int wpm_relay_listener(const zmk_event_t *eh) {
    const struct zmk_wpm_state_changed *ev = as_zmk_wpm_state_changed(eh);
    if (ev == NULL) {
        return ZMK_EV_EVENT_BUBBLE;
    }

    struct zmk_behavior_binding binding = {
        .behavior_dev = DEVICE_DT_NAME(DT_DRV_INST(0)),
        .param1 = ev->state,
    };
    struct zmk_behavior_binding_event event = {
        .position = 0,
        .timestamp = k_uptime_get(),
    };
    zmk_behavior_invoke_binding(&binding, event, true);

    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(wpm_relay, wpm_relay_listener);
ZMK_SUBSCRIPTION(wpm_relay, zmk_wpm_state_changed);

#endif /* central */

#endif /* DT_HAS_COMPAT_STATUS_OKAY */
