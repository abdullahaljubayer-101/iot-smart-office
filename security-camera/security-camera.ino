// ESP32-CAM (AI Thinker): live video in your browser, with a light for the dark.

#include <WiFi.h>
#include <esp_camera.h>
#include <esp_http_server.h>

#include "page.h"
#include "wifi_settings.h"

const uint8_t LIGHT_PIN = 4;

void setup() {
  Serial.begin(115200);
  pinMode(LIGHT_PIN, OUTPUT);
  digitalWrite(LIGHT_PIN, LOW);

  if (!startCamera()) {
    Serial.println("The camera did not start. Check the ribbon cable, then press reset.");
    return;
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_NAME, WIFI_PASSWORD);
  WiFi.setSleep(false);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  startServers();
  Serial.print("\nOpen this address in your browser: http://");
  Serial.println(WiFi.localIP());
}

void loop() {
  delay(1000);
}

bool startCamera() {
  camera_config_t config = {};
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = 5;
  config.pin_d1 = 18;
  config.pin_d2 = 19;
  config.pin_d3 = 21;
  config.pin_d4 = 36;
  config.pin_d5 = 39;
  config.pin_d6 = 34;
  config.pin_d7 = 35;
  config.pin_xclk = 0;
  config.pin_pclk = 22;
  config.pin_vsync = 25;
  config.pin_href = 23;
  config.pin_sccb_sda = 26;
  config.pin_sccb_scl = 27;
  config.pin_pwdn = 32;
  config.pin_reset = -1;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.jpeg_quality = 12;

  // The extra memory on the board leaves room for a bigger, smoother picture.
  const bool extraMemory = psramFound();
  config.frame_size = extraMemory ? FRAMESIZE_VGA : FRAMESIZE_QVGA;
  config.fb_location = extraMemory ? CAMERA_FB_IN_PSRAM : CAMERA_FB_IN_DRAM;
  config.fb_count = extraMemory ? 2 : 1;
  config.grab_mode = extraMemory ? CAMERA_GRAB_LATEST : CAMERA_GRAB_WHEN_EMPTY;

  return esp_camera_init(&config) == ESP_OK;
}

esp_err_t sendPage(httpd_req_t *request) {
  httpd_resp_set_type(request, "text/html");
  return httpd_resp_send(request, PAGE, HTTPD_RESP_USE_STRLEN);
}

esp_err_t lightOn(httpd_req_t *request) {
  digitalWrite(LIGHT_PIN, HIGH);
  return httpd_resp_sendstr(request, "on");
}

esp_err_t lightOff(httpd_req_t *request) {
  digitalWrite(LIGHT_PIN, LOW);
  return httpd_resp_sendstr(request, "off");
}

// Sends one photo after another until the browser leaves.
esp_err_t sendVideo(httpd_req_t *request) {
  httpd_resp_set_type(request, "multipart/x-mixed-replace;boundary=frame");

  esp_err_t result = ESP_OK;
  while (result == ESP_OK) {
    camera_fb_t *photo = esp_camera_fb_get();
    if (!photo) return ESP_FAIL;

    char header[96];
    const int length = snprintf(header, sizeof(header),
                                "\r\n--frame\r\nContent-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n", (unsigned)photo->len);
    result = httpd_resp_send_chunk(request, header, length);
    if (result == ESP_OK) result = httpd_resp_send_chunk(request, (const char *)photo->buf, photo->len);
    esp_camera_fb_return(photo);
  }
  return result;
}

void addRoute(httpd_handle_t server, const char *path, httpd_method_t method, esp_err_t (*handler)(httpd_req_t *)) {
  httpd_uri_t route = {};
  route.uri = path;
  route.method = method;
  route.handler = handler;
  httpd_register_uri_handler(server, &route);
}

// The video never ends, so it gets its own server and the light button keeps working.
void startServers() {
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  httpd_handle_t pageServer = nullptr;
  httpd_handle_t videoServer = nullptr;

  if (httpd_start(&pageServer, &config) == ESP_OK) {
    addRoute(pageServer, "/", HTTP_GET, sendPage);
    addRoute(pageServer, "/light/on", HTTP_POST, lightOn);
    addRoute(pageServer, "/light/off", HTTP_POST, lightOff);
  }

  config.server_port = 81;
  config.ctrl_port += 1;
  if (httpd_start(&videoServer, &config) == ESP_OK) {
    addRoute(videoServer, "/video", HTTP_GET, sendVideo);
  }
}
