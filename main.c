// ==========================================
// PROJEKT: streetplaner
// ZIEL: Alle Pakete vom Postlager effizient (wenigste Züge) an Häuser (A-E) liefern
// ==========================================


#include <stdio.h>
#include <stdlib.h>


// 1. GRUNDSTRUKTUREN DEFINIEREN
// (Postlager, Häuser A-E, Postauto, Wegenetz/Straßen)
#include <stdio.h>
#include <stdlib.h>

// ==========================================
// 1. GRUNDSTRUKTUREN DEFINIEREN
// ==========================================

#define ANZAHL_PUNKTE 8

typedef struct {
    int x;
    int y;
    int pakete;
    int geliefert;
} Punkt;

typedef struct {
    int aktuelle_pos;
    int max_kapazitaet;
    int aktuelle_ladung;
} Postauto;

int main(void) {
    Punkt karte[ANZAHL_PUNKTE];
    Postauto auto1;
    int strassen[ANZAHL_PUNKTE][ANZAHL_PUNKTE] = { 0 };

    // Kleiner Testwert zum Prüfen
    auto1.max_kapazitaet = 10;
    karte[0].x = 0;
    karte[0].y = 0;

    printf("streetplaner gestartet! Auto-Kapazitaet: %d\n", auto1.max_kapazitaet);

    return 0;
}


// 2. STARTWERTE & EINGABEN ERFASSEN
// (Koordinaten, Pakete pro Haus, Summe im Lager, max. Auto-Kapazität)


// 3. BELADUNG & ROUTEN-ALGORITHMUS
// (Auto beladen, erreichbare Wege prüfen, Zustellung & Rückfahrten planen, Züge zählen)


// 4. ERGEBNISSE AUSGEBEN
// (Gelieferte Pakete an Häuser A - E, benötigte Gesamt-Züge)
