#include <ESP8266WiFi.h>
#include <Servo.h>#include <ESP8266WiFi.h>
#include <Servo.h>
#include <Keypad.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Adafruit_Fingerprint.h>

// ---------------- WiFi SETTINGS -----------------
const char* ssid = "TIAwifi";
const char* password = "#tia@12345";

// ------------- SERVO SETUP -----------------------
Servo lockServo;
int servoPin = D4;
int LOCK_POS = 0;      // Locked position
int UNLOCK_POS = 90;   // Unlock position

// ------------- RFID SETUP ------------------------
#define SS_PIN D5
#define RST_PIN D1
MFRC522 rfid(SS_PIN, RST_PIN);

// ----------- FINGERPRINT SENSOR ------------------
SoftwareSerial fingerSerial(D1, D2); // RX, TX
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&fingerSerial);

// -------------- KEYPAD SETUP ---------------------
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {D5, D6, D7, D3};
byte colPins[COLS] = {D0, D4, D1, D2};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ------------- PUSH BUTTON -----------------------
int buttonPin = D3;

// ------------ PASSWORD ---------------------------
String masterPin = "1234";
String inputPin = "";

// =================================================
//                   SETUP
// =================================================
void setup() {
  Serial.begin(9600);

  // Servo
  lockServo.attach(servoPin);
  lockServo.write(LOCK_POS);

  // WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");

  // RFID
  SPI.begin();
  rfid.PCD_Init();

  // Fingerprint Sensor
  finger.begin(57600);
  if (finger.verifyPassword()) {
    Serial.println("Fingerprint Sensor Ready");
  } else {
    Serial.println("Fingerprint NOT Detected!");
  }

  // Button
  pinMode(buttonPin, INPUT_PULLUP);
}

// =================================================
//              DOOR CONTROL FUNCTION
// =================================================
void unlockDoor() {
  Serial.println("Door Unlocked!");
  lockServo.write(UNLOCK_POS);
  delay(3000);
  lockServo.write(LOCK_POS);
  Serial.println("Door Locked Again");
}

// =================================================
//                    LOOP
// =================================================
void loop() {

  // ---------------- KEYBOARD --------------------
  char key = keypad.getKey();
  if (key) {
    Serial.print("Key Pressed: ");
    Serial.println(key);

    if (key == '#') {  // Enter
      if (inputPin == masterPin) {
        unlockDoor();
      } else {
        Serial.println("Wrong PIN");
      }
      inputPin = "";
    } else {
      inputPin += key;
    }
  }

  // -------------- PUSH BUTTON -------------------
  if (digitalRead(buttonPin) == LOW) {
    Serial.println("Button Pressed → Unlocking");
    unlockDoor();
  }

  // -------------- RFID CHECK --------------------
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
    String tag = "";
    for (byte i = 0; i < rfid.uid.size; i++) {
      tag += String(rfid.uid.uidByte[i], HEX);
    }
    tag.toUpperCase();

    Serial.print("RFID Tag: "); Serial.println(tag);

    if (tag == "04A3B62719") {  // Your RFID Card UID
      unlockDoor();
    }
    rfid.PICC_HaltA();
  }

  // ----------- FINGERPRINT CHECK ----------------
  int result = finger.getImage();
  if (result == FINGERPRINT_OK) {
    result = finger.image2Tz();
    result = finger.fingerFastSearch();

    if (result == FINGERPRINT_OK) {
      Serial.println("Fingerprint matched!");
      unlockDoor();
    }
  }
}

#include <Keypad.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Adafruit_Fingerprint.h>

// ---------------- WiFi SETTINGS -----------------
const char* ssid = "TIAwifi";
const char* password = "#tia@12345";

// ------------- SERVO SETUP -----------------------
Servo lockServo;
int servoPin = D4;
int LOCK_POS = 0;      // Locked position
int UNLOCK_POS = 90;   // Unlock position

// ------------- RFID SETUP ------------------------
#define SS_PIN D5
#define RST_PIN D1
MFRC522 rfid(SS_PIN, RST_PIN);

// ----------- FINGERPRINT SENSOR ------------------
SoftwareSerial fingerSerial(D1, D2); // RX, TX
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&fingerSerial);

// -------------- KEYPAD SETUP ---------------------
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {D5, D6, D7, D3};
byte colPins[COLS] = {D0, D4, D1, D2};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ------------- PUSH BUTTON -----------------------
int buttonPin = D3;

// ------------ PASSWORD ---------------------------
String masterPin = "1234";
String inputPin = "";

// =================================================
//                   SETUP
// =================================================
void setup() {
  Serial.begin(9600);

  // Servo
  lockServo.attach(servoPin);
  lockServo.write(LOCK_POS);

  // WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");

  // RFID
  SPI.begin();
  rfid.PCD_Init();

  // Fingerprint Sensor
  finger.begin(57600);
  if (finger.verifyPassword()) {
    Serial.println("Fingerprint Sensor Ready");
  } else {
    Serial.println("Fingerprint NOT Detected!");
  }

  // Button
  pinMode(buttonPin, INPUT_PULLUP);
}

// =================================================
//              DOOR CONTROL FUNCTION
// =================================================
void unlockDoor() {
  Serial.println("Door Unlocked!");
  lockServo.write(UNLOCK_POS);
  delay(3000);
  lockServo.write(LOCK_POS);
  Serial.println("Door Locked Again");
}

// =================================================
//                    LOOP
// =================================================
void loop() {

  // ---------------- KEYBOARD --------------------
  char key = keypad.getKey();
  if (key) {
    Serial.print("Key Pressed: ");
    Serial.println(key);

    if (key == '#') {  // Enter
      if (inputPin == masterPin) {
        unlockDoor();
      } else {
        Serial.println("Wrong PIN");
      }
      inputPin = "";
    } else {
      inputPin += key;
    }
  }

  // -------------- PUSH BUTTON -------------------
  if (digitalRead(buttonPin) == LOW) {
    Serial.println("Button Pressed → Unlocking");
    unlockDoor();
  }

  // -------------- RFID CHECK --------------------
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
    String tag = "";
    for (byte i = 0; i < rfid.uid.size; i++) {
      tag += String(rfid.uid.uidByte[i], HEX);
    }
    tag.toUpperCase();

    Serial.print("RFID Tag: "); Serial.println(tag);

    if (tag == "04A3B62719") {  // Your RFID Card UID
      unlockDoor();
    }
    rfid.PICC_HaltA();
  }

  // ----------- FINGERPRINT CHECK ----------------
  int result = finger.getImage();
  if (result == FINGERPRINT_OK) {
    result = finger.image2Tz();
    result = finger.fingerFastSearch();

    if (result == FINGERPRINT_OK) {
      Serial.println("Fingerprint matched!");
      unlockDoor();
    }
  }
}
