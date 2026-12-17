#pragma once

#define PIXEL_PIN           4
#define NUM_PIXELS          6
#define NUM_PRESETS         9

#define DEFAULT_BRIGHTNESS  100   // Percent, used when the light is plugged in
#define FRAME_MS            20    // How often the LEDs are refreshed

// Range of the speed slider on the webpage (time between steps)
#define SPEED_MIN_MS        10    // Fastest
#define SPEED_MAX_MS        500   // Slowest
