#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/pwm.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define IMU_NODE DT_ALIAS(imu0)
#define SERVO_PERIOD PWM_MSEC(20)
#define SERVO_STOP_US 1500
#define SERVO_MAX_DELTA_US 350
#define CALIBRATION_SAMPLES 20
#define SAMPLE_INTERVAL_MS 20
#define LOG_INTERVAL_MS 250
#define TILT_DEADZONE_UMS2 800000
#define TILT_MAX_UMS2 6000000

BUILD_ASSERT(DT_NODE_HAS_STATUS(IMU_NODE, okay), "imu0 is not enabled");

static const struct device *const imu = DEVICE_DT_GET(IMU_NODE);
static const struct pwm_dt_spec servo = PWM_DT_SPEC_GET(DT_NODELABEL(servo));

static int read_accel(struct sensor_value accel[3])
{
	int ret = sensor_sample_fetch(imu);
	if (ret < 0) {
		return ret;
	}
	return sensor_channel_get(imu, SENSOR_CHAN_ACCEL_XYZ, accel);
}

static int set_servo_pulse(uint32_t pulse_us)
{
	return pwm_set_dt(&servo, SERVO_PERIOD, PWM_USEC(pulse_us));
}

int main(void)
{
	struct sensor_value accel[3];
	int64_t baseline_x = 0;
	int64_t filtered_x = 0;
	int64_t last_log = 0;
	int err;

	printk("04 IMU -> Servo startet\n");
	if (!device_is_ready(imu)) {
		printk("FEHLER: IMU imu0 nicht bereit\n");
		return 0;
	}
	if (!pwm_is_ready_dt(&servo)) {
		printk("FEHLER: Servo-PWM nicht bereit\n");
		return 0;
	}
	err = set_servo_pulse(SERVO_STOP_US);
	if (err < 0) {
		printk("FEHLER: Servo-PWM konnte nicht gestartet werden: %d\n", err);
		return 0;
	}

	printk("IMU bereit (LSM6DS3TR-C); Servo D1/PA1 TIM2_CH2\n");
	printk("Bitte XIAO waagerecht halten: kalibriere Lage ...\n");
	for (int i = 0; i < CALIBRATION_SAMPLES; i++) {
		err = read_accel(accel);
		if (err < 0) {
			printk("FEHLER: IMU Lesen: %d\n", err);
			return 0;
		}
		baseline_x += sensor_value_to_micro(&accel[0]);
		k_msleep(50);
	}
	baseline_x /= CALIBRATION_SAMPLES;
	filtered_x = baseline_x;
	printk("Kalibrierung fertig; X-Basis=%lld micro m/s^2\n",
	       (long long)baseline_x);
	printk("Neigung X: links/rechts drehen, waagerecht=Stopp\n");

	while (1) {
		err = read_accel(accel);
		if (err < 0) {
			printk("FEHLER: IMU Lesen: %d\n", err);
			set_servo_pulse(SERVO_STOP_US);
			k_msleep(SAMPLE_INTERVAL_MS);
			continue;
		}

		int64_t x = sensor_value_to_micro(&accel[0]);
		int64_t y = sensor_value_to_micro(&accel[1]);
		int64_t z = sensor_value_to_micro(&accel[2]);
		filtered_x += (x - filtered_x) / 4;
		int64_t tilt = filtered_x - baseline_x;
		int64_t magnitude = tilt < 0 ? -tilt : tilt;
		uint32_t delta_us = 0;
		if (magnitude > TILT_DEADZONE_UMS2) {
			int64_t usable = magnitude - TILT_DEADZONE_UMS2;
			int64_t span = TILT_MAX_UMS2 - TILT_DEADZONE_UMS2;
			if (usable > span) {
				usable = span;
			}
			delta_us = (uint32_t)(usable * SERVO_MAX_DELTA_US / span);
		}

		uint32_t pulse_us = SERVO_STOP_US;
		if (tilt < 0) {
			pulse_us -= delta_us;
		} else {
			pulse_us += delta_us;
		}
		err = set_servo_pulse(pulse_us);
		if (err < 0) {
			printk("FEHLER: Servo PWM: %d\n", err);
		}

		int64_t now = k_uptime_get();
		if (now - last_log >= LOG_INTERVAL_MS) {
			printk("accel x=%lld y=%lld z=%lld micro m/s^2 | Neigung=%s | Puls=%u us\n",
			       (long long)x, (long long)y, (long long)z,
			       tilt < 0 ? "links" : "rechts", pulse_us);
			last_log = now;
		}
		k_msleep(SAMPLE_INTERVAL_MS);
	}
}
