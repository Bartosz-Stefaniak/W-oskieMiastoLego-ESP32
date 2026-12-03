# Włoskie Miasto LEGO – System Sterowania (ESP32 + Custom PCB)

Projekt makiety architektonicznej wzorowanej na architekturze Florencji i nie tylko, z tramwajem jeżdżącym po głównej ulicy, 6-strefowym oświetleniem i efektami dźwiękowymi. Całość oparta na autorskiej płytce PCB zaprojektowanej w **Altium Designer**.

## Główne komponenty (Hardware)
* **Mikrokontroler:** ESP32
* **Napęd i sterowanie ruchem:** Mostek H L298N + silnik DC z przekładnią 298:1 (100 RPM, 12V) napędzający tramwaj
* **Sterowanie oświetleniem:** 6x MOSFET N-Channel IRLZ44N (sterowanie oświetleniem)
* **System audio:** Moduł DFPlayer Mini (odtwarzanie sygnałów dźwiękowych tramwaju)
* **Zasilanie:** Zasilacze 12V / 3A (napęd) oraz 5V / 4A (oświetlenie, logika i audio)

## Zdjęcia i schematy
Krótki film działającego tramwaju: https://www.youtube.com/shorts/V64sNnZerI8
<img width="4000" height="2250" alt="IMG20260914155627" src="https://github.com/user-attachments/assets/c57e585d-70c8-457e-a9e2-b215ed7556dd" />
<img width="2250" height="4000" alt="IMG20260914155551" src="https://github.com/user-attachments/assets/f2af6507-7cd7-4f95-afd8-86094782f4f7" />
