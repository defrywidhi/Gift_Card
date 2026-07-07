# 🎁 ESP32 Interactive Birthday Surprise

Sebuah project *web server* lokal berbasis ESP32 yang disulap menjadi kado ulang tahun digital interaktif. Project ini berjalan secara mandiri tanpa koneksi internet luar (*offline*) menggunakan mode **Access Point (SoftAP)** dan **LittleFS** untuk menyimpan aset *website*.

Ketika *user* terhubung ke pancaran WiFi dari ESP32 ini, mereka akan disuguhkan *website* interaktif 8 langkah (FSM) yang berisi permainan kecil, hingga *slideshow* foto sebagai puncak.

---

## ✨ Fitur Utama

* **Standalone Access Point:** ESP32 memancarkan jaringan WiFi sendiri (SoftAP). Tidak memerlukan *router* atau koneksi internet tambahan.
* **Static IP Address:** Menggunakan IP statis `10.215.120.239` untuk kemudahan akses dan pembuatan *QR Code*.
* **LittleFS Storage:** Penyimpanan internal yang dioptimalkan untuk memuat aset web (`HTML`, `CSS`, `JPG`, `MP3`) secara langsung dari *chip*.
* **Interactive UI/UX:** * Animasi tombol "kabur" saat disentuh (menghindari klik).
  * Deteksi *Double Tap* pada elemen HTML khusus perangkat *mobile*.
  * Deteksi *Long Press* (tahan 3 detik) untuk memicu interaksi.
  * Slider (*Range Input*) untuk transisi halaman.
* **Auto-Slideshow:** Menampilkan rentetan foto secara bergantian di akhir halaman yang diiringi musik latar.

---

## 🛠️ Perangkat Keras (Hardware)

* **Board:** DOIT ESP32 DEVKIT V1 (atau varian ESP32 lainnya)
* **Kabel:** Micro USB / Type-C (mendukung transfer data)
* **Power:** Powerbank (untuk dibawa secara *portable* saat memberikan kejutan)

---

## 💻 Kebutuhan Perangkat Lunak (Software)

* **Arduino IDE** (Versi 2.x disarankan)
* **Library Bawaan ESP32:** `WiFi.h`, `WebServer.h`, `LittleFS.h`
* **Plugin Tambahan:** [arduino-littlefs-upload](https://github.com/earlephilhower/arduino-littlefs-upload) (Wajib diinstal untuk mengunggah folder `data` ke ESP32).

---

## 📂 Struktur Direktori

Pastikan struktur *folder* project Anda seperti di bawah ini sebelum melakukan *upload*:

```text
Project_Ultah/
│
├── Project_Ultah.ino          # File utama C++ (Logika WiFi & Web Server)
│
└── data/                      # Folder khusus untuk aset web (Wajib huruf kecil)
    ├── index.html             # Struktur halaman web & logika JavaScript interaktif
    ├── style.css              # Desain visual & animasi CSS
    ├── lagu.mp3               # Musik latar (Maks. ~500KB)
    ├── foto1.jpg              # Foto slideshow (Disarankan <100KB/foto)
    ├── foto2.jpg              
    └── foto3.jpg
