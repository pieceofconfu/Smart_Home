#include <ESP8266WiFi.h>
#include <FirebaseArduino.h>
#include "ThingSpeak.h"
#include <Wire.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 ekran(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const char *ssid = "Erim";  // bağlanılacak olan kablosuz ağın SSID si
const char *password = "12345678";
//------------Thingspeak Bilgileri----------//
unsigned long kanal_numarasi = 3198792;
const char *writeAPIkeyim = "KLUSMOMT8UU5A0GT";
const char *readAPIkeyim = "QRMCPGK8G2KXGLPP";
//------------Firebase Bilgileri----------//
#define FIREBASE_HOST "iot2025-erim-default-rtdb.firebaseio.com"  // veritabanının linki
#define FIREBASE_AUTH "cbKrdYnlzKopkkhztp3zFMSLwOGEfWocvIEOMSgh"

//long deger = 111;

int ADC_okunan = 0;          // adc'den okunana ham değer
float sensor_gerilim = 0.0;  // sensorden okunan degerin gerilim karsiligi mV cinsinden
int sicaklik = 0.0;

WiFiClient Wifi_istemci;
void setup() {
  Serial.begin(9600);  //Seri iletişim hızı 9600 bps olarak ayarlanarak başlatılıyor.
  pinMode(D0, OUTPUT);
  pinMode(D1, OUTPUT);
  pinMode(D2, OUTPUT);
  pinMode(D3, OUTPUT);
  pinMode(D4, OUTPUT);
  pinMode(D5,INPUT);
  pinMode(D6, OUTPUT);
  delay(1000);
  ekran.begin(SSD1306_SWITCHCAPVCC, 0x3C);  //Display başlatılıyor ve adresi belirtiliyor (0x3c)
  ekran.clearDisplay();                     //Display temizleniyor
  ekran.setTextSize(2);                     // Yazı boyutu ayarlanıyor.(10x14)
  ekran.setTextColor(WHITE);                // Yazı rengi ayarlanıyor. (white veya black)
  ekran.setCursor(0,0);                    // İmleç sol üst köşeye alınıyor.
  ekran.println("Evinize\nHosgeldiniz");    // Yazımız ekrana gönderiliyor ve bir alt satıra geçiliyor.
  ekran.display();
  delay(1000);

  Serial.println("Wifi agina baglaniliyor");

  WiFi.mode(WIFI_STA);         //ESP8266 istasyon moduna alınıyor.
  WiFi.begin(ssid, password);  //SSID ve şifre girilierek wifi başlatılıyor.

  //------- Wifi ağına bağlanıncaya kadar beklenilen kısım ------------
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);  // Bu arada her 500 ms de bir seri ekrana yan yana noktalar yazdırılarak
    Serial.print(".");
    ThingSpeak.begin(Wifi_istemci);  //görsellik sağlanıyor.
  }
  //-------------------------------------------------------------------

  Serial.println("");                      //Bir alt satıra geçiliyor.
  Serial.println("Bağlantı sağlandı...");  //seri ekrana bağlantının kurulduğu bilgisi gönderiliyor.

  Serial.print("Alınan IP addresi: ");  // kablosuz ağdan alınan IP adresi
  Serial.println(WiFi.localIP());       // kablosuz ağdan alınan IP adresi

  Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);
}

void loop() {
  // put your main code here, to run repeatedly:
  int sicaklik = sicaklik_Okuma();
  int gaz = firebase_Gaz_Okuma();
  int hareket = firebase_Hareket_Okuma();
  //int Sicaklik = thingspeak_Okuma();
  if (sicaklik > 27) {
    fire_Mode();
  } 

  else if (gaz >=800){
    gaz_Mode();
  }

  else if (hareket ==1){
    hirsiz_Mode();
  }

  else {
    digitalWrite(D6, LOW);
    ekran.clearDisplay();
    ekran.setCursor(0, 0);
    ekran.println("Evinize\nHosgeldiniz");
    ekran.display();
  }
  firebase_Okuma();
  firebase_Sicaklik_Yazma(sicaklik);
  firebase_String_Yazma();
  //thingspeak_Yazma(sicaklik);
}

int thingspeak_Okuma() {
  int cunos = ThingSpeak.readLongField(kanal_numarasi, 1, readAPIkeyim);
  delay(18000);
  WiFiClient Wifi_istemci;  // istemci nesnesi oluşturuldu
  return cunos;
}

void thingspeak_Yazma(int deger) {
  long Sonuc = ThingSpeak.writeField(kanal_numarasi, 1, deger, writeAPIkeyim);
  if (Sonuc == 200)
    Serial.println("Thingspeak Veri yazildi");

  else
    Serial.println("Hata, veri yazilamadi");

  delay(18000);
  WiFiClient Wifi_istemci;  // istemci nesnesi oluşturuldu
}
void firebase_String_Yazma() {
  Firebase.setString("Merhaba", "Dunya");
  delay(250);
}

void firebase_Sicaklik_Yazma(int deger) {
  Firebase.setInt("Sicaklik", deger);
  delay(250);
}

int firebase_Okuma() {
  // Firebase'den "Sicaklik" etiketindeki değeri oku
  int firebaseDeger = Firebase.getInt("Sicaklik");
  //Serial.println(firebaseDeger);
  return firebaseDeger;
}

int firebase_Gaz_Okuma() {
  // Firebase'den "Sicaklik" etiketindeki değeri oku
  int firebaseDeger = Firebase.getInt("Gaz");
  //Serial.println(firebaseDeger);
  return firebaseDeger;
}

int firebase_Hareket_Okuma() {
  // Firebase'den "Sicaklik" etiketindeki değeri oku
  int firebaseDeger = Firebase.getInt("Hareket");
  //Serial.println(firebaseDeger);
  return firebaseDeger;
}

int sicaklik_Okuma() {
  ADC_okunan = analogRead(A0);                      // ADC yi oku, A0 girişine bağlı LM35
  sensor_gerilim = (ADC_okunan * 1000.0) / 1023.0;  //bu kismin açıklaması en alttadır
  int sicaklik = sensor_gerilim / 10.0;
  return sicaklik;
}

void fire_Mode() {
  //beeper çalıp susacak alarm niteliğinde
  //servo çalışacak havalandırma niteliğinde
  //ışıklar şimşek yapacak alarm niteliğinde
  //loopun içinde kontrolü yapıp bu fonksiyonu çağıracağız
  //if sicaklik>100: fire_Mode();
  Serial.println("ABOVVVVVVVVV");
  ekran.clearDisplay();
  ekran.setCursor(0, 0);
  ekran.println("!YANGIN!\n!YANGIN!\n!YANGIN!");  // Yazımız ekrana gönderiliyor ve bir alt satıra geçiliyor.
  ekran.display();                                // Ekrana gönderilen yazıların tamamı gösteriliyor.
  digitalWrite(D6, HIGH);
  digitalWrite(D4, HIGH); // Alarm çal
  digitalWrite(D3, HIGH); 
  delay(1000);
  digitalWrite(D4, LOW);
  digitalWrite(D3, LOW); 
}

void hirsiz_Mode() {
  //beeper çalıp susacak alarm niteliğinde
  //servo çalışacak havalandırma niteliğinde
  //ışıklar şimşek yapacak alarm niteliğinde
  //loopun içinde kontrolü yapıp bu fonksiyonu çağıracağız
  //if sicaklik>100: fire_Mode();
  Serial.println("ABOVVVVVVVVV");
  ekran.clearDisplay();
  ekran.setCursor(0, 0);
  ekran.println("!HIRSIZ!\n!HIRSIZ!\n!HIRSIZ!");  // Yazımız ekrana gönderiliyor ve bir alt satıra geçiliyor.
  ekran.display();                                // Ekrana gönderilen yazıların tamamı gösteriliyor.
  digitalWrite(D6, HIGH);
  digitalWrite(D4, HIGH); // Alarm çal
  digitalWrite(D3, HIGH); 
  delay(1000);
  digitalWrite(D4, LOW);
  digitalWrite(D3, LOW); 
}

void gaz_Mode() {
  //beeper çalıp susacak alarm niteliğinde
  //servo çalışacak havalandırma niteliğinde
  //ışıklar şimşek yapacak alarm niteliğinde
  //loopun içinde kontrolü yapıp bu fonksiyonu çağıracağız
  //if sicaklik>100: fire_Mode();
  Serial.println("ABOVVVVVVVVV");
  ekran.clearDisplay();
  ekran.setCursor(0, 0);
  ekran.println("!GAZ!\n!KACAGI!\n!MEVCUT!");  // Yazımız ekrana gönderiliyor ve bir alt satıra geçiliyor.
  ekran.display();                                // Ekrana gönderilen yazıların tamamı gösteriliyor.
  digitalWrite(D6, HIGH);
  digitalWrite(D4, HIGH); // Alarm çal
  digitalWrite(D3, HIGH); 
  delay(1000);
  digitalWrite(D4, LOW);
  digitalWrite(D3, LOW); 
}