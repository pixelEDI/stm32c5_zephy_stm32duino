# 04 – GS92R mit Tastern und Poti steuern

Steuert den kontinuierlich drehenden Servo an D1 (PA1): D2 schaltet links ein/aus, D3 schaltet rechts ein/aus. Das Poti an D0 (PA0) regelt die Geschwindigkeit; Mittelstellung stoppt den Servo, weiter nach außen erhöht die Geschwindigkeit.

Taster jeweils zwischen D2/D3 und GND anschließen. Servo-Signal an D1, Servo passend extern versorgen und die Masse der Versorgung mit GND des XIAO verbinden.

```sh
pio run
pio run -t upload
pio device monitor -b 115200
```

## Zephyr APIs im Beispiel

- ADC API: https://docs.zephyrproject.org/latest/doxygen/html/group__adc__interface.html — Liest den Potiwert zur Geschwindigkeitsregelung ein.
- GPIO API: https://docs.zephyrproject.org/latest/doxygen/html/group__gpio__interface.html — Liest die Taster an D2 und D3 als Ein/Aus-Schalter.
- PWM API: https://docs.zephyrproject.org/latest/doxygen/html/group__pwm__interface.html — Erzeugt das Steuersignal für Richtung und Geschwindigkeit des Servos.
- Kernel Thread APIs: https://docs.zephyrproject.org/latest/doxygen/html/group__thread__apis.html — `k_msleep` taktet die wiederholte Abfrage von Tastern und Poti.
- printk: https://docs.zephyrproject.org/latest/doxygen/html/printk_8h.html — Meldet Start, Tasterwechsel, Messwerte und Fehler im seriellen Monitor.
