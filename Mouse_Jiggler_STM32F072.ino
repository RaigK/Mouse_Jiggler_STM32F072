#include <Mouse.h>

// Definition der LED-Pins auf dem STM32F072B-Discovery
// PC6 = LD3 (Rot), PC7 = LD6 (Blau), PC8 = LD4 (Orange), PC9 = LD5 (Grün)
const int leds[] = {PC6, PC7, PC8, PC9};
const int numLeds = 4;

unsigned long previousMillis = 0;
unsigned long currentInterval = 10000; // Start-Intervall (wird sofort überschrieben)

void setup() {
  // Alle LED-Pins als Ausgang definieren und initial ausschalten
  for (int i = 0; i < numLeds; i++) {
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], LOW);
  }
  
  // Zufallsgenerator über einen (hoffentlich) offenen analogen Pin initialisieren,
  // damit das Muster bei jedem Neustart des Boards wirklich neu ist.
  randomSeed(analogRead(PA0));
  
  // Initialisiert die USB-Maus-Emulation
  Mouse.begin();
  
  // Bestimme das allererste zufällige Intervall (zwischen 10.000 ms und 60.000 ms)
  currentInterval = random(1000, 2000);
}

void loop() {
  unsigned long currentMillis = millis();

  // Prüfen, ob das aktuell definierte, zufällige Intervall abgelaufen ist
  if (currentMillis - previousMillis >= currentInterval) {
    previousMillis = currentMillis;

    // 1. Neues zufälliges Intervall für den nächsten Durchlauf festlegen (10s - 60s)
    currentInterval = random(5000, 20000);

    // 2. Zufällige Verschiebung zwischen -3 und +3 Pixeln ermitteln
    // Die Funktion random(min, max) generiert Zahlen von min bis max-1.
    // Daher ( -3, 4 ) für einen Bereich von -3, -2, -1, 0, 1, 2, 3
    int moveX = random(-3, 4);
    int moveY = random(-3, 4);

    // Fallback, falls der Zufall exakt 0 für X und Y auswählt (keine Bewegung)
    if (moveX == 0 && moveY == 0) {
      moveX = 1; 
    }

    // 3. Maus bewegen
    Mouse.move(moveX, moveY, 0);

    // 4. LEDs in ein zufälliges Muster versetzen
    for (int i = 0; i < numLeds; i++) {
      // random(0, 2) generiert entweder 0 (LOW) oder 1 (HIGH)
      int randomState = random(0, 2);
      digitalWrite(leds[i], randomState ? HIGH : LOW);
    }
    
    // Anmerkung: Die LEDs bleiben nun in diesem zufälligen Muster leuchten,
    // bis das nächste Intervall abgelaufen ist und ein neues Muster gewürfelt wird.
  }
}