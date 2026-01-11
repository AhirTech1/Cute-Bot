// ============================================================================
// CuteBot - Adorable Table Pet Robot
// ============================================================================
// Hardware: Seeed Studio XIAO ESP32-C3 + 0.96" SSD1306 OLED (128x64)
// Features: Procedural face + WiFi web control + Touch sensor + 4 Leg Servos
// ============================================================================

#include "Config.h"
#include "Face.h"
#include "LegController.h"
#include "PetBehavior.h"
#include "WebController.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Arduino.h>
#include <Wire.h>

// ============================================================================
// Display
// ============================================================================
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ============================================================================
// Controllers (these are extern in WebController)
// ============================================================================
Face face(display);
LegController legs;
PetBehavior pet(face, legs); // Autonomous pet behavior!
WebController webController(WEB_SERVER_PORT);

// Touch sensor state
unsigned long lastTouchTime = 0;
bool wasTouched = false;

// ============================================================================
// Boot Screen Helper
// ============================================================================
void showBootScreen(const char *line1, const char *line2 = nullptr) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  if (line2 == nullptr) {
    display.setCursor((128 - strlen(line1) * 6) / 2, 28);
    display.println(line1);
  } else {
    display.setCursor((128 - strlen(line1) * 6) / 2, 20);
    display.println(line1);
    display.setCursor((128 - strlen(line2) * 6) / 2, 36);
    display.println(line2);
  }
  display.display();
}

// ============================================================================
// Check Touch Sensor
// ============================================================================
void checkTouchSensor() {
  unsigned long currentTime = millis();
  bool isTouched = (digitalRead(TOUCH_PIN) == HIGH);

  if (isTouched && !wasTouched) {
    if (currentTime - lastTouchTime > TOUCH_DEBOUNCE) {
      // Pet gets interaction!
      pet.onInteraction();
      Serial.println("Touch! Pet happy!");
      lastTouchTime = currentTime;
    }
  }
  wasTouched = isTouched;
}

// ============================================================================
// Setup
// ============================================================================
void setup() {
  Serial.begin(115200);
  delay(100);

  Serial.println("\n=============================");
  Serial.println("     CuteBot Starting...     ");
  Serial.println("=============================\n");

  // Initialize I2C
  Wire.begin();

  // Initialize display
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("ERROR: SSD1306 allocation failed!");
    for (;;)
      ;
  }
  Serial.println("[OK] Display initialized");

  // Initialize touch pin
  pinMode(TOUCH_PIN, INPUT);
  Serial.println("[OK] Touch sensor initialized");

  // Show boot screen
  showBootScreen("CuteBot", "Starting...");
  delay(200);

  // Initialize leg servos
  legs.begin();
  legs.stand(); // Start in standing position
  Serial.println("[OK] Leg servos initialized");

  // Initialize face
  face.begin();
  face.setAnimationSpeed(6);
  Serial.println("[OK] Face initialized");

  // Show connecting screen
  showBootScreen("Connecting", "to WiFi...");

  // Connect to WiFi
  if (webController.begin(WIFI_SSID, WIFI_PASSWORD)) {
    Serial.println("[OK] WiFi connected!");
    Serial.print("Open: http://");
    Serial.println(webController.getIPAddress());

    display.clearDisplay();
    display.setCursor(35, 10);
    display.println("Connected!");
    display.setCursor((128 - webController.getIPAddress().length() * 6) / 2,
                      30);
    display.println(webController.getIPAddress());
    display.display();
    delay(2000);
  } else {
    Serial.println("[WARN] WiFi failed - offline mode");
    showBootScreen("Offline Mode");
    delay(800);
  }

  // Start with normal face
  face.setMoodInstant(Mood::NORMAL);

  Serial.println("\nCuteBot Ready!");
}

// ============================================================================
// Main Loop
// ============================================================================
void loop() {
  checkTouchSensor();
  webController.handleClient();
  pet.update(); // Autonomous behavior!
  face.update();
  legs.update();
  delay(16); // ~60fps
}