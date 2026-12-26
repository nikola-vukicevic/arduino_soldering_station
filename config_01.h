/* -------------------------------------------------------------------------- */
// Copyright (c) Nikola Vukićević 2025.
/* -------------------------------------------------------------------------- */
#define SAMPLE_SMOOTHING
#define ENCODER_DEBOUNCE
#define TEMP_READ_RATE         100  // milliseconds
#define TEMP_SAMP_AVG          10   // if smoothing is active, this is the size of temp samples buffer
                                    // (note: value should be set according to TEMP_READ_RATE)
#define TEMP_THRESHOLD_BEEP    150  // degrees Celsius
#define TEMP_THRESHOLD_SPIKE   5    // degrees Celsius
#define SENSOR_TEMP_REF        330  // degrees Celsius
#define SENSOR_NO_TIP_VALUE    960  // samples (roughly equals to 4.68V)
#define TIMER_BOUNCE           3000 // Default time (microseconds) between two consecutive
                                    // encoder readouts
/* -------------------------------------------------------------------------- */
#define PIN_BUTTON_1           5
#define PIN_BUTTON_2           6
#define MASK_PIN_BTN_1         0b00100000  // set according to value of PIN_BUTTON_1
#define MASK_PIN_BTN_2         0b01000000  // set accordint to value of PIN_BUTTON_2
#define PIN_BUZZER             A3  // Piezo buzzer
/* -------------------------------------------------------------------------- */
/* Display */
#define LED_ON_OLED_SMALL
#define COORD_X_LED            124 // 5 je ako treba da bude "levo"
#define COORD_Y_LED            54
/* -------------------------------------------------------------------------- */
/* Sensors info */
#define SENSOR_COUNT           2
#define SENSOR_EXISTS_01
#define SENSOR_EXISTS_02
//
const char SENSOR_01_NAME[] PROGMEM = "A21-1";
// #define SENSOR_01_NAME         "A21-1"
#define SENSOR_01_ADC_REF      465.0
#define SENSOR_01_SLOPE_LOW    0.905
#define SENSOR_01_SLOPE_HIGH   0.520
#define SENSOR_01_CALIBRATION  0
//
const char SENSOR_02_NAME[] PROGMEM = "A21-2";
// #define SENSOR_02_NAME         "A21-2"
#define SENSOR_02_ADC_REF      488.5
#define SENSOR_02_SLOPE_LOW    0.857
#define SENSOR_02_SLOPE_HIGH   0.650
#define SENSOR_02_CALIBRATION  0
/* -------------------------------------------------------------------------- */
