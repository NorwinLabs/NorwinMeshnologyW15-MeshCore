#include <Arduino.h>
#include "target.h"

MeshnologyW15Board board;

#if defined(P_LORA_SCLK)
  static SPIClass spi;
  RADIO_CLASS radio = new Module(P_LORA_NSS, P_LORA_DIO_1, P_LORA_RESET, P_LORA_BUSY, spi);
#else
  RADIO_CLASS radio = new Module(P_LORA_NSS, P_LORA_DIO_1, P_LORA_RESET, P_LORA_BUSY);
#endif

WRAPPER_CLASS radio_driver(radio, board);

ESP32RTCClock fallback_clock;
AutoDiscoverRTCClock rtc_clock(fallback_clock);

#if ENV_INCLUDE_GPS
  #include <helpers/sensors/MicroNMEALocationProvider.h>
  NmeaGpsDriver gps_driver(Serial1);
  MicroNMEALocationProvider nmea(gps_driver, &rtc_clock);
  EnvironmentSensorManager sensors = EnvironmentSensorManager(nmea);
#else
  EnvironmentSensorManager sensors;
#endif

#ifdef DISPLAY_CLASS
  DISPLAY_CLASS display(&board.periph_power);
  MomentaryButton user_btn(PIN_USER_BTN, 1000, true);
  UITask ui_task(&board, &display);
#endif

// The AM36 module's RF front end is switched by LR2021 DIO8..DIO11.
// DIO7 is the IRQ line to the ESP32 (GPIO21), so it is not part of this table.
const uint32_t rfswitch_dios[] = {
  RADIOLIB_LR2021_DIO8,
  RADIOLIB_LR2021_DIO9,
  RADIOLIB_LR2021_DIO10,
  RADIOLIB_LR2021_DIO11,
  RADIOLIB_NC,
};

static const Module::RfSwitchMode_t rfswitch_table[] = {
  //                    DIO8  DIO9  DIO10 DIO11
  { LR2021::MODE_STBY,  { LOW,  LOW,  LOW,  LOW  } },  // all paths off
  { LR2021::MODE_RX,    { LOW,  HIGH, LOW,  LOW  } },  // sub-GHz RX
  { LR2021::MODE_TX,    { HIGH, LOW,  LOW,  LOW  } },  // sub-GHz TX
  { LR2021::MODE_RX_HF, { LOW,  LOW,  HIGH, LOW  } },  // 2.4 GHz RX
  { LR2021::MODE_TX_HF, { LOW,  LOW,  LOW,  HIGH } },  // 2.4 GHz TX
  END_OF_MODE_TABLE,
};

bool radio_init() {
  fallback_clock.begin();
  rtc_clock.begin(Wire);

#if defined(P_LORA_SCLK)
  if (!radio.std_init(&spi)) return false;
#else
  if (!radio.std_init()) return false;
#endif

  // LR2021 programs its DIO functions over SPI, so this must follow begin().
  // RX/TX only start later, from the mesh loop, so every transfer uses the table.
  radio.setRfSwitchTable(rfswitch_dios, rfswitch_table);

  return true;
}

mesh::LocalIdentity radio_new_identity() {
  RadioNoiseListener rng(radio);
  return mesh::LocalIdentity(&rng);  // create new random identity
}
