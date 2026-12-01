# 02 – LED blinken lassen

Schaltet die XIAO STM32C5 Onboard-LED an PB12 alle 200 ms um. `printk` meldet den Zustand über USB-CDC.

```sh
pio run
pio run -t upload
pio device monitor -b 115200
```

## Zephyr APIs im Beispiel

- GPIO API: https://docs.zephyrproject.org/latest/doxygen/html/group__gpio__interface.html — Konfiguriert und schaltet die Onboard-LED.
- Kernel Thread APIs: https://docs.zephyrproject.org/latest/doxygen/html/group__thread__apis.html — `k_msleep` wartet zwischen den Zustandswechseln.
- printk: https://docs.zephyrproject.org/latest/doxygen/html/printk_8h.html — Gibt den LED-Zustand im seriellen Monitor aus.

Verwendet `DT_ALIAS(led0)` aus dem Board-Devicetree; GPIO ist in `zephyr/prj.conf` aktiviert.
