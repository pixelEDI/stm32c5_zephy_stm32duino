#include <zephyr/device.h>
#include <zephyr/drivers/adc.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/pwm.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define POT_ADC ADC_DT_SPEC_GET(DT_PATH(zephyr_user))
#define SERVO_PERIOD PWM_MSEC(20)
#define SERVO_STOP PWM_USEC(1500)
#define SERVO_MAX_SPEED PWM_USEC(400)
#define BUTTON_DEBOUNCE_MS 30
#define POT_PRINT_INTERVAL_MS 500

static const struct gpio_dt_spec button_left =
    GPIO_ https : // docs.zephyrproject.org/latest/doxygen/html/printk_8h.htmlDT_SPEC_GET(DT_ALIAS(button_left),
                  // gpios);
                  static const struct gpio_dt_spec button_right =
                      GPIO_DT_SPEC_GET(DT_ALIAS(button_right), gpios);
static const struct pwm_dt_spec servo = PWM_DT_SPEC_GET(DT_NODELABEL(servo));

static int set_servo_pulse(uint32_t pulse) {
  int err = pwm_set_dt(&servo, SERVO_PERIOD, pulse);
  if (err) {
    printk("PWM Fehler: %d (Periode %u ns, Puls %u ns)\n", err,
           (uint32_t)SERVO_PERIOD, pulse);
  }
  return err;
}

int main(void) {
  const struct adc_dt_spec pot = POT_ADC;
  uint16_t raw;
  struct adc_sequence sequence = {
      .buffer = &raw,
      .buffer_size = sizeof(raw),
  };
  int err;
  bool left_candidate = false;
  bool right_candidate = false;
  bool left_pressed = false;
  bool right_pressed = false;
  bool running_left = false;
  bool running_right = false;
  int64_t left_changed_at = 0;
  int64_t right_changed_at = 0;
  int64_t last_pot_print = 0;

  printk("03 Servo-Test startet\n");
  printk("ADC bereit=%d, D2 GPIO bereit=%d, D3 GPIO bereit=%d, PWM bereit=%d\n",
         adc_is_ready_dt(&pot), gpio_is_ready_dt(&button_left),
         gpio_is_ready_dt(&button_right), pwm_is_ready_dt(&servo));
  if (!adc_is_ready_dt(&pot) || !gpio_is_ready_dt(&button_left) ||
      !gpio_is_ready_dt(&button_right) || !pwm_is_ready_dt(&servo)) {
    printk("FEHLER: Ein Geraet ist nicht bereit\n");
    return 0;
  }
  err = adc_channel_setup_dt(&pot);
  if (err) {
    printk("FEHLER: ADC Setup: %d\n", err);
    return 0;
  }
  adc_sequence_init_dt(&pot, &sequence);
  if (gpio_pin_configure_dt(&button_left, GPIO_INPUT) ||
      gpio_pin_configure_dt(&button_right, GPIO_INPUT)) {
    printk("FEHLER: Taster Setup\n");
    return 0;
  }
  printk("PWM Setup: D1/PA1 TIM2_CH2, Periode=%u ns, Stop-Puls=%u ns\n",
         (uint32_t)SERVO_PERIOD, (uint32_t)SERVO_STOP);
  if (set_servo_pulse(SERVO_STOP)) {
    printk("FEHLER: Servo PWM initialisieren fehlgeschlagen\n");
    return 0;
  }

  printk("Bereit. D2 schaltet links ein/aus, D3 schaltet rechts ein/aus.\n");
  printk("Poti D0 regelt die Geschwindigkeit: Mitte=Stop, weiter vom "
         "Mittelpunkt=schneller.\n");
  while (1) {
    int left = gpio_pin_get_dt(&button_left);
    int right = gpio_pin_get_dt(&button_right);
    int64_t now = k_uptime_get();

    if (left < 0 || right < 0) {
      printk("FEHLER: Taster lesen D2=%d D3=%d\n", left, right);
    } else {
      bool left_now = left != 0;
      bool right_now = right != 0;

      if (left_now != left_candidate) {
        left_candidate = left_now;
        left_changed_at = now;
      } else if (left_now != left_pressed &&
                 now - left_changed_at >= BUTTON_DEBOUNCE_MS) {
        left_pressed = left_now;
        if (left_pressed) {
          running_left = !running_left;
          running_right = false;
          printk("D2 Klick: Drehrichtung links %s\n",
                 running_left ? "EIN" : "AUS");
        }
      }
      if (right_now != right_candidate) {
        right_candidate = right_now;
        right_changed_at = now;
      } else if (right_now != right_pressed &&
                 now - right_changed_at >= BUTTON_DEBOUNCE_MS) {
        right_pressed = right_now;
        if (right_pressed) {
          running_right = !running_right;
          running_left = false;
          printk("D3 Klick: Drehrichtung rechts %s\n",
                 running_right ? "EIN" : "AUS");
        }
      }
    }

    err = adc_read_dt(&pot, &sequence);
    if (err) {
      printk("ADC Lesen fehlgeschlagen: %d\n", err);
    } else {
      uint32_t distance = raw > 2048U ? raw - 2048U : 2048U - raw;
      uint32_t speed = distance * SERVO_MAX_SPEED / 2048U;
      uint32_t pulse = SERVO_STOP;
      if (running_left) {
        pulse = SERVO_STOP - speed;
      } else if (running_right) {
        pulse = SERVO_STOP + speed;
      }
      set_servo_pulse(pulse);
      if (now - last_pot_print >= POT_PRINT_INTERVAL_MS) {
        printk("D0 raw=%u | %s | Puls=%u ns\n", raw,
               running_left    ? "LINKS"
               : running_right ? "RECHTS"
                               : "STOP",
               pulse);
        last_pot_print = now;
      }
    }
    k_msleep(10);
  }
}
