/*
 * This ESP32 code is created by esp32io.com
 *
 * This ESP32 code is released in the public domain
 *
 * For more detail (instruction and wiring diagram), visit https://esp32io.com/tutorials/esp32-rfid-nfc-door-lock-system
 */

#include <SPI.h>
#include <MFRC522.h>
#include <Keypad.h>


#define SS_PIN      5  // ESP32 pin GPIO5 
#define RST_PIN     21 // ESP32 pin GPIO27 
#define ROW_NUM     4 // four rows
#define COLUMN_NUM  4 // four columns
#define RELAY_PIN   14 // ESP32 pin GPIO32 connects to relay

char keys[ROW_NUM][COLUMN_NUM] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};
MFRC522 rfid(SS_PIN, RST_PIN);

// Placeholder UID; configure locally for bench testing only.
byte managerKeyUID[4] = {0, 0, 0, 0};
byte secretaryKeyUID[4] = {0, 0, 0, 0};   
byte pin_rows[ROW_NUM] = {12, 27, 26, 25}; // GPIO18, GPIO5, GPIO17, GPIO16 connect to the row pins
byte pin_column[COLUMN_NUM] = {33, 32, 2, 15};  // GPIO4, GPIO0, GPIO2 connect to the column pins
Keypad keypad = Keypad( makeKeymap(keys), pin_rows, pin_column, ROW_NUM, COLUMN_NUM );

const String password = ""; // Set locally; never commit live credentials.
String input_password;


void setup() {
  Serial.begin(9600);
  SPI.begin(); // init SPI bus
  rfid.PCD_Init(); // init MFRC522
  input_password.reserve(32); // maximum input characters is 33, change if needed
  pinMode(RELAY_PIN, OUTPUT); // initialize pin as an output.
  digitalWrite(RELAY_PIN, HIGH); // lock the door

  Serial.println("Tap an RFID/NFC tag on the RFID-RC522 reader");
}

void loop() {
  char key = keypad.getKey();
  if (key) {
    // Do not log keypad input.

    if (key == '*') {
      input_password = ""; // clear input password
    } else if (key == '#') {
      if (password.length() > 0 && password == input_password) {
        Serial.println("The password is correct, ACCESS GRANTED!");
        // DO YOUR WORK HERE
        digitalWrite(RELAY_PIN, LOW);  // unlock the door for 2 seconds
        delay(2000);
        digitalWrite(RELAY_PIN, HIGH);

      } else {
        Serial.println("The password is incorrect, ACCESS DENIED!");
      }

      input_password = ""; // clear input password
    } else {
      input_password += key; // append new character to input password string
    }
  }
  
  if (rfid.PICC_IsNewCardPresent()) { // new tag is available
    if (rfid.PICC_ReadCardSerial()) { // NUID has been readed
      MFRC522::PICC_Type piccType = rfid.PICC_GetType(rfid.uid.sak);

      if (rfid.uid.size == 4 && (managerKeyUID[0] || managerKeyUID[1] || managerKeyUID[2] || managerKeyUID[3]) && rfid.uid.uidByte[0] == managerKeyUID[0] &&
          rfid.uid.uidByte[1] == managerKeyUID[1] &&
          rfid.uid.uidByte[2] == managerKeyUID[2] &&
          rfid.uid.uidByte[3] == managerKeyUID[3] ) {
        Serial.println("The access is granted to manager");
        digitalWrite(RELAY_PIN, LOW);  // unlock the door for 2 seconds
        delay(2000);
        digitalWrite(RELAY_PIN, HIGH); // lock the door
      }
      else
      if (rfid.uid.size == 4 && (secretaryKeyUID[0] || secretaryKeyUID[1] || secretaryKeyUID[2] || secretaryKeyUID[3]) && rfid.uid.uidByte[0] == secretaryKeyUID[0] &&
          rfid.uid.uidByte[1] == secretaryKeyUID[1] &&
          rfid.uid.uidByte[2] == secretaryKeyUID[2] &&
          rfid.uid.uidByte[3] == secretaryKeyUID[3] ) {
        Serial.println("The access is granted to secretary");
        digitalWrite(RELAY_PIN, LOW);  // unlock the door for 2 seconds
        delay(2000);
        digitalWrite(RELAY_PIN, HIGH); // lock the door
      }
      else
      {
        Serial.println("Access denied");
      }

      rfid.PICC_HaltA(); // halt PICC
      rfid.PCD_StopCrypto1(); // stop encryption on PCD
    }
  }
}
