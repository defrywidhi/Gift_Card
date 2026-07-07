#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>

// =========================================================================
// KONFIGURASI WIFI ACCESS POINT (ESP32 Memancarkan WiFi)
// =========================================================================
const char* ap_ssid = "For You 🌸"; // Nama WiFi yang muncul di HP
const char* ap_password = "iloveyou";      // Password WiFi (Minimal 8 karakter)

// Membuat object web server di port 80
WebServer server(80);

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n--- Memulai Sistem (Mode Access Point) ---");

  // 1. Inisialisasi LittleFS
  if (!LittleFS.begin(true)) {
    Serial.println("Terjadi kesalahan saat me-mount LittleFS");
    return;
  }
  Serial.println("LittleFS Berhasil di-mount!");

  // 2. Konfigurasi Mode SoftAP (Access Point)
  WiFi.mode(WIFI_AP);

  // Mengunci IP agar tetap menjadi 10.215.120.239
  IPAddress local_IP(10, 215, 120, 239);
  IPAddress gateway(10, 215, 120, 239); // Pada mode AP, gateway disamakan dengan IP
  IPAddress subnet(255, 255, 255, 0);

  WiFi.softAPConfig(local_IP, gateway, subnet);
  
  // Mengaktifkan pancaran WiFi
  WiFi.softAP(ap_ssid, ap_password);

  Serial.println("\n✅ WiFi Access Point Siap Diakses!");
  Serial.print("Nama WiFi (SSID) : "); Serial.println(ap_ssid);
  Serial.print("Password WiFi    : "); Serial.println(ap_password);
  Serial.print("Buka di Browser  : http://"); Serial.println(WiFi.softAPIP());

  // 3. Routing Web Server (Tetap sama seperti sebelumnya)
  server.on("/", HTTP_GET, []() {
    File file = LittleFS.open("/index.html", "r");
    server.streamFile(file, "text/html");
    file.close();
  });

  server.on("/style.css", HTTP_GET, []() {
    File file = LittleFS.open("/style.css", "r");
    server.streamFile(file, "text/css");
    file.close();
  });

  server.on("/lagu.mp3", HTTP_GET, []() {
    File file = LittleFS.open("/lagu.mp3", "r");
    server.streamFile(file, "audio/mpeg");
    file.close();
  });

  server.on("/foto1.jpg", HTTP_GET, []() {
    File file = LittleFS.open("/foto1.jpg", "r");
    server.streamFile(file, "image/jpeg");
    file.close();
  });
  
  server.on("/foto2.jpg", HTTP_GET, []() {
    File file = LittleFS.open("/foto2.jpg", "r");
    server.streamFile(file, "image/jpeg");
    file.close();
  });

  server.on("/foto3.jpg", HTTP_GET, []() {
    File file = LittleFS.open("/foto3.jpg", "r");
    server.streamFile(file, "image/jpeg");
    file.close();
  });

  server.onNotFound([]() {
    server.send(404, "text/plain", "Halaman tidak ditemukan (404)");
  });

  // 4. Mulai Server
  server.begin();
  Serial.println("Web Server ESP32 Aktif!");
}

void loop() {
  server.handleClient();
}