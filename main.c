#include <stdio.h>
#include <stdlib.h>

// ==========================================
// PROJEKT: streetplaner
// ZIEL: Alle Pakete vom Postlager effizient (wenigste Züge) an Häuser (A-E) liefern
//       Regel: es werden keine Teillieferungen gemacht, sondern jedes Haus bekommt bei Lieferung alle Pakete auf einmal.
// ==========================================

// ==========================================
// 1. GRUNDSTRUKTUREN DEFINIEREN
// ==========================================

// Auf der Karte gibt es 7 rote Verbindungspunkte:
// 0 = Postlager (oben Mitte)
// 1 = Haus A (Ecke oben links)
// 2 = Haus B (Ecke oben rechts)
// 3 = Haus C (Ecke unten links)
// 4 = Haus D (Ecke unten rechts)
// 5 = Haus E (Mitte)
// 6 = Kreuzung unten (unten Mitte, Abzweigung zu Haus E)
#define ANZAHL_PUNKTE 7
#define ANZAHL_HAEUSER 5
#define MAX_KAPAZITAET 12
#define UNENDLICH 999999     // Platzhalter für "kein Weg vorhanden"
#define MAX_SCHRITTE 200     // Maximale Anzahl gespeicherter Aktionen

// Aktionstypen für das Protokoll
#define AKTION_LADEN 0
#define AKTION_FAHREN 1
#define AKTION_LIEFERN 2

// Bauplan für einen Ort auf der Karte (Lager, Haus oder Kreuzung)
typedef struct {
    int x;               // X-Koordinate
    int y;               // Y-Koordinate
    int pakete;          // Benötigte Pakete (bei Lager & Kreuzung = 0)
    int geliefert;       // Bereits gelieferte Pakete (startet bei 0)
} Punkt_t;

// Bauplan für das Postauto
typedef struct {
    int aktuelle_pos;    // Aktueller Standort (Index 0 bis 6, startet bei 0 = Lager)
    int max_kapazitaet;  // Maximale Paket-Kapazität im Auto
    int aktuelle_ladung; // Momentan geladene Pakete
    int zuege_gesamt;    // Bisher benötigte Züge (startet bei 0)
} Postauto_t;

// Bauplan für einen einzelnen Ablauf-Schritt (für Ausgabe & grafische HTML-Seite)
typedef struct {
    int typ;             // AKTION_LADEN, AKTION_FAHREN oder AKTION_LIEFERN
    int von;             // Startpunkt (Index 0 bis 6)
    int nach;            // Zielpunkt (Index 0 bis 6)
    int menge;           // Anzahl geladener/gelieferter Pakete (bei Fahren = 0)
    int zuege_aktuell;   // Gesamtzüge nach diesem Schritt
    int lager_rest;      // Restpakete im Lager nach diesem Schritt
    int auto_ladung;     // Pakete im Auto nach diesem Schritt
} Schritt_t;

// Einfache Hilfsfunktion statt abs(): macht aus einer negativen Zahl eine positive
int betrag(int zahl) {
    if (zahl < 0) {
        return -zahl;
    }
    return zahl;
}

// Berechnet die Züge zwischen zwei direkt verbundenen Punkten
int berechne_zuege(Punkt_t a, Punkt_t b) {
    return betrag(a.x - b.x) + betrag(a.y - b.y);
}

// Verbindet zwei Punkte in beide Richtungen (normale Straße, keine Einbahn)
void verbinde_beide(int strassen[ANZAHL_PUNKTE][ANZAHL_PUNKTE], Punkt_t karte[], int a, int b) {
    int z = berechne_zuege(karte[a], karte[b]);
    strassen[a][b] = z;
    strassen[b][a] = z;
}

int main(void) {
    // Array für alle 7 Orte auf der Karte
    Punkt_t karte[ANZAHL_PUNKTE] = { 0 };

    // Das Postauto anlegen (Position 0, Kapazität 0, Ladung 0, Züge 0)
    Postauto_t auto1 = { 0, 0, 0, 0 };

    // Paketbestand im Postlager (Summe aller Pakete für A-E)
    int lager_pakete = 0;

    // 2D-Array für die direkten Straßenverbindungen (speichert Züge von i nach j)
    int strassen[ANZAHL_PUNKTE][ANZAHL_PUNKTE] = { 0 };

    // 2D-Arrays für die kürzesten Wege
    int distanz[ANZAHL_PUNKTE][ANZAHL_PUNKTE] = { 0 };
    int naechster[ANZAHL_PUNKTE][ANZAHL_PUNKTE] = { 0 };

    // Protokoll für alle Abläufe
    Schritt_t protokoll[MAX_SCHRITTE] = { 0 };
    int anzahl_schritte = 0;

    // ==========================================
    // 2. STARTWERTE & EINGABEN ERFASSEN
    // ==========================================
    // (Koordinaten, Pakete pro Haus, Summe im Lager, max. Auto-Kapazität, Straßennetz)
    
    //2.1 Koordinaten für die 7 Punkte erfassen:
    // 0 = Lager, 1 = A, 2 = B, 3 = C, 4 = d, 5 = E, 6 = Kreuzung
    char* namen[ANZAHL_PUNKTE] = {
        "Postlager", "Haus A", "Haus B", "Haus C", "Haus D", "Haus E","Kreuzung"
    };
    printf("---Koordinaten eingeben (x y) ---\n");
    for (int i = 0; i < ANZAHL_PUNKTE; i++) {
        printf("%s (x y): ", namen[i]);
        scanf("%d %d", &karte[i].x, &karte[i].y);
    }

    //2.2 Alle Strassen zuerst auf Unendlich setzen (Abstand zu sich selbst = 0)
    for (int i = 0; i < ANZAHL_PUNKTE; i++) {
        for (int j = 0; j < ANZAHL_PUNKTE; j++) {
            if (i == j) {
                strassen[i][j] = 0;
            }
            else {
                strassen[i][j] = UNENDLICH;
            }
        }
    }
    //2.3 Die festen Strassenverbindungen eintragen (in beide Richtungen)
    verbinde_beide(strassen, karte, 1, 0); //Haus A <-> Postlager
    verbinde_beide(strassen, karte, 0, 2); //Postlager <-> Haus B
    verbinde_beide(strassen, karte, 1, 3); //Haus A <-> Haus C
    verbinde_beide(strassen, karte, 2, 4); //Haus B <-> Haus D
    verbinde_beide(strassen, karte, 3, 6); //Haus C <-> Kreuzung unten
    verbinde_beide(strassen, karte, 6, 4); //Krezung unten <-> Haus D
    verbinde_beide(strassen, karte, 6, 5); //Krezung unten <-> Haus E

    //2.4 Maximale Kapazität des Postautos abfragen
    
    // ==========================================
    // 3. BELADUNG & ROUTEN-ALGORITHMUS
    // ==========================================
    // (Kürzeste Wege berechnen, beste Reihenfolge ohne Teillieferung suchen, Rückfahrt zum Lager, Züge zählen)

    // ==========================================
    // 4. ERGEBNISSE AUSGEBEN
    // ==========================================
    // (Gelieferte Pakete an Häuser A-E, Rest im Lager/Auto, benötigte Gesamt-Züge)

    // ==========================================
    // 5. GRAFIK-DATEN EXPORTIEREN
    // ==========================================
    // (Ablauf für die 2D/3D-HTML-Visualisierung in route_daten.js speichern)

    return 0;
}