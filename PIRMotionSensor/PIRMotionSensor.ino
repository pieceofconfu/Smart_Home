#define PIR_PIN D2        // PIR sensörünün bağlı olduğu pin
#define LED_PIN D4         // Kart üzerindeki mavi LED (Dahili LED)

// Zamanlama değişkenleri
unsigned long sonHareketZamani = 0;
const long beklemeSuresi = 5000; // Hareket kesildikten sonra 5 saniye daha 1 kalsın

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  
  Serial.println("Sensör ısınıyor... (30 saniye hareket etmeyin)");
  digitalWrite(LED_PIN, HIGH); // Mavi LED ters mantık çalışır, HIGH söndürür.
  delay(30000); // PIR sensörünün kalibre olması için ilk açılış süresi
  Serial.println("Sensör Aktif!");
}

void loop() {
  int anlikDurum = digitalRead(PIR_PIN); // Sensörü oku
  int cikisDegeri = 0;

  if (anlikDurum == HIGH) {
    // Hareket algılandığı sürece burası çalışır
    sonHareketZamani = millis(); // Saati kaydet
    cikisDegeri = 1;
    digitalWrite(LED_PIN, LOW);   // Mavi LED'i yak (Hareket var)
    Serial.println("Hareket Algılandı! Durum: 1");
  } 
  else {
    // Sensör 0 oldu, ama 5 saniye geçmediyse hala 1 sayalım
    if (millis() - sonHareketZamani < beklemeSuresi) {
      cikisDegeri = 1;
      digitalWrite(LED_PIN, LOW); // LED hala yanık kalsın
      Serial.println("Hareket bitti ama 5 saniye kuralı aktif... Durum: 1");
    } 
    else {
      cikisDegeri = 0;
      digitalWrite(LED_PIN, HIGH); // LED'i söndür (Hareket yok)
      Serial.println("Süre doldu. Durum: 0");
    }
  }

  // Burada cikisDegeri'ni Firebase'e gönderebilirsin
  // Örn: Firebase.setInt("Hareket", cikisDegeri);

  delay(200); // İşlemciyi yormamak için kısa bir bekleme
}