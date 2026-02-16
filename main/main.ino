#include "esp_camera.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ESP32Servo.h>

// ================= WIFI =================
const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";

// ================= TELEGRAM =================
String BOTtoken = "YOUR_BOT_TOKEN";
String CHAT_ID = "YOUR_CHAT_ID";

WiFiClientSecure client;
UniversalTelegramBot bot(BOTtoken, client);

// ================= SERVO =================
Servo myServo;
#define SERVO_PIN 13

// ================= PIR =================
#define PIR_PIN 14
int pirState = LOW;
int lastPirState = LOW;
unsigned long lastPirTriggerTime = 0;
const unsigned long PIR_INTERVAL = 180000; 

// ================= CAMERA PINS =================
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

// ================= SEND PHOTO =================
void sendPhotoTelegram() {

  camera_fb_t * fb = esp_camera_fb_get();
  if (!fb) {
    Serial.println("Camera capture failed");
    return;
  }

  Serial.println("Sending photo...");

  client.stop();

  if (!client.connect("api.telegram.org", 443)) {
    Serial.println("Telegram connection failed");
    esp_camera_fb_return(fb);
    return;
  }

  String head = "--Boundary\r\nContent-Disposition: form-data; name=\"chat_id\";\r\n\r\n" 
                + CHAT_ID +
                "\r\n--Boundary\r\nContent-Disposition: form-data; name=\"photo\"; filename=\"esp32.jpg\"\r\nContent-Type: image/jpeg\r\n\r\n";

  String tail = "\r\n--Boundary--\r\n";

  uint32_t imageLen = fb->len;
  uint32_t totalLen = head.length() + imageLen + tail.length();

  client.println("POST /bot" + BOTtoken + "/sendPhoto HTTP/1.1");
  client.println("Host: api.telegram.org");
  client.println("Content-Length: " + String(totalLen));
  client.println("Content-Type: multipart/form-data; boundary=Boundary");
  client.println();
  client.print(head);

  uint8_t *fbBuf = fb->buf;
  size_t fbLen = fb->len;

  for (size_t n = 0; n < fbLen; n += 1024) {
    if (n + 1024 < fbLen) {
      client.write(fbBuf, 1024);
      fbBuf += 1024;
    } else {
      size_t remainder = fbLen - n;
      client.write(fbBuf, remainder);
    }
  }

  client.print(tail);
  esp_camera_fb_return(fb);

  delay(500);
  client.stop();

  Serial.println("Photo sent");
}

// ================= SEND WELCOME MESSAGE =================
void sendWelcomeMessage() {

  String welcome = "Welcome to the Remote Door Security System.\n\n";
  welcome += "/photo : Takes a new photo\n";
  welcome += "/unlock : Unlock the Door\n";
  welcome += "/lock : Lock the Door\n";

  bot.sendMessage(CHAT_ID, welcome, "");
}

// ================= HANDLE TELEGRAM =================
void handleNewMessages(int numNewMessages) {

  for (int i = 0; i < numNewMessages; i++) {

    String text = bot.messages[i].text;
    String chat_id = bot.messages[i].chat_id;

    if (chat_id != CHAT_ID) {
      bot.sendMessage(chat_id, "Unauthorized user", "");
      continue;
    }

    if (text == "/start") {
      sendWelcomeMessage();
    }

    if (text == "/lock") {
      myServo.write(0);
      bot.sendMessage(CHAT_ID, "Door Locked. /unlock", "");
    }

    if (text == "/unlock") {
      myServo.write(90);
      bot.sendMessage(CHAT_ID, "Door Unlocked. /lock", "");
    }

    if (text == "/photo") {
      sendPhotoTelegram();
    }
  }
}

// ================= SETUP =================
void setup() {

  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT_PULLDOWN);

  myServo.setPeriodHertz(50);
  myServo.attach(SERVO_PIN, 500, 2400);
  myServo.write(0);

  camera_config_t config;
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

  config.frame_size = FRAMESIZE_QVGA;
  config.jpeg_quality = 15;
  config.fb_count = 1;

  if (esp_camera_init(&config) != ESP_OK) {
    Serial.println("Camera init failed");
    return;
  }

  WiFi.begin(ssid, password);
  Serial.print("Connecting WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");

  client.setInsecure();

  sendWelcomeMessage();
}

// ================= LOOP =================
void loop() {

  // ---------- PIR LOGIC ----------
  pirState = digitalRead(PIR_PIN);

  if (pirState == HIGH && lastPirState == LOW) {
    Serial.println("Motion detected!");
    sendPhotoTelegram();
    lastPirTriggerTime = millis();
  }

  if (pirState == HIGH && (millis() - lastPirTriggerTime > PIR_INTERVAL)) {
    Serial.println("Motion still active - 3 min interval");
    sendPhotoTelegram();
    lastPirTriggerTime = millis();
  }

  lastPirState = pirState;

  // ---------- TELEGRAM ----------
  int numNewMessages = bot.getUpdates(bot.last_message_received + 1);

  while (numNewMessages) {
    handleNewMessages(numNewMessages);
    numNewMessages = bot.getUpdates(bot.last_message_received + 1);
  }

  delay(1000);
}
