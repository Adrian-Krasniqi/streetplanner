# streetplaner

Dies ist der Planer für mein FHV Programmier-Projekt in C.

Prinzipiell geht es in meinem Projekt um die optimierte Routenplanung.
Ich beziehe mich hier auf die Paktzustellung mit Routen-Optimierung. Mein Plan ist es, eine gewisse Anzahl an Paketen von einem Postlager in einem Postauto an beliebige Häuser zu liefern. Dies soll in einer angegebenen Zeit passieren. 
Schwierigkeiten die es in diesem Algorithmus geben wird sind unter anderem: 

- maximale Paket-Kapazität im Postauto. (Gewicht und Größe der Pakete lasse ich bei diesem Projekt komplett weg)
- Menge an Paketen die im Postlager sind und zugestellt werden sollten.
- Entfernung bzw. Weg vom Postlager zu den Häusern (da manche Häuser nur über bestimmte Straßen erreichbar sind).

- Ladung der Pakete in das Postauto (damit so effizient wie möglich zugestellt wird).
- Die Geschwindigkeit des Postautos, Straßenverhältnisse und ähnliches werden auch weggelassen.
- Statt Zeit gibt es Züge die benötigt werden für die Lieferungen.


Diese Faktoren müssen beachtet werden, damit der Algorithmus funktionieren kann.
Diese Fakten habe ich mir hier zusammen geschrieben und werde so Schritt für Schritt meinen Algorithmus entwickeln.




Ziel ist es alle Pakete vom Postlager mit dem Postauto an die Häuser zu liefern, welche Pakete erhalten und dabei die effizienteste Route zu ermitteln.

 Eingabe-Werte sind:
-  Pakete für Häuser (A-E)
- Pakete im Postlager
- Pakete welche in das Postauto passen
- Die Häuser sind als Koordinaten angegeben (x,y)

  Ausgabe-Werte:
  - Gelieferte Pakete an Häuser
  - Menge der Pakete im Postlager
  - Zeit (Züge) die benötigt wurden für die Lieferungen


