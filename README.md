# Dr. Barlo AC4 EF86 Custom v1.0 (Windows 64-bit VST3)

Kabinsiz (Amp Head - harici GENOME / Celestion Alnico Blue & Greenback IR'ları için tasarlanmış), tamamen gerçek zamanlı algoritmik **1961 Vox AC4 EF86** tek uçlu Class-A lamba amfisi + gerçek **EL84 Bias Tremolo** + bağımsız **PRE / POST / OFF** yönlendirmeli **7-Bant Gyrator GE-7** ve **666 Hz Çift Butterworth Shelf** VST3 eklentisi.

## Özellikler
- **Mullard EF86 Preamp Katı (`PENTODE / TRIODE` + `BRILLIANCE: FAT / NORM / CHIME`):**
  - 250V B+ yüksek headroom'lu gerçek EF86 pentot karakteri: `Vol 1-3`'te cam gibi temiz Vox şıkırtısı, `Vol 6-12`'de 5E2 v1.1 ile eşdeğer cömertlikte şarkı söyleyen İngiliz hırıltısı ve sustain.
  - 3 kademeli `BRILLIANCE` kuplaj kapasitörü seçici (`FAT`: 38 Hz, `NORM`: 85 Hz orijinal AC4, `CHIME`: 165 Hz + üst-orta parlaklık).
- **No-Load Tone (`12` = Direkt Geçiş):** `Tone` potansı `1-11.5` arası pasif AC4 ton süzgeci gibi çalışır; `12`'ye tam dayandığında ton yükü devreden çıkarak (`~+3 dB` ara-kat kazancı + ham EF86 ısırığı) maksimum sustain açılır.
- **Tek Uçlu Class-A Mullard `EL84` + Gerçek 1961 `BIAS TREMOLO` (`TREM ON/OFF`, `TREM SPD`, `TREM DEP`):**
  - Sıradan çıkış VCA tremolosu değil, doğrudan EL84 güç lambasının bias gerilimini sallayan gerçek ECC83 osilatörü: temizde derin ve sıcak dalgalanma, drive'da sert pena vuruşlarının tremoloyu delip geçmesi ve nota sönümlenirken arkasından çiçek gibi açılması (*bloom*).
- **`EZ80 / SS RECT` + Canlı `B+ SAG` LED Göstergesi:** Yaylı ve diri İngiliz EZ80 lamba çökmesi (`~12 ms` atak / `~85 ms` toparlanma) veya sıkı `SS` doğrultucu.
- **Ayrık Yönlendirmeli (Split-Routed) EQ Katı:** 7-Bant Paralel Gyrator **GE-7** (`PRE/POST/OFF`) ve **666 Hz Çift Butterworth Shelf** (`<666` / `666>`, `PRE/POST/OFF`).
- **Seçmeli Oversampling (`2x / 4x / 8x`) + `AUTO 8x MIXDOWN`:** Canlıda hafif `2x`, Cubase *Audio Mixdown* sırasında otomatik `8x`.

## GitHub Actions ile Windows 64-bit `.vst3` Derleme
1. GitHub'da **`BarloAC4EF86`** adında yeni bir **Public** repo açın (lisans: **GNU AGPLv3**).
2. Bu ZIP içindeki `CMakeLists.txt`, `README.md` ve `Source/` klasörünü repoya yükleyin.
3. **Actions -> set up a workflow yourself** üzerinden `build.yml` içeriğini yapıştırıp commit edin.
4. Yeşil tik çıkınca **Artifacts**'ten indirip içinden çıkan temiz **`Barlo AC4 EF86.vst3`** klasörünü `C:\Program Files\Common Files\VST3\` içine kopyalayın.
