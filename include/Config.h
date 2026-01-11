// ============================================================================
// CuteBot - Configuration
// ============================================================================
// Edit this file to configure your CuteBot!
// ============================================================================

#ifndef CONFIG_H
#define CONFIG_H

// ============================================================================
// WiFi Settings
// ============================================================================
#define WIFI_SSID "Bhavya"        // Your WiFi network name
#define WIFI_PASSWORD "bhaVYA@02" // Your WiFi password

// ============================================================================
// Display Settings
// ============================================================================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define SCREEN_ADDRESS 0x3C // I2C address (usually 0x3C or 0x3D)
#define OLED_RESET -1       // Reset pin (-1 if not used)

// ============================================================================
// Expression Settings
// ============================================================================
#define BLINK_MIN_MS 2500  // Minimum time between blinks (ms)
#define BLINK_MAX_MS 5000  // Maximum time between blinks (ms)
#define IDLE_BEHAVIOR true // Enable random blinks when idle

// ============================================================================
// Touch Sensor Settings (for TTP223 or similar digital touch modules)
// ============================================================================
#define TOUCH_PIN D0       // Touch sensor pin (GPIO2 on XIAO ESP32-C3)
#define TOUCH_DEBOUNCE 300 // Debounce time in ms

// ============================================================================
// Servo Settings (4 legs)
// ============================================================================
#define SERVO_FL_PIN D1 // Front Left leg  (GPIO3)
#define SERVO_FR_PIN D2 // Front Right leg (GPIO4)
#define SERVO_BL_PIN D3 // Back Left leg   (GPIO5)
#define SERVO_BR_PIN D8 // Back Right leg  (GPIO9)

// Servo angle limits (adjust based on your leg design)
#define SERVO_MIN_ANGLE 0
#define SERVO_MAX_ANGLE 180
#define SERVO_CENTER 90 // Neutral standing position

// Movement speed (lower = slower)
#define SERVO_SPEED 15 // Delay between angle steps (ms)

// ============================================================================
// Servo Calibration Offsets
// ============================================================================
// If a servo is off-center at 90°, add/subtract offset here
// Positive = shift clockwise, Negative = shift counter-clockwise
#define SERVO_FL_OFFSET 0 // Front Left offset
#define SERVO_FR_OFFSET 0 // Front Right offset
#define SERVO_BL_OFFSET 0 // Back Left offset
#define SERVO_BR_OFFSET 0 // Back Right offset

// If a servo moves in the wrong direction, set to true to invert
#define SERVO_FL_INVERT false // Front left
#define SERVO_FR_INVERT false // Front right
#define SERVO_BL_INVERT true  // Back left (inverted)
#define SERVO_BR_INVERT false // Back right

// ============================================================================
// Web Server Settings
// ============================================================================
#define WEB_SERVER_PORT 80 // HTTP port

// ============================================================================
// Pet Behavior Settings
// ============================================================================
// Need decay/growth rates (per second)
#define PET_HAPPINESS_DECAY 0.5f // Happiness drops slowly
#define PET_BOREDOM_RATE 0.8f    // Boredom increases moderately
#define PET_ATTENTION_RATE 0.6f  // Attention need grows
#define PET_ENERGY_REGEN 0.3f    // Energy recovers slowly

// Action timing (milliseconds)
#define PET_ACTION_INTERVAL 4000       // Time between autonomous actions
#define PET_RANDOM_EVENT_INTERVAL 8000 // Time between random event checks
#define PET_RANDOM_EVENT_CHANCE 40     // Percent chance of random event

#endif // CONFIG_H
