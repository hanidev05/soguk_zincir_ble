# Ölçüm planı

Bu plan README'deki üç başarı ölçütünün ((a) kayıp paket oranı, (b) uçtan uca gecikme, (c) eşik alarmı) ölçülmesini tanımlar.

## Test verisi

Simülatör karta `firmware/tag_simulator/tag_simulator.ino` yüklenir. Simülatör `scenario.h` senaryosunu yayınlar: 3155 paket, saniyede 1 paket (~53 dk), 3 gerçek eşik aşımı ve 4 tuzak (alarm vermemesi gereken kısa aşım). Senaryo bütün koşularda aynıdır.

## Koşular

| Koşu | Mesafe | Ölçülen | Tekrar |
|---|---|---|---|
| A1, A2, A3 | 1 m | (a), (b), (c) | 3 |
| B1 | 3 m | yalnız (a), hedefsiz | 1 (README'de 3 tekrar öngörülmüştür; süre kalırsa 3'e tamamlanır) |

## Sabit koşullar

- Aynı oda ve masa; kartlar arasında görüş açık, engel yok.
- Mesafe şerit metreyle anten ucundan anten ucuna ölçülür.
- Ağ geçidinde Wi-Fi kapalı (`WIFI_SSID ""`), `TIME_SCALE 60`; simülatörde `UPDATE_MS 1000`, `ADV_INTERVAL_MS 1000`.
- Bütün koşularda aynı kod sürümü; commit kodu ölçüm defterine yazılır.

## Bağlantı

- A koşuları: GPIO4 ↔ GPIO4 (SYNC), GND ↔ GND. 1 m için USB uzatma kablosu ve ≥ 1,2 m SYNC/GND teli gerekir.
- B1: SYNC teli yok; simülatör USB şarj adaptöründen beslenir. Kayıp oranı ağ geçidinin son `STAT` satırından alınır.

## Bir koşunun adımları

1. Arduino IDE seri monitörleri kapatılır (port aynı anda tek programa açılabilir).
2. `python tools/serial_logger.py <ağ geçidi portu> data/<tarih>/<koşu>_gw.log`
3. `python tools/serial_logger.py <simülatör portu> data/<tarih>/<koşu>_sim.log` (port açılınca simülatör sıfırlanır ve senaryo seq=0'dan başlar)
4. Simülatör kaydında `TX,3154,…` görülünce iki kayıt Ctrl+C ile durdurulur.
5. `python tools/analyze.py data/<tarih>/<koşu>_gw.log data/<tarih>/<koşu>_sim.log`; sayılar `data/sonuclar.csv`'ye yazılır.

## Kayıt

- Ham veri: `data/<tarih>/<koşu>_gw.log`, `data/<tarih>/<koşu>_sim.log`
- Özet: `data/sonuclar.csv` (koşu başına bir satır)
- Koşul notları: `data/olcum-defteri.md`

## Hesap ve karar kuralı

- (a), (b): her koşunun değeri, koşular arası ortalama ± standart sapma, en küçük–en büyük. Hedefle karşılaştırma her koşu için ayrı yapılır.
- (c): DP = 3 − N_kaçırılan, YP = N_yanlış, YN = N_kaçırılan, DN = alarm vermeyen tuzak sayısı; duyarlılık, özgüllük, kesinlik, F1.
- Hedefler: (a) her A koşusunda kayıp ≤ %5; (b) medyan ≤ 100 ms ve p95 ≤ 1000 ms; (c) N_yanlış = 0 ve N_kaçırılan = 0.
- Hedefi tutturmayan koşu tekrarlanmaz; olduğu gibi raporlanır ve nedeni deftere yazılır.
