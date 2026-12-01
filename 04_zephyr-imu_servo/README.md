# 05 – Servo mit IMU-Neigung steuern

Neigt man das XIAO um die X-Achse, dreht der kontinuierliche Servo an D1 nach links oder rechts. Waagerecht entspricht Stopp; stärkere Neigung erhöht die Geschwindigkeit. Beim Start die Platine waagerecht halten, damit sie ihre Ruhelage kalibrieren kann.

Servo-Signal an D1 (PA1), passend extern versorgen und Servo-GND mit XIAO-GND verbinden.

```sh
pio run
pio run -t upload
pio device monitor -b 115200
```

## Zephyr APIs im Beispiel

- Sensor API: https://docs.zephyrproject.org/latest/doxygen/html/group__sensor__interface.html — Liest die X-, Y- und Z-Beschleunigung der integrierten IMU.
- PWM API: https://docs.zephyrproject.org/latest/doxygen/html/group__pwm__interface.html — Steuert Richtung und Geschwindigkeit des Servos mit PWM-Impulsen.
- Kernel Thread APIs: https://docs.zephyrproject.org/latest/doxygen/html/group__thread__apis.html — `k_msleep` bestimmt Abtastrate und Kalibrierungsabstand.
- printk: https://docs.zephyrproject.org/latest/doxygen/html/printk_8h.html — Zeigt Beschleunigungswerte, Drehrichtung und Impuls im seriellen Monitor.
