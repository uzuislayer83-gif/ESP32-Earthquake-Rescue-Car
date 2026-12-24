
#include "esp_camera.h"
#include <WiFi.h>
#include <WebServer.h>
#include "esp_http_server.h"

// ==========================================
// WIFI SETTINGS
// ==========================================

const char* ssid = "Your WIFI Name";
const char* password = "Your WIFI Password";

// Main camera control server: port 80
WebServer server(80);

// Live stream server: port 81
httpd_handle_t stream_httpd = NULL;

// Latest captured photograph
uint8_t* latestPhoto = nullptr;
size_t latestPhotoLen = 0;

// ==========================================
// AI THINKER ESP32-CAM PIN CONFIGURATION
// ==========================================

#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27

#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5

#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

// ==========================================
// LIVE STREAM CONFIGURATION
// ==========================================

#define PART_BOUNDARY "123456789000000000000987654321"

static const char* STREAM_CONTENT_TYPE =
    "multipart/x-mixed-replace;boundary=" PART_BOUNDARY;

static const char* STREAM_BOUNDARY =
    "\r\n--" PART_BOUNDARY "\r\n";

static const char* STREAM_PART =
    "Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n";

// ==========================================
// LIVE STREAM HANDLER
// ==========================================

static esp_err_t streamHandler(httpd_req_t *req) {

    camera_fb_t *fb = NULL;
    esp_err_t res = ESP_OK;

    char partBuffer[64];

    res = httpd_resp_set_type(req, STREAM_CONTENT_TYPE);

    if (res != ESP_OK) {
        return res;
    }

    httpd_resp_set_hdr(
        req,
        "Access-Control-Allow-Origin",
        "*"
    );

    httpd_resp_set_hdr(
        req,
        "Cache-Control",
        "no-cache"
    );

    while (true) {

        fb = esp_camera_fb_get();

        if (!fb) {
            Serial.println("Camera frame capture failed");
            res = ESP_FAIL;
            break;
        }

        res = httpd_resp_send_chunk(
            req,
            STREAM_BOUNDARY,
            strlen(STREAM_BOUNDARY)
        );

        if (res != ESP_OK) {
            esp_camera_fb_return(fb);
            fb = NULL;
            break;
        }

        size_t hlen = snprintf(
            partBuffer,
            sizeof(partBuffer),
            STREAM_PART,
            fb->len
        );

        res = httpd_resp_send_chunk(
            req,
            partBuffer,
            hlen
        );

        if (res == ESP_OK) {

            res = httpd_resp_send_chunk(
                req,
                (const char*)fb->buf,
                fb->len
            );
        }

        esp_camera_fb_return(fb);
        fb = NULL;

        if (res != ESP_OK) {
            break;
        }
    }

    return res;
}

// ==========================================
// START LIVE STREAM SERVER
// ==========================================

void startStreamServer() {

    httpd_config_t config = HTTPD_DEFAULT_CONFIG();

    config.server_port = 81;
    config.ctrl_port = 32769;

    httpd_uri_t stream_uri = {};

    stream_uri.uri = "/stream";
    stream_uri.method = HTTP_GET;
    stream_uri.handler = streamHandler;
    stream_uri.user_ctx = NULL;

    if (httpd_start(&stream_httpd, &config) == ESP_OK) {

        httpd_register_uri_handler(
            stream_httpd,
            &stream_uri
        );

        Serial.println("Live stream server started");
    }
    else {

        Serial.println("Live stream server failed");
    }
}

// ==========================================
// CAPTURE SCREENSHOT
// ==========================================

void capturePhoto() {

    camera_fb_t *fb = esp_camera_fb_get();

    if (!fb) {

        server.send(
            500,
            "text/plain",
            "Camera capture failed"
        );

        return;
    }

    uint8_t* newPhoto = (uint8_t*)malloc(fb->len);

    if (!newPhoto) {

        esp_camera_fb_return(fb);

        server.send(
            500,
            "text/plain",
            "Not enough memory"
        );

        return;
    }

    memcpy(newPhoto, fb->buf, fb->len);

    size_t photoLength = fb->len;

    esp_camera_fb_return(fb);

    // Replace previous photograph

    if (latestPhoto != nullptr) {
        free(latestPhoto);
    }

    latestPhoto = newPhoto;
    latestPhotoLen = photoLength;

    server.sendHeader(
        "Access-Control-Allow-Origin",
        "*"
    );

    server.sendHeader(
        "Cache-Control",
        "no-store"
    );

    server.setContentLength(latestPhotoLen);

    server.send(200, "image/jpeg", "");

    server.client().write(
        latestPhoto,
        latestPhotoLen
    );

    Serial.println("Screenshot captured");
}

// ==========================================
// DOWNLOAD SCREENSHOT
// ==========================================

void downloadPhoto() {

    if (latestPhoto == nullptr) {

        server.send(
            404,
            "text/plain",
            "Capture a photograph first"
        );

        return;
    }

    server.sendHeader(
        "Access-Control-Allow-Origin",
        "*"
    );

    server.sendHeader(
        "Content-Disposition",
        "attachment; filename=rescue_capture.jpg"
    );

    server.sendHeader(
        "Cache-Control",
        "no-store"
    );

    server.setContentLength(latestPhotoLen);

    server.send(200, "image/jpeg", "");

    server.client().write(
        latestPhoto,
        latestPhotoLen
    );

    Serial.println("Photograph downloaded");
}

// ==========================================
// CAMERA INITIALIZATION
// ==========================================

void setupCamera() {

    camera_config_t config = {};

    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer = LEDC_TIMER_0;

    config.pin_d0 = Y2_GPIO_NUM;
    config.pin_d1 = Y3_GPIO_NUM;
    config.pin_d2 = Y4_GPIO_NUM;
    config.pin_d3 = Y5_GPIO_NUM;
    config.pin_d4 = Y6_GPIO_NUM;
    config.pin_d5 = Y7_GPIO_NUM;
    config.pin_d6 = Y8_GPIO_NUM;
    config.pin_d7 = Y9_GPIO_NUM;

    config.pin_xclk = XCLK_GPIO_NUM;
    config.pin_pclk = PCLK_GPIO_NUM;
    config.pin_vsync = VSYNC_GPIO_NUM;
    config.pin_href = HREF_GPIO_NUM;

    config.pin_sccb_sda = SIOD_GPIO_NUM;
    config.pin_sccb_scl = SIOC_GPIO_NUM;

    config.pin_pwdn = PWDN_GPIO_NUM;
    config.pin_reset = RESET_GPIO_NUM;

    config.xclk_freq_hz = 20000000;

    config.pixel_format = PIXFORMAT_JPEG;

    if (psramFound()) {

        config.frame_size = FRAMESIZE_SVGA;
        config.jpeg_quality = 12;
        config.fb_count = 2;
        config.fb_location = CAMERA_FB_IN_PSRAM;

    }
    else {

        config.frame_size = FRAMESIZE_VGA;
        config.jpeg_quality = 15;
        config.fb_count = 1;
        config.fb_location = CAMERA_FB_IN_DRAM;

    }

    config.grab_mode = CAMERA_GRAB_LATEST;

    esp_err_t err = esp_camera_init(&config);

    if (err != ESP_OK) {

        Serial.printf(
            "Camera initialization failed: 0x%x\n",
            err
        );

        while (true) {
            delay(1000);
        }
    }

    Serial.println("Camera initialized successfully");

    sensor_t *s = esp_camera_sensor_get();

    if (s) {
        s->set_framesize(s, FRAMESIZE_SVGA);
    }
}

// ==========================================
// SETUP
// ==========================================

void setup() {

    Serial.begin(115200);

    Serial.println();
    Serial.println("EARTHQUAKE RESCUE CAR CAMERA");

    // Initialize camera

    setupCamera();

    // Connect WiFi

    WiFi.begin(ssid, password);

    Serial.print("Connecting to WiFi");

    while (WiFi.status() != WL_CONNECTED) {

        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.println("WiFi connected");

    Serial.print("ESP32-CAM IP Address: ");

    Serial.println(WiFi.localIP());

    // Screenshot endpoints

    server.on(
        "/capture",
        HTTP_GET,
        capturePhoto
    );

    server.on(
        "/download",
        HTTP_GET,
        downloadPhoto
    );

    // Start control server

    server.begin();

    Serial.println("Camera control server started");

    // Start live streaming

    startStreamServer();

    Serial.println("Camera system ready");
}

// ==========================================
// MAIN LOOP
// ==========================================

void loop() {

    server.handleClient();

}
