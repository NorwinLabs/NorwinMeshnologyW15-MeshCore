#include "MeshnologyW15Board.h"
#include <driver/gpio.h>

void MeshnologyW15Board::begin() {
  ESP32Board::begin();

  // VEXT powers the OLED. Keep the rail on from boot (the display still sleeps via
  // its own DISPLAYOFF command) and give the SSD1315 time to come up before it is driven.
  periph_power.begin();
  periph_power.claim();
  delay(PERIPHERAL_WARMUP_MS);

  esp_reset_reason_t reason = esp_reset_reason();
  if (reason == ESP_RST_DEEPSLEEP) {
    long wakeup_source = esp_sleep_get_ext1_wakeup_status();
    if (wakeup_source & (1 << P_LORA_DIO_1)) {  // received a LoRa packet (while in deep sleep)
      startup_reason = BD_STARTUP_RX_PACKET;
    }

    // NSS (GPIO39) is not an RTC pin on the ESP32-S3, so it was held with the digital GPIO hold.
    gpio_hold_dis((gpio_num_t)P_LORA_NSS);
    gpio_deep_sleep_hold_dis();
    rtc_gpio_deinit((gpio_num_t)P_LORA_DIO_1);
  }
}

void MeshnologyW15Board::onBeforeTransmit(void) {
#ifdef NEOPIXEL_LED
  neopixelWrite(NEOPIXEL_LED, NEOPIXEL_BRIGHTNESS, NEOPIXEL_BRIGHTNESS, NEOPIXEL_BRIGHTNESS);   // TX indicator on (white)
#endif
}

void MeshnologyW15Board::onAfterTransmit(void) {
#ifdef NEOPIXEL_LED
  neopixelWrite(NEOPIXEL_LED, 0, 0, 0);   // TX indicator off
#endif
}

void MeshnologyW15Board::enterDeepSleep(uint32_t secs, int pin_wake_btn) {
  esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_ON);

  // LR2021 IRQ (DIO7 -> GPIO21) is an RTC pin, so it can wake the chip
  rtc_gpio_set_direction((gpio_num_t)P_LORA_DIO_1, RTC_GPIO_MODE_INPUT_ONLY);
  rtc_gpio_pulldown_en((gpio_num_t)P_LORA_DIO_1);

  // Keep the radio deselected while asleep. GPIO39 is a digital-only pin: use the digital hold.
  digitalWrite(P_LORA_NSS, HIGH);
  gpio_hold_en((gpio_num_t)P_LORA_NSS);
  gpio_deep_sleep_hold_en();

  if (pin_wake_btn < 0) {
    esp_sleep_enable_ext1_wakeup((1L << P_LORA_DIO_1), ESP_EXT1_WAKEUP_ANY_HIGH);  // wake on: LoRa packet
  } else {
    esp_sleep_enable_ext1_wakeup((1L << P_LORA_DIO_1) | (1L << pin_wake_btn), ESP_EXT1_WAKEUP_ANY_HIGH);  // wake on: LoRa packet OR button
  }

  if (secs > 0) {
    esp_sleep_enable_timer_wakeup(secs * 1000000);
  }

  esp_deep_sleep_start();   // CPU halts here and never returns
}

void MeshnologyW15Board::powerOff() {
  enterDeepSleep(0);
}

uint16_t MeshnologyW15Board::getBattMilliVolts() {
  analogReadResolution(12);
  analogSetPinAttenuation(PIN_VBAT_READ, ADC_11db);
  uint32_t mv = 0;
  for (int i = 0; i < 8; i++) {
    mv += analogReadMilliVolts(PIN_VBAT_READ);   // uses the chip's eFuse ADC calibration
  }
  mv = mv / 8;

  return (uint16_t)(adc_mult * mv);
}

const char* MeshnologyW15Board::getManufacturerName() const {
  return "Meshnology W15";
}
