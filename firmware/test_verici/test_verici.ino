// test_verici.ino — Sabit sıcaklık yayınlayan geçici test vericisi (ikinci ESP32 için)
//
// Amaç: Gerçek verici etiket hazır olmadan, alıcının (gateway.ino) paketi doğru
// çözdüğünü kontrol etmek. Sıcaklık sabittir (21,50 °C); sıra numarası her saniye 1 artar.
// Paket, sözleşme tablosundaki bayt sırasına göre elle kurulur (contract.h kullanılmaz).
//
// v2: Açılışın her adımı seri monitöre yazılır ve BLE fonksiyonlarının dönüş kodları
// kontrol edilir; kart bir yerde takılırsa hangi adımda takıldığı görülür.
//
// Arayüz sözleşmesi v1.0 — üretici verisi (12 bayt, little-endian):
//   Bayt 0–1  : Şirket kimliği 0xFFFF           -> FF FF
//   Bayt 2    : Etiket kimliği (uint8)          -> 01
//   Bayt 3–4  : Sıra numarası (uint16)          -> her pakette +1
//   Bayt 5–6  : Sıcaklık (int16, 0,01 °C)       -> 2150 = 0x0866 -> 66 08
//   Bayt 7–10 : Gönderim zamanı (uint32, ms)    -> millis()
//   Bayt 11   : Pil (uint8, %; 255 = bilinmiyor) -> FF
//
// Bağlantı: Yalnız USB kablosu. Seri monitör: 115200 baud.

#include <BLEDevice.h>
#include "esp_gap_ble_api.h"
#include "esp_err.h"

// ===== 1) AYARLAR =====
#define ETIKET_ID              1
#define SABIT_SICAKLIK_CENTI   2150   // 21,50 °C (ör. -100 = -1,00 °C)
#define PIL_YUZDE              255    // 255 = bilinmiyor
#define GUNCELLEME_MS          1000   // her saniye yeni sıra numarası
#define YAYIN_ARALIGI_MS       1000   // reklam aralığı
#define LED_PIN                2      // kart üstü LED (varsa): her pakette kısa yanıp söner

static esp_ble_adv_params_t yayinAyari;
static uint16_t siraNo = 0;
static bool hataYazildi = false;

// Bir BLE fonksiyonunun sonucunu kontrol eder; hata varsa adını ve kodunu bir kez yazar.
static void kontrol(const char* adim, esp_err_t sonuc) {
  if (sonuc != ESP_OK && !hataYazildi) {
    Serial.printf("HATA: %s -> %s (%d)\n", adim, esp_err_to_name(sonuc), (int)sonuc);
    hataYazildi = true;
  }
}

// ===== 2) PAKETİ BAYT BAYT KURMA =====
// Reklam yükü: Flags (3 bayt) + üretici verisi başlığı (2 bayt) + 12 bayt veri = 17 bayt.
static size_t paketKur(uint8_t* p, uint16_t seq, uint32_t tx_ms) {
  size_t i = 0;
  p[i++] = 0x02; p[i++] = 0x01; p[i++] = 0x06;          // Flags
  p[i++] = 13;   p[i++] = 0xFF;                          // üretici verisi başlığı
  p[i++] = 0xFF; p[i++] = 0xFF;                          // bayt 0–1: şirket kimliği
  p[i++] = ETIKET_ID;                                    // bayt 2
  p[i++] = seq & 0xFF;       p[i++] = (seq >> 8) & 0xFF; // bayt 3–4: sıra numarası
  int16_t t = SABIT_SICAKLIK_CENTI;                      // bayt 5–6: sıcaklık
  p[i++] = (uint16_t)t & 0xFF; p[i++] = ((uint16_t)t >> 8) & 0xFF;
  p[i++] = tx_ms & 0xFF;         p[i++] = (tx_ms >> 8) & 0xFF;   // bayt 7–10: zaman
  p[i++] = (tx_ms >> 16) & 0xFF; p[i++] = (tx_ms >> 24) & 0xFF;
  p[i++] = PIL_YUZDE;                                    // bayt 11: pil
  return i;   // 17
}

// ===== 3) YAYINLAMA =====
static void yayinla() {
  uint8_t yuk[31];
  uint32_t tx_ms = millis();
  size_t n = paketKur(yuk, siraNo, tx_ms);

  kontrol("stop_advertising", esp_ble_gap_stop_advertising());
  kontrol("config_adv_data_raw", esp_ble_gap_config_adv_data_raw(yuk, n));
  kontrol("start_advertising", esp_ble_gap_start_advertising(&yayinAyari));

  Serial.printf("GONDERILDI seq=%u tx_ms=%lu sicaklik=%d.%02d C  bayt:", siraNo,
                (unsigned long)tx_ms, SABIT_SICAKLIK_CENTI / 100, abs(SABIT_SICAKLIK_CENTI % 100));
  for (size_t k = 5; k < n; ++k) Serial.printf(" %02X", yuk[k]);
  Serial.println();

  digitalWrite(LED_PIN, HIGH); delay(30); digitalWrite(LED_PIN, LOW);   // görsel işaret
  siraNo++;
}

// ===== 4) KURULUM =====
// Her adımdan önce seri monitöre ne yapıldığını yazar.
void setup() {
  Serial.begin(115200);
  delay(1500);                                   // seri monitörün bağlanmasına zaman tanı
  pinMode(LED_PIN, OUTPUT);
  Serial.println();
  Serial.println("ADIM 1: program basladi");

  Serial.println("ADIM 2: BLE baslatiliyor");
  BLEDevice::init("");
  Serial.printf("ADIM 3: BLE hazir, adres=%s\n", BLEDevice::getAddress().toString().c_str());

  uint16_t birim = (uint16_t)(YAYIN_ARALIGI_MS / 0.625);   // BLE zaman birimi 0,625 ms
  memset(&yayinAyari, 0, sizeof(yayinAyari));
  yayinAyari.adv_int_min       = birim;
  yayinAyari.adv_int_max       = birim;
  yayinAyari.adv_type          = ADV_TYPE_NONCONN_IND;       // bağlanılamaz reklam
  yayinAyari.own_addr_type     = BLE_ADDR_TYPE_PUBLIC;
  yayinAyari.channel_map       = ADV_CHNL_ALL;               // kanal 37, 38, 39
  yayinAyari.adv_filter_policy = ADV_FILTER_ALLOW_SCAN_ANY_CON_ANY;

  Serial.printf("ADIM 4: yayin basliyor (etiket=%d, sicaklik=%d x0,01 C)\n",
                ETIKET_ID, SABIT_SICAKLIK_CENTI);
}

// ===== 5) ANA DÖNGÜ =====
void loop() {
  static uint32_t son = 0;
  if (millis() - son >= GUNCELLEME_MS) {
    son = millis();
    yayinla();
  }
}
// ===== DOSYA SONU =====
