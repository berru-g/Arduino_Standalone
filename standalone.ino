#include <Servo.h>

// ===== BROCHES =====
const int SERVO1_PIN = 9;   // Servo 1
const int SERVO2_PIN = 10;  // Servo 2
const int TRIG_PIN   = 2;   // HC-SR04 Trigger
const int ECHO_PIN   = 3;   // HC-SR04 Echo
const int LED_PIN    = 13;  // LED intégrée

// ===== PARAMÈTRES =====
const int DETECTION_THRESHOLD = 40;  // Seuil de détection (cm)
const int MIN_DISTANCE = 2;          // Distance minimale pour éviter le bruit (cm)
const int FLAP_DELAY = 15;           // Délai entre chaque degré (ms)

Servo servo1;
Servo servo2;
bool wasDetected = false;           // État de détection précédent

void setup() {
  Serial.begin(9600);
  servo1.attach(SERVO1_PIN);
  servo2.attach(SERVO2_PIN);
  pinMode(LED_PIN, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Position initiale des servos à 0°
  servo1.write(0);
  servo2.write(0);

  Serial.println("=== SYSTÈME PRÊT ===");
  Serial.println("En attente de détection (< 40 cm)...");
}

float measureDistance() {
  // Envoie une impulsion de 10 µs sur TRIG
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Mesure le temps de retour sur ECHO
  long duration = pulseIn(ECHO_PIN, HIGH);

  // Convertit en distance (cm)
  return duration * 0.0343 / 2;
}

void flapWings() {
  // Mouvement de 0° à 180° (ouverture)
  for (int angle = 0; angle <= 180; angle++) {
    servo1.write(angle);
    servo2.write(angle);
    delay(FLAP_DELAY);
  }
  // Mouvement de 180° à 0° (fermeture)
  for (int angle = 180; angle >= 0; angle--) {
    servo1.write(angle);
    servo2.write(angle);
    delay(FLAP_DELAY);
  }
}

void blinkLED(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(200);
    digitalWrite(LED_PIN, LOW);
    delay(200);
  }
}

void loop() {
  float distance = measureDistance();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Détection d'un obstacle dans la plage [2 cm, 40 cm]
  bool currentlyDetected = (distance < DETECTION_THRESHOLD && distance > MIN_DISTANCE);

  // ===== NOUVELLE DÉTECTION =====
  if (currentlyDetected && !wasDetected) {
    wasDetected = true;
    Serial.println("⚠️  OBSTACLE DÉTECTÉ !");

    // Clignote la LED D13 2 fois
    blinkLED(2);

    // Exécute 4 battements d'ailes
    for (int i = 0; i < 4; i++) {
      Serial.print("  Battement ");
      Serial.print(i + 1);
      Serial.println("/4");
      flapWings();
    }
    Serial.println("  => 4 battements terminés.");
  }
  // ===== FIN DE DÉTECTION =====
  else if (!currentlyDetected && wasDetected) {
    wasDetected = false;
    Serial.println("Obstacle disparu. Système prêt.");
  }

  delay(50); // Délai pour éviter la surcharge
}