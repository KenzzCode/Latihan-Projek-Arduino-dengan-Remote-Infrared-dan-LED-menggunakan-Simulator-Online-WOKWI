#include <Arduino.h>
#include <IRremote.hpp>   // gunakan IRremote versi 4.x


const int RECV_PIN = 2;   // Pin data sensor IR
const int LED_PIN  = 3;   // LED dikontrol pakai tombol "1"
const int LED_PIN_2  = 4;   // LED dikontrol pakai tombol "2"


// Nilai command dari tombol "1" (berdasarkan tabel kamu)
#define CMD_KEY_1 0x30    // Command = 48 decimal = 0x30
#define CMD_KEY_2 0x18


// Variabel untuk menyimpan status LED
bool ledState = false;


void setup() {
 Serial.begin(9600);
 delay(200);
 Serial.println("Sistem IR Remote + LED Toggle siap!");


 IrReceiver.begin(RECV_PIN, ENABLE_LED_FEEDBACK);


 pinMode(LED_PIN, OUTPUT);
 digitalWrite(LED_PIN, LOW);


 pinMode(LED_PIN_2, OUTPUT);
 digitalWrite(LED_PIN_2, LOW);


} 


void loop() {
 if (IrReceiver.decode()) {
   // Tampilkan data untuk debugging
   Serial.println("=== Data IR Diterima ===");
   Serial.println("");
   Serial.print("Protocol: ");
   Serial.println(IrReceiver.decodedIRData.protocol);
   Serial.print("Address: ");
   Serial.println(IrReceiver.decodedIRData.address, HEX);
   Serial.print("Command: ");
   Serial.println(IrReceiver.decodedIRData.command, HEX);
   Serial.println("=========================\n");


   // --- Logika Kontrol LED ---
   if (IrReceiver.decodedIRData.command == CMD_KEY_1) {


     Serial.println("Tombol 1 ditekan, LED berkedip");
     Serial.println("");
     digitalWrite(LED_PIN, HIGH);
     delay(300);
     digitalWrite(LED_PIN, LOW);
     delay(300);
     digitalWrite(LED_PIN, HIGH);
     delay(300);
     digitalWrite(LED_PIN, LOW);
     delay(300);
   }
  


   if (IrReceiver.decodedIRData.command == CMD_KEY_2) {


     Serial.println("Tombol 2 ditekan, LED berkedip");
     Serial.println("");
     digitalWrite(LED_PIN_2, HIGH);
     delay(300);
     digitalWrite(LED_PIN_2, LOW);
     delay(300);
     digitalWrite(LED_PIN_2, HIGH);
     delay(300);
     digitalWrite(LED_PIN_2, LOW);
     delay(300);
   }


   // Siap menerima sinyal berikutnya
   IrReceiver.resume();
 }


}
