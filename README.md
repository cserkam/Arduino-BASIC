# Arduino-BASIC

Arduino Uno üzerinde çalışan, seri port üzerinden komut alan basit bir kabuk (shell) ve satır numaralı programları saklayıp çalıştırabilen küçük bir BASIC yorumlayıcısı.

## Özellikler

- Seri port üzerinden (115200 baud) etkileşimli komut satırı
- İki çalışma modu: **kabuk** ve **BASIC**
- Pinleri doğrudan okuma ve yazma
- 10 satıra kadar program saklama, listeleme ve çalıştırma
- `GOTO` ile döngü kurabilme, `Ctrl+C` ile çalışan programı durdurma
- Hatalı girişlere karşı argüman doğrulama (`strtol` ile)
- 2 KB SRAM için bellek dostu tasarım: sabit metinler `F()` makrosu ile flash bellekte, dinamik bellek ayırma yok

## Donanım ve Yazılım Gereksinimleri

- Arduino Uno (ATmega328P)
- [PlatformIO](https://platformio.org/) (VS Code eklentisi veya komut satırı)
- Herhangi bir seri terminal (PlatformIO Serial Monitor, Arduino IDE Serial Monitor, PuTTY vb.)

## Kurulum

```bash
git clone https://github.com/cserkam/Arduino-BASIC.git
cd Arduino-BASIC
pio run -t upload          # derle ve karta yükle
pio device monitor -b 115200   # seri terminali aç
```

VS Code kullanıyorsanız PlatformIO araç çubuğundaki **Upload** ve **Serial Monitor** düğmeleri aynı işi yapar.

## Kabuk Modu

Kart açıldığında kabuk modunda başlar ve kullanılabilir RAM miktarını gösterir.

| Komut | İşlev |
|---|---|
| `help [komut]` | Komut listesini veya belirtilen komutun kullanımını gösterir |
| `gpio_out <pin> <0/1>` | Pini çıkış yapar ve belirtilen seviyeye çeker |
| `gpio_in <pin>` | Pini giriş yapar ve okunan seviyeyi (HIGH/LOW) yazar |
| `clear` | Terminal ekranını temizler |
| `basic` | BASIC moduna geçer |

Pin numaraları 2–13 aralığında olmalıdır.

## BASIC Modu

Satır numarası ile başlayan girişler programa kaydedilir, numarasız girişler hemen çalıştırılır. Aynı numaralı bir satır girilirse eskisinin üzerine yazılır.

| Komut | İşlev |
|---|---|
| `PRINT "metin"` | Metin yazdırır |
| `PRINT a op b` | İki tam sayı ile `+`, `-`, `*`, `/` işlemi yapar |
| `GPIO_CONF <pin> OUTPUT/INPUT` | Pin yönünü ayarlar |
| `GPIO_WRITE <pin> <0/1>` | Çıkış pinine seviye yazar |
| `GPIO_READ <pin>` | Pin seviyesini okur |
| `DELAY <ms>` | Belirtilen süre bekler |
| `GOTO <satır>` | Program içinde belirtilen satıra atlar |
| `LIST` | Programı listeler |
| `RUN` | Programı çalıştırır |
| `CLEAR` | Ekranı temizler |
| `EXIT` | Kabuk moduna döner |

Çalışan bir program `Ctrl+C` ile durdurulabilir. PlatformIO Serial Monitor'da `Ctrl+C` monitörü kapattığı için önce `Ctrl+T`, ardından `Ctrl+C` basılmalıdır. Arduino IDE Serial Monitor `Ctrl+C` gönderemez.

### Örnek: LED yakıp söndürme

```basic
10 GPIO_CONF 13 OUTPUT
20 GPIO_WRITE 13 1
30 DELAY 500
40 GPIO_WRITE 13 0
50 DELAY 500
60 GOTO 20
RUN
```

## Sınırlamalar

- Program belleği en fazla 10 satır, satır başına en fazla 40 karakter
- Değişken ve `IF` desteği yok
- Program kart kapatıldığında silinir (EEPROM'a kayıt yok)

## Proje Yapısı

```
src/
├── main.cpp    # Seri giriş, satır tamponu ve kabuk komutları
├── main.h
├── basic.cpp   # BASIC yorumlayıcısı: program saklama, LIST, RUN, komutlar
└── basic.h
platformio.ini  # PlatformIO yapılandırması (Arduino Uno)
```
