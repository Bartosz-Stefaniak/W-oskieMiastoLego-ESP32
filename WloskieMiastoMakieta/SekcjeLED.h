#ifndef SEKCJELED_H
#define SEKCJELED_H
#include "Konfiguracja.h"
#include "Fotorezystor.h"
#include "SekcjaPWM.h"

// --- INTERWAŁY ---
const unsigned long TURN_ON_INTERVAL  = 23000;  // 25 sekund
const unsigned long TURN_OFF_INTERVAL = 35000;  // 35 sekund

// --- STAN ---
unsigned long lastTransitionTime = 0;
int currentStep = 0;       // Sztywny krok sekwencji (0 do 6)
bool previousDarkState = false; // Zapamiętuje poprzedni stan, żeby wykryć moment zmiany

const int SECTION_COUNT = 6;

int onOrder[SECTION_COUNT] = {
  LED_SECTION_1,
  LED_SECTION_STREETLIGHTS,
  LED_SECTION_AMBIENTBUILDINGS,
  LED_SECTION_TERRACESPWM,
  LED_SECTION_2,
  LED_SECTION_3
};

int offOrder[SECTION_COUNT] = {
  LED_SECTION_TERRACESPWM,
  LED_SECTION_2,
  LED_SECTION_AMBIENTBUILDINGS,
  LED_SECTION_3,
  LED_SECTION_1,
  LED_SECTION_STREETLIGHTS
};

void resetSekcji() {
  for (int i = 0; i < SECTION_COUNT; i++) {
    if (onOrder[i] != LED_SECTION_TERRACESPWM) {
      digitalWrite(onOrder[i], LOW);
    }
  }
  disablePWM();
  currentStep = 0;
  lastTransitionTime = 0;
}

void initializeLEDs() {
  bool dark = isDark();
  unsigned long now = millis();

  // --- WYKRYWANIE ZMIANY (BEZWZGLĘDNY RESET) ---
  // Jeśli nagle zmieniły się warunki (np. było ciemno, a zrobiło się jasno)
  if (dark != previousDarkState) {
    previousDarkState = dark;
    currentStep = 0;          // Bezwzględnie zaczynamy nową sekwencję od kroku 0!
    lastTransitionTime = now; // Resetujemy zegar, aby pierwszy krok wykonał się od razu
    
    if (dark) Serial.println("--- Zmierzch: Rozpoczynam włączanie od zera ---");
    else      Serial.println("--- Świt: Rozpoczynam wyłączanie od zera ---");
  }

  // --- WŁĄCZANIE SEKWENCYJNE ---
  if (dark && currentStep < SECTION_COUNT) {
    // Pierwszy krok (currentStep == 0) leci od razu, kolejne po odliczeniu czasu
    if (currentStep == 0 || (now - lastTransitionTime) > TURN_ON_INTERVAL) {
      lastTransitionTime = now;

      int pin = onOrder[currentStep];
      if (pin != LED_SECTION_TERRACESPWM) {
        digitalWrite(pin, HIGH);
      } else {
        enablePWM();
      }

      Serial.print("Wlaczono sekcje na kroku: ");
      Serial.println(currentStep + 1);
      currentStep++; // Przechodzimy do kolejnego pinu w tablicy onOrder
    }
  }

  // --- WYŁĄCZANIE SEKWENCYJNE ---
  if (!dark && currentStep < SECTION_COUNT) {
    // Pierwszy krok wygaszania od razu, kolejne po odliczeniu czasu
    if (currentStep == 0 || (now - lastTransitionTime) > TURN_OFF_INTERVAL) {
      lastTransitionTime = now;

      int pin = offOrder[currentStep];
      if (pin != LED_SECTION_TERRACESPWM) {
        digitalWrite(pin, LOW); // Wymusza LOW, nawet jeśli pin już był wyłączony
      } else {
        disablePWM();
      }

      Serial.print("Wylaczono sekcje na kroku: ");
      Serial.println(currentStep + 1);
      currentStep++; // Przechodzimy do kolejnego pinu w tablicy offOrder
    }
  }
}

#endif