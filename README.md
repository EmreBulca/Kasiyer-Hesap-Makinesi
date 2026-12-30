# Kasiyer Hesap Makinesi (Arduino Uno)

**Mikroişlemci Sistemler ve Laboratuvarı** dersi kapsamında (Proje No: 45) Arduino Uno, 4×4 membran tuş takımı ve I2C 16×2 LCD ekran kullanılarak geliştirilmiş kasiyer hesap makinesi projesidir.

- **Hazırlayan:** Emre Bulca
- **Wokwi Simülasyonu:** https://wokwi.com/projects/483129414707624961

---

## Özellikler

- **Akümülatör Tabanlı Hesaplama:** Kasa toplamı `A` akümülatöründe, anlık giriş değeri `B` değişkeninde tutulur ve her iki değer LCD ekranda anlık gösterilir.
- **Hassas Kuruş Aritmetiği (`int32_t`):** `float` kaynaklı yuvarlama hatalarını önlemek için tüm tutarlar kuruş cinsinden 32-bit işaretli tam sayı (`int32_t`) olarak saklanır ve ekrana `TL.kr` biçiminde yazdırılır.
- **İşlem Öncesi Taşma Kontrolü:** Rakam girişi, toplama, çıkarma, çarpma ve para üstü hesaplamaları öncesinde `INT32_MAX` / `INT32_MIN` sınırları kontrol edilir. Taşma riski oluştuğunda işlem iptal edilir ve mevcut `A` ile `B` değerleri korunur.
- **Para Üstü Kontrolü:** Girilen ödeme tutarına göre para üstü tutarını hesaplar; tam ödeme (`Para Ustu Yok`) ve eksik ödeme (`Yetersiz Miktar`) durumlarını bildirir.

---

## Tuş Takımı Kullanımı

| Tuş | İşlev | Açıklama |
| :---: | :--- | :--- |
| `0`–`9` | Rakam girişi | Girilen rakamı kuruş cinsinden `B` değerinin sonuna ekler (`B = B * 10 + rakam`). |
| `A` | Toplama | `A = A + B`, ardından `B = 0` (kasaya tutar ekler). |
| `B` | Çıkarma / İndirim | `A = A - B`, ardından `B = 0` (toplamdan düşer). |
| `C` | Çarpma | `A = A * B`, ardından `B = 0` (`B` tam sayı/adet olarak kullanılır). |
| `D` | Para üstü hesabı | `B > A` ise para üstünü gösterir; `B == A` ise tam ödeme, `B < A` ise yetersiz miktar uyarısı verir. |
| `*` | Son haneyi sil | `B = B / 10` ile yalnızca son girilen rakamı siler. |
| `#` | Sıfırla (Yeni müşteri) | `A` ve `B` değerlerini `0.00` yapar. |

### Örnek Kullanım

`3 × 12,50 + 8,75 − 2,00 = 44,25 TL` hesabı için tuş sırası:

```text
1250 -> A   (A: 12.50, B: 0.00)
3    -> C   (A: 37.50, B: 0.00)
875  -> A   (A: 46.25, B: 0.00)
200  -> B   (A: 44.25, B: 0.00)
```

---

## Donanım ve Pin Bağlantıları

### Bileşenler

- 1 × Arduino Uno (ATmega328P)
- 1 × LCD1602 (I2C modüllü, adres `0x27`)
- 1 × 4×4 Membran Tuş Takımı

### Pin Tablosu

| Bileşen | Pin | Arduino Pini | Not |
| :--- | :--- | :---: | :--- |
| Tuş Takımı (Satırlar) | `R1, R2, R3, R4` | `D9, D8, D7, D6` | Giriş (dahili pull-up) |
| Tuş Takımı (Sütunlar) | `C1, C2, C3, C4` | `D5, D4, D3, D2` | Çıkış |
| LCD1602 (I2C) | `SDA / SCL` | `A4 / A5` | Donanımsal I2C (`0x27`) |
| LCD1602 (Besleme) | `VCC / GND` | `5V / GND` | Güç ve ortak toprak |

---

## Gerekli Kütüphaneler

Arduino IDE veya Wokwi üzerinde derlemek için aşağıdaki kütüphaneler gereklidir:

- `LiquidCrystal_I2C`
- `Keypad`

---

## Dosya Yapısı

```text
.
├── README.md
└── 16008124031_45_EMRE_BULCA/
    ├── 16008124031_45_EMRE_BULCA.ino   # Arduino kaynak kodu
    ├── 16008124031_45.pdf              # Proje raporu (PDF)
    └── 16008124031_45.docx             # Proje raporu (Word)
```
