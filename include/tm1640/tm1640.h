/*
 * Header for the TM1640 LED Matrix driver. IC level API: 16 grids × 8 segments.
 */

#ifndef TM1640_TM1640_H_
#define TM1640_TM1640_H_

#include <zephyr/device.h>
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* TM1640 has 16 grids aka segments */
#define TM1640_NUM_GRIDS      16

/* Max brightness 0-7 */
#define TM1640_BRIGHTNESS_MAX 7

/*
 * Turn on display at the currently set brightness level
 */
int tm1640_display_on(const struct device *dev);

/*
 * Turn off the display and preserves segment data in internal RAM
 */
int tm1640_display_off(const struct device *dev);

/*
 * Set brightness 0 to 7
 * Maps to duty cycle (0 = 1/16, up to 7 = 14/16 pulse width)
 * Takes effect immediately if display on
 */
int tm1640_set_brightness(const struct device *dev, uint8_t level);

/*
 * Write segment data using auto increment starting at Grid 1 (0xC0)
 * Writes up to 16 bytes. If len < 16, it auto fills the rest with 0s
 */
int tm1640_write(const struct device *dev, const uint8_t *data, size_t len);

/*
 * Clear all grids writes 0s
 */
int tm1640_clear(const struct device *dev);

#ifdef __cplusplus
}
#endif

#endif
