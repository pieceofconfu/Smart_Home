#include <ESP8266WiFi.h>
#include <FirebaseArduino.h>
#include "ThingSpeak.h"
#include <Wire.h>

const char *ssid = "Erim";  // bağlanılacak olan kablosuz ağın SSID si
const char *password = "12345678";
//------------Thingspeak Bilgileri----------//
unsigned long kanal_numarasi = 3198792;
const char *writeAPIkeyim = "KLUSMOMT8UU5A0GT";
const char *readAPIkeyim = "QRMCPGK8G2KXGLPP";
//------------Firebase Bilgileri----------//
#define FIREBASE_HOST "iot2025-erim-default-rtdb.firebaseio.com"  // veritabanının linki
#define FIREBASE_AUTH "cbKrdYnlzKopkkhztp3zFMSLwOGEfWocvIEOMSgh"


#define MQ4_ANALOG A0
#define MQ4_DIGITAL D1
#define PIR_DIGITAL D2        // PIR sensörünün bağlı olduğu pin
#define LED_PIN D4         // Kart üzerindeki mavi LED (Dahili LED)

unsigned long sonHareketZamani = 0;
const long besSaniye = 5000; // Hareket kesildikten sonra 5 saniye daha 1 kalsın

WiFiClient Wifi_istemci;
void setup() {
  Serial.begin(9600);  //Seri iletişim hızı 9600 bps olarak ayarlanarak başlatılıyor.
  pinMode(MQ4_DIGITAL, INPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(PIR_DIGITAL, INPUT);
  delay(30000); // PIR sensörünün kalibre olması için ilk açılış süresi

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
  Serial.print("Alınan IP addresi: ");     // kablosuz ağdan alınan IP adresi
  Serial.println(WiFi.localIP());          // kablosuz ağdan alınan IP adresi
  Firebase.begin(FIREBASE_HOST, FIREBASE_AUTH);
}

void loop() {
  int hareket = sensor_Okuma();
  int gaz = gaz_Okuma();
  firebase_Hareket_Yazma(hareket);
  firebase_Gaz_Yazma(gaz);
  // thingspeak_Yazma(gaz);
}

int thingspeak_Okuma() {
  int cunos = ThingSpeak.readLongField(kanal_numarasi, 1, readAPIkeyim);
  delay(18000);
  WiFiClient Wifi_istemci;  // istemci nesnesi oluşturuldu
  return cunos;
}

void thingspeak_Yazma(int deger) {
  long Sonuc = ThingSpeak.writeField(kanal_numarasi, 2, deger, writeAPIkeyim);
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

void firebase_Gaz_Yazma(int deger) {
  Firebase.setInt("Gaz", deger);
  delay(250);
}

void firebase_Hareket_Yazma(int deger) {
  Firebase.setInt("Hareket", deger);
  delay(250);
}

int firebase_Okuma() {
  int firebaseDeger = Firebase.getInt("Sicaklik");
  //Serial.println(firebaseDeger);
  return firebaseDeger;
}

int sensor_Okuma() {
int anlikSensor = digitalRead(PIR_DIGITAL); // Sensörü oku
  unsigned long suAn = millis();

  if (anlikSensor == HIGH) {
    sonHareketZamani = suAn; // Hareket olduğu sürece kronometreyi sıfırla
    return 1; // Hareket var, direkt 1 döndür
  } 
  else {
    // Sensörde hareket yok, ama 5 saniyelik "hafıza" süresi doldu mu?
    if (suAn - sonHareketZamani < besSaniye) {
      return 1; // 5 saniye dolmadığı için hala 1 döndür
    } else {
      return 0; // Süre doldu, artık 0 döndür
    }
  }
}


int gaz_Okuma() {
  int gasValue = analogRead(MQ4_ANALOG);
  int dijital_deger = digitalRead(MQ4_DIGITAL);

  Serial.print("Analog: \n");
  Serial.print(gasValue);
 return gasValue;
}
