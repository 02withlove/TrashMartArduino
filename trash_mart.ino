#include <Servo.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define TRIG_HAND 2
#define ECHO_HAND 3
#define TRIG_FULL 4
#define ECHO_FULL 5
#define SERVO_PIN 6
#define LED_READY 7
#define LED_FULL 8
#define BUZZER 9

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

Servo tutup;

long duration;
int distance_hand, distance_full;
bool isOpen = false;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_HAND, OUTPUT);
  pinMode(ECHO_HAND, INPUT);
  pinMode(TRIG_FULL, OUTPUT);
  pinMode(ECHO_FULL, INPUT);
  pinMode(LED_READY, OUTPUT);
  pinMode(LED_FULL, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  
  tutup.attach(SERVO_PIN);
  tutup.write(0);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED gagal!"));
    for(;;);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 20);
  display.println("Smart Trash Bin");
  display.display();
  delay(2000);
}

int getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  return duration * 0.034 / 2;
}

void loop() {
  distance_hand = getDistance(TRIG_HAND, ECHO_HAND);
  distance_full = getDistance(TRIG_FULL, ECHO_FULL);

  Serial.print("Tangan: ");
  Serial.print(distance_hand);
  Serial.print(" cm | Penuh: ");
  Serial.print(distance_full);
  Serial.println(" cm");

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0,0);

  if (distance_full < 8) {
    digitalWrite(LED_FULL, HIGH);
    digitalWrite(LED_READY, LOW);
    tone(BUZZER, 1000);
    display.println("STATUS: PENUH!");
    display.println("Mohon kosongkan!");
    tutup.write(0);
    isOpen = false;
  } else {
    digitalWrite(LED_FULL, LOW);
    digitalWrite(LED_READY, HIGH);
    noTone(BUZZER);
    display.println("STATUS: SIAP");
    
    if (distance_hand < 15 && !isOpen) {
      display.println("Tangan terdeteksi...");
      tutup.write(90);
      isOpen = true;
      delay(3000);
    } else if (isOpen) {
      display.println("Menutup...");
      tutup.write(0);
      isOpen = false;
      delay(500);
    }
  }

  display.display();
  delay(300);
}