#include <LiquidCrystal_I2C.h> //I2C destekli Lcd ekran kütüphanesi 
#include <Keypad.h> // keypad kütüphanesi
#include <stdint.h> //int32_t INT32_MAX ve INT32_MIN tanımları için
LiquidCrystal_I2C lcd(0x27,16,2);  // 0x27 I2C adresinde , 16 sütün 2 satırlık Lcd ekranı oluşturur

const uint8_t SATIR = 4; //satır sayısı
const uint8_t SUTUN = 4; //sütün sayısı
char keys[SATIR][SUTUN] = {//tuşların isimleri 
  { '1', '2', '3', 'A' },
  { '4', '5', '6', 'B' },
  { '7', '8', '9', 'C' },
  { '*', '0', '#', 'D' }
};

uint8_t sutunPins[SUTUN] = { 5, 4, 3, 2 }; // sütunların bağlı olduğu pinler C1, C2, C3, C4
uint8_t satirPins[SATIR] = { 9, 8, 7, 6 }; // satırların bağlı olduğu pinler R1, R2, R3, R4
//tuş isimleri ve adresleri kullanarak tuş takımını oluşturur
Keypad keypad = Keypad(makeKeymap(keys), satirPins, sutunPins, SATIR, SUTUN);

int32_t A = 0; // kasa toplamı
int32_t B = 0; // o an girilen değer

void tutarYazdir(int32_t tutar) //kuruş değerini yazdırma fonksiyonu Tl.kr şeklinde
{
  if(tutar<0) // negatiflik kntrol ettim ona göre eksi koyacağım
  {
    lcd.print("-");
  }

  int32_t lira = tutar / 100; //tam kısmını liraya
  int32_t kurus = tutar % 100; // kalan kısmı kuruş olur

  if(lira<0) //negatifse pozitife çevirir
  {
    lira = -lira;
  }
  if(kurus<0)
  {
    kurus = -kurus;
  }

  lcd.print(lira); //lirayı ekrana yaz kuruşlada ayırmak için nokta koy
  lcd.print(".");

  if(kurus < 10) //kuruşumuz tek haneliyse başına 0 ekleriz
  {
    lcd.print("0");
  }
  lcd.print(kurus);
}


void ekraniGuncelle() { //güncel A ve B değerlerini yazarız 
  lcd.clear(); //eskilerii komple tremizleriz
  lcd.setCursor(0,0);
  lcd.print("A : ");
  tutarYazdir(A);

  lcd.setCursor(0,1);
  lcd.print("B : ");
  tutarYazdir(B);
}

void tasmaKontrol() //eğer taşma olursa A ve B bozmaz sadece uyarı verir
{
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Hata Tasma");
  lcd.setCursor(0,1);
  lcd.print("Islem Iptal");
  delay(1500);
}


void setup() {
  lcd.init(); //Lcd ekranı ve I2C ekranı haberleşme başlatır
  lcd.clear();   //önceden ekranda varsa bunları temizler      
  lcd.backlight();      // ekranın ışığını açar
  
  ekraniGuncelle(); // A ve B ye değer yazdırdık
  
}

void loop() {
    char basilanTus = keypad.getKey(); // basılan tuşu okur boşsa boş geçer
  if(basilanTus != NO_KEY) //tuşa basılıp basılmadını kontrol eder
  {
    //işlem öncesi taşma kontrolleri yapılmıştır
      if (basilanTus >= '0' && basilanTus<= '9' ) 
      { //çok basamaklı sayı okuma algoritması ve taşma kontrolü
        int32_t rakam = basilanTus - '0';
        if(B > (INT32_MAX - rakam) / 10 )
        {
          tasmaKontrol();
        }
        else
        {
          B = B * 10 + rakam; //eski sayıyı sola kaydırdık ve yeni  sona ekler
        }
      }
      else if(basilanTus =='*') //eğer * bu tuşa basıldıysa sadece son girişi sil
      {
          B = B / 10;
      }
      else if(basilanTus == 'A')
      { //girileni kasaya ekler toplama
        if (B > 0 && A > INT32_MAX - B)
        { //toplama işlemi olduğu için sadece üst sınır kontrolü yapmamız yeterli 
          tasmaKontrol();
        }
        else
        {
        A = A + B;
        B = 0;
        }
      }
      else if(basilanTus == 'B')
      { // indirim olursa toplam tutardan çıkarma olur 
        if (B > 0 && A < INT32_MIN + B)
        { //burasıda çıkarma olduğu için alt sınır kontrol edilse sadece yeterli olur
          tasmaKontrol();
        }
        else
        {
        A = A - B;
        B = 0;
        }
      }
      else if(basilanTus == 'C')
      { //çarpma işlemi girilen değeri toplamla çarpar
        //burada çarpma var hem alt sınır hem üst sınır kontrol edilmeli 
        if ((A > 0 && B > 0 && A > INT32_MAX / B) || (A < 0 && B > 0 && A < INT32_MIN / B))
        {
          tasmaKontrol();
        } 
        else
        {
        A = A * B;
        B = 0;
        }
      }
      else if(basilanTus == 'D')
      { //para üstü hesabı verilen para toplam paradan büyükse farkını alırız
        if(B > A )
        { //buradada üst sınır kontrolü yapılmalı çümkü A negatif olabilir
          if (A < 0 && B > INT32_MAX + A)
          {
            tasmaKontrol();
          }
          else
          {
          A = B - A;
          B = 0;
          lcd.clear();
          lcd.setCursor(0,0);
          lcd.print("Para Ustu");
          lcd.setCursor(0,1);
          tutarYazdir(A);
          lcd.print(" TL");
          delay(1500);
          }
        }
        else if(A == B)
        { //eğer ödeme eşitse para üstü verilmeyeceğini belirttim
          A = 0;
          B = 0;
          lcd.clear();
          lcd.setCursor(0,0);
          lcd.print("Para Ustu Yok");
          delay(1500);
        }
        else if(B < A)
        { // ödeme eksikse uyarı gösterir değerler değişmeden
          lcd.clear();
          lcd.setCursor(0,0);
          lcd.print("Yetersiz Miktar");
          delay(1500);
        }
      }
      else if(basilanTus == '#')
      { // yeni müşteri hem girilen değeri hemde toplamı sıfırlarız
        A = 0;
        B = 0;
      }
      ekraniGuncelle(); // işlem bitince ekrani yeniler
  }
}