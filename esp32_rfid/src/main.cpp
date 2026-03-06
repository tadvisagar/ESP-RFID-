#include <WiFi.h>
#include <ArduinoOTA.h>
#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 5// GPIO pin connected to the Slave Select (SS) pin of the MFRC522 module
#define RST_PIN 22// GPIO pin connected to the Reset (RST) pin of the MFRC522 module

MFRC522 rf_reder(SS_PIN, RST_PIN);

const char* ssid = "Sagar";
const char* password = "8830841948";

void setup() 
{
  Serial.begin(115200);
  SPI.begin();
  rf_reder.PCD_Init();

  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) 
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  ArduinoOTA.begin();
  Serial.println("Ready for OTA");
}

void loop()
 {
  ArduinoOTA.handle();   // VERY IMPORTANT

  if (!rf_reder.PICC_IsNewCardPresent())// If a new card is present, then do the following
    return;

  if (!rf_reder.PICC_ReadCardSerial())// If a new card is present and can be read, then do the following
    return;

  Serial.print("UID_NUMBER: ");

  for (byte i = 0; i < rf_reder.uid.size; i++)// Print the UID of the card
   {
    Serial.print(rf_reder.uid.uidByte[i], HEX);// Print the UID in hexadecimal format
    Serial.print(" ");
  }

  Serial.println();
  delay(1000);
}