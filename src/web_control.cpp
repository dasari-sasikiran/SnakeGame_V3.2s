#include "web_control.h"
#include "config.h"
#include "game.h"
#include "display.h"

#include <ESP8266WiFi.h>
#include <ESPAsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <LittleFS.h>

// WiFi credentials (original names)
const char *ssid = "dasari's Galaxy F41";
const char *password = "gfes5803";

// websocket flags
volatile bool ws_needBeep = false;
volatile bool ws_needRedraw = false;
volatile bool ws_needRestart = false;
volatile int ws_setDirection = -1;
volatile bool ws_togglePause = false;
volatile bool ws_toggleSound = false;

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

void wsCleanupClients() {
  ws.cleanupClients();
}

void notifyClients(const String &msg)
{
  ws.textAll(msg);
}

// forward decls
static void handleIWebSocketMessage(void *arg, uint8_t *data, size_t len);

void onEvent(AsyncWebSocket *serverPtr, AsyncWebSocketClient *client,
             AwsEventType type, void *arg, uint8_t *data, size_t len)
{
  switch (type)
  {
  case WS_EVT_CONNECT:
    Serial.printf("Client #%u connected from %s\n", client->id(), client->remoteIP().toString().c_str());
    break;
  case WS_EVT_DISCONNECT:
    Serial.printf("Client #%u disconnected\n", client->id());
    break;
  case WS_EVT_DATA:
    handleIWebSocketMessage(arg, data, len);
    break;
  case WS_EVT_PONG:
  case WS_EVT_ERROR:
    break;
  }
}

void handleIWebSocketMessage(void *arg, uint8_t *data, size_t len)
{
  AwsFrameInfo *info = (AwsFrameInfo *)arg;
  if (!info)
    return;
  if (!(info->final && info->index == 0 && info->len == len && info->opcode == WS_TEXT))
    return;

  const size_t MAX_MSG_LEN = 60;
  if (len == 0 || len > MAX_MSG_LEN)
  {
    Serial.printf("WS: ignored (len=%u)\n", (unsigned)len);
    return;
  }

  char buf[MAX_MSG_LEN + 1];
  memcpy(buf, data, len);
  buf[len] = '\0';
  String msg = String(buf);

  Serial.printf("WS RX: %s\n", msg.c_str());

  if (msg.equals("UP_HIGH") && direction != 2)
    ws_setDirection = 0;
  else if (msg.equals("DOWN_HIGH") && direction != 0)
    ws_setDirection = 2;
  else if (msg.equals("LEFT_HIGH") && direction != 1)
    ws_setDirection = 3;
  else if (msg.equals("RIGHT_HIGH") && direction != 3)
    ws_setDirection = 1;
  else if (msg.equals("PAUSE_PLAY"))
    ws_togglePause = true;
  else if (msg.equals("RESTART"))
    ws_needRestart = true;
  else if (msg.equals("MUTE"))
    ws_toggleSound = true;

  if (ws_setDirection >= 0 || ws_togglePause || ws_toggleSound)
  {
    ws_needBeep = true;
    ws_needRedraw = true;
  }
}

void initFS()
{
  if (!LittleFS.begin())
  {
    Serial.println("LittleFS mount failed");
  }
  else
  {
    Serial.println("LittleFS mounted");
  }
}

void initWiFi()
{
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void initWebSocket()
{
  ws.onEvent(onEvent);
  server.addHandler(&ws);
}

void initWebServer()
{
  // serve files from LittleFS
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request)
            { request->send(LittleFS, "/index.html", String(), false); });
  server.serveStatic("/", LittleFS, "/");
  server.begin();
  Serial.println("Server started");
}