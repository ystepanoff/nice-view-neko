#pragma once

#include <stdint.h>

#if IS_ENABLED(CONFIG_ZMK_SPLIT) && !IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL)
/* Called on the peripheral with each WPM value received from the central. */
void screen_peripheral_set_wpm(uint8_t wpm);
#endif
