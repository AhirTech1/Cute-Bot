// ============================================================================
// CuteBot - Web Controller Implementation
// ============================================================================

#include "WebController.h"

WebController::WebController(uint16_t port)
    : _server(port), _connected(false) {}

bool WebController::begin(const char *ssid, const char *password) {
  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nWiFi connection failed!");
    _connected = false;
    return false;
  }

  Serial.println("\nWiFi connected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  _server.on("/", HTTP_GET, [this]() { handleRoot(); });
  _server.on("/mood", HTTP_GET, [this]() { handleSetMood(); });
  _server.on("/movement", HTTP_GET, [this]() { handleSetMovement(); });
  _server.onNotFound([this]() { handleNotFound(); });

  _server.begin();
  _connected = true;
  return true;
}

void WebController::handleClient() {
  if (_connected)
    _server.handleClient();
}

String WebController::getIPAddress() const {
  return _connected ? WiFi.localIP().toString() : "Not connected";
}

bool WebController::isConnected() const {
  return _connected && WiFi.status() == WL_CONNECTED;
}

void WebController::handleRoot() { _server.send(200, "text/html", getHTML()); }

void WebController::handleSetMood() {
  if (_server.hasArg("type")) {
    String type = _server.arg("type");

    if (type == "normal")
      face.setMood(Mood::NORMAL);
    else if (type == "happy")
      face.setMood(Mood::HAPPY);
    else if (type == "sad")
      face.setMood(Mood::SAD);
    else if (type == "angry")
      face.setMood(Mood::ANGRY);
    else if (type == "excited")
      face.setMood(Mood::EXCITED);
    else if (type == "surprised")
      face.setMood(Mood::SURPRISED);
    else if (type == "sleepy")
      face.setMood(Mood::SLEEPY);
    else if (type == "wink_left")
      face.setMood(Mood::WINK_LEFT);
    else if (type == "wink_right")
      face.setMood(Mood::WINK_RIGHT);
    else if (type == "look_left")
      face.setMood(Mood::LOOK_LEFT);
    else if (type == "look_right")
      face.setMood(Mood::LOOK_RIGHT);
    else if (type == "look_up")
      face.setMood(Mood::LOOK_UP);
    else if (type == "look_down")
      face.setMood(Mood::LOOK_DOWN);
    else if (type == "blink")
      face.blink();

    _server.send(200, "application/json", "{\"ok\":true}");
  } else {
    _server.send(400, "application/json", "{\"error\":\"missing type\"}");
  }
}

void WebController::handleSetMovement() {
  if (_server.hasArg("type")) {
    String type = _server.arg("type");

    if (type == "stand")
      legs.stand();
    else if (type == "sit")
      legs.sit();
    else if (type == "wiggle")
      legs.wiggle();
    else if (type == "shake")
      legs.shake();
    else if (type == "wave")
      legs.wave();
    else if (type == "stretch")
      legs.stretch();
    else if (type == "tilt_left")
      legs.tiltLeft();
    else if (type == "tilt_right")
      legs.tiltRight();
    else if (type == "bow")
      legs.bow();
    else if (type == "dance")
      legs.dance();
    else if (type == "walk")
      legs.walkForward(2);

    _server.send(200, "application/json", "{\"ok\":true}");
  } else {
    _server.send(400, "application/json", "{\"error\":\"missing type\"}");
  }
}

void WebController::handleNotFound() {
  _server.send(404, "text/plain", "Not found");
}

String WebController::getHTML() {
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>CuteBot</title>";
  html += "<style>" + getCSS() + "</style>";
  html += "</head><body><div class='c'>";
  html += "<h1>CuteBot</h1>";

  // Moods section
  html += "<div class='s'>Moods</div>";
  html += "<div class='g'>";
  html += "<button onclick=\"m('normal')\">Normal</button>";
  html += "<button onclick=\"m('happy')\">Happy</button>";
  html += "<button onclick=\"m('excited')\">Excited</button>";
  html += "<button onclick=\"m('surprised')\">Surprised</button>";
  html += "</div><div class='g'>";
  html += "<button onclick=\"m('sad')\">Sad</button>";
  html += "<button onclick=\"m('angry')\">Angry</button>";
  html += "<button onclick=\"m('sleepy')\">Sleepy</button>";
  html += "<button onclick=\"m('blink')\">Blink</button>";
  html += "</div>";

  // Look section
  html += "<div class='s'>Look</div>";
  html += "<div class='d'>";
  html += "<button onclick=\"m('look_up')\">^</button>";
  html += "<div class='r'>";
  html += "<button onclick=\"m('look_left')\">&lt;</button>";
  html += "<button onclick=\"m('normal')\">o</button>";
  html += "<button onclick=\"m('look_right')\">&gt;</button>";
  html += "</div>";
  html += "<button onclick=\"m('look_down')\">v</button>";
  html += "</div>";

  // Winks
  html += "<div class='g'>";
  html += "<button onclick=\"m('wink_left')\">Wink L</button>";
  html += "<button onclick=\"m('wink_right')\">Wink R</button>";
  html += "</div>";

  // Movements section
  html += "<div class='s'>Movement</div>";
  html += "<div class='g'>";
  html += "<button onclick=\"v('stand')\">Stand</button>";
  html += "<button onclick=\"v('sit')\">Sit</button>";
  html += "<button onclick=\"v('wiggle')\">Wiggle</button>";
  html += "<button onclick=\"v('wave')\">Wave</button>";
  html += "</div><div class='g'>";
  html += "<button onclick=\"v('dance')\">Dance</button>";
  html += "<button onclick=\"v('shake')\">Shake</button>";
  html += "<button onclick=\"v('bow')\">Bow</button>";
  html += "<button onclick=\"v('walk')\">Walk</button>";
  html += "</div>";

  html += "</div>";
  html += "<script>" + getJS() + "</script>";
  html += "</body></html>";

  return html;
}

String WebController::getCSS() {
  String css = "*{margin:0;padding:0;box-sizing:border-box}";
  css += "body{font-family:system-ui;background:#1a1a2e;color:#fff;min-height:"
         "100vh}";
  css += ".c{max-width:400px;margin:0 auto;padding:16px}";
  css += "h1{text-align:center;padding:20px 0;font-size:24px}";
  css += ".s{font-size:12px;color:#888;margin:16px 0 "
         "8px;text-transform:uppercase}";
  css += ".g{display:grid;grid-template-columns:repeat(4,1fr);gap:8px;margin-"
         "bottom:8px}";
  css += "button{background:#2d3748;border:none;color:#fff;padding:14px "
         "8px;border-radius:10px;font-size:12px;cursor:pointer}";
  css += "button:active{transform:scale(.95);background:#4a5568}";
  css += ".d{display:flex;flex-direction:column;align-items:center;gap:6px;"
         "margin-bottom:16px}";
  css += ".r{display:flex;gap:6px}";
  css += ".d button{width:50px;height:50px;font-size:18px}";
  return css;
}

String WebController::getJS() {
  return "function m(t){fetch('/mood?type='+t)}function "
         "v(t){fetch('/movement?type='+t)}";
}
