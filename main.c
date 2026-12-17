#include <stdio.h>
#include <stdlib.h>

// ==========================================
// PROJEKT: streetplaner
// ZIEL: Alle Pakete vom Postlager effizient (wenigste Züge) an Häuser (A-E) liefern
// ==========================================

// ==========================================
// 1. GRUNDSTRUKTUREN DEFINIEREN
// ==========================================

// Auf der Karte gibt es 8 rote Verbindungspunkte:
// 0 = Postlager
// 1 = Haus A
// 2 = Haus B
// 3 = Haus C
// 4 = Haus D
// 5 = Haus E
// 6 = Kreuzung unten (unterhalb von C)
// 7 = Kreuzung rechts (Ende der Einbahnstraße von C)
#define ANZAHL_PUNKTE 8
#define MAX_KAPAZITAET 12

// Bauplan für einen Ort auf der Karte (Lager, Haus oder Kreuzung)
typedef struct {
    int x;               // X-Koordinate
    int y;               // Y-Koordinate
    int pakete;          // Benötigte Pakete (bei Lager & Kreuzungen = 0)
    int geliefert;       // Bereits gelieferte Pakete (startet bei 0)
} Punkt;

// Bauplan für das Postauto
typedef struct {
    int aktuelle_pos;    // Aktueller Standort (Index 0 bis 7, startet bei 0 = Lager)
    int max_kapazitaet;  // Maximale Paket-Kapazität im Auto (12 Pakete)
    int aktuelle_ladung; // Momentan geladene Pakete
} Postauto;

// Einfache Hilfsfunktion statt abs(): macht aus einer negativen Zahl eine positive
int betrag(int zahl) {
    if (zahl < 0) {
        return -zahl;
    }
    return zahl;
}

int main(void) {
    // Array für alle 8 Orte auf der Karte
    Punkt karte[ANZAHL_PUNKTE] = { 0 };

    // Das Postauto anlegen
    Postauto auto1 = { 0, 0, 0 };

    // 2D-Array für die Straßenverbindungen (speichert Züge von Punkt i nach Punkt j)
    // 0 = keine direkte Straße vorhanden (wichtig für deine Einbahnstraße!)
    int strassen[ANZAHL_PUNKTE][ANZAHL_PUNKTE] = { 0 };

    // ==========================================
    // 2. STARTWERTE & EINGABEN ERFASSEN
    // ==========================================
    // (Koordinaten, Pakete pro Haus, Summe im Lager, max. Auto-Kapazität, Straßennetz)

    // ==========================================
    // 3. BELADUNG & ROUTEN-ALGORITHMUS
    // ==========================================
    // (Auto beladen, erreichbare Wege prüfen, Zustellung & Rückfahrten planen, Züge zählen)

    // ==========================================
    // 4. ERGEBNISSE AUSGEBEN
    // ==========================================
    // (Gelieferte Pakete an Häuser A-E, benötigte Gesamt-Züge)

    return 0;
}
