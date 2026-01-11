// ============================================================================
// CuteBot - Web Controller
// ============================================================================
// WiFi web server for mobile control
// ============================================================================

#ifndef WEB_CONTROLLER_H
#define WEB_CONTROLLER_H

#include "Face.h"
#include "LegController.h"
#include <Arduino.h>
#include <WebServer.h>
#include <WiFi.h>


// Forward declarations
extern Face face;
extern LegController legs;

class WebController {
public:
  WebController(uint16_t port = 80);

  bool begin(const char *ssid, const char *password);
  void handleClient();
  String getIPAddress() const;
  bool isConnected() const;

private:
  WebServer _server;
  bool _connected;

  void handleRoot();
  void handleSetMood();
  void handleSetMovement();
  void handleNotFound();

  String getHTML();
  String getCSS();
  String getJS();
};

#endif
