# Ölçüm defteri

Her koşu için bir bölüm açılır. Değerler ölçüm sırasında doldurulur; bilinmeyen yere ___ yazılır.

## Şablon

- Koşu: A1 / A2 / A3 / B1
- Tarih ve başlangıç saati: ___
- Yer (oda, masa): ___
- Mesafe (anten ucundan anten ucuna, m): ___
- Kod sürümü (GitHub son commit kodu): ___
- Telefon Bluetooth: açık / kapalı
- Ağ geçidi portu / simülatör portu: ___ / ___
- Ham veri dosyaları: data/<tarih>/<koşu>_gw.log, data/<tarih>/<koşu>_sim.log
- Gözlemler (kesinti, yeniden başlama, beklenmeyen satır): ___

## deneme1 (ön deneme)

- Tarih ve başlangıç saati: 2026-12-08, yaklaşık 17:19
- Mesafe: kartlar arasında 3–5 parmak (şerit metreyle ölçülmedi); plandaki 1 m koşulu sağlanmadığından ölçüt değerlendirmesine katılmaz
- Ağ geçidi portu / simülatör portu: COM5 / COM4
- Ham veri dosyaları: data/deneme1_gw.log, data/deneme1_sim.log
- Kod sürümü: ___
- Telefon Bluetooth: ___
- Gözlemler: Ağ geçidinin kaydı başlatıldıktan yaklaşık 1–2 dakika sonra simülatörün kaydı başlatıldı; iki kart EN düğmesiyle yeniden başlatıldı. Kayıt, senaryo bitiminden yaklaşık 2,5 dakika sonra durduruldu (N_beklenen = 3297). Kayıt sırasında dosya adları ters verildi; analyze.py bunu algıladı, dosyalar sonra doğru adlarla yeniden adlandırıldı.
- analyze.py çıktısı: SYNC eşleşmesi 329, kayma −2,1 ppm, artık saçılma 0,03 ms; kayıp %0,52 (3297/3280), kart sayacı %0,51; gecikme n=3283, medyan 52,7 ms, p95 58,8 ms, min 15,5 ms, max 59,8 ms; gerçek aşım 3, N_yanlış 0, N_kaçırılan 0
