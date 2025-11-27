/**
 * Collect images for Edge Impulse image
 * classification / object detection
 */

#define WIFI_SSID "1"
#define WIFI_PASS "QqPpzm1379@"
#define HOSTNAME "esp32cam"

#include <eloquent_esp32cam.h>
#include <eloquent_esp32cam/extra/esp32/wifi/sta.h>
#include <eloquent_esp32cam/viz/image_collection.h>
#include "esp_camera.h"

using eloq::camera;
using eloq::wifi;
using eloq::viz::collectionServer;

// ==== PINES ====
#define FLASH_LED_PIN 4      // LED incorporado en la ESP32-CAM
#define BUTTON_PIN 12        // Botón conectado entre GPIO12 y GND

bool flashState = false;

void IRAM_ATTR toggleFlash() {
    flashState = !flashState;
    digitalWrite(FLASH_LED_PIN, flashState);
}

void setup() {
    delay(3000);
    Serial.begin(115200);
    Serial.println("___IMAGE COLLECTION SERVER___");

    // CONFIG PINES
    pinMode(FLASH_LED_PIN, OUTPUT);
    digitalWrite(FLASH_LED_PIN, LOW);  // Apagar el flash al inicio

    pinMode(BUTTON_PIN, INPUT_PULLUP);
    attachInterrupt(BUTTON_PIN, toggleFlash, FALLING);

    camera.pinout.aithinker();
    camera.brownout.disable();
    camera.resolution.face();
    camera.quality.high();

    while (!camera.begin().isOk())
        Serial.println(camera.exception.toString());

    // Obtener el sensor
    sensor_t *s = esp_camera_sensor_get();

    // ==== ROTACIÓN 90° ====
    // s->set_vflip(s, 1);
    // s->set_hmirror(s, 1);

    while (!wifi.connect().isOk())
        Serial.println(wifi.exception.toString());

    while (!collectionServer.begin().isOk())
        Serial.println(collectionServer.exception.toString());

    Serial.println("Camera OK");
    Serial.println("WiFi OK");
    Serial.println("Image Collection Server OK");
    Serial.println(collectionServer.address());
}

void loop() {
    // Nada aquí
}
