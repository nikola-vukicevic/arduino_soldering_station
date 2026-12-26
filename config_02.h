/* -------------------------------------------------------------------------- */
// Copyright (c) Nikola Vukićević 2025.
/* -------------------------------------------------------------------------- */
#define SAMPLE_SMOOTHING
#define ENCODER_DEBOUNCE
#define TEMP_READ_RATE         100  // milliseconds
#define TEMP_SAMP_AVG          50   // if smoothing is active, this is the size of temp samples buffer
                                    // (note: value should be set according to TEMP_READ_RATE)
#define TEMP_THRESHOLD_BEEP    50   // degrees Celsius
#define TEMP_THRESHOLD_SPIKE   5    // degrees Celsius
#define SENSOR_TEMP_REF        330  // degrees Celsius
#define SENSOR_NO_TIP_VALUE    700  // samples (roughly equals to 3.42V)
#define TIMER_BOUNCE           3000 // Default time (microseconds) between two consecutive
                                    // encoder readouts
/* -------------------------------------------------------------------------- */
#define PIN_BUTTON_1           6
#define PIN_BUTTON_2           7
#define MASK_PIN_BTN_1         0b01000000  // set according to value of PIN_BUTTON_1
#define MASK_PIN_BTN_2         0b10000000  // set accordint to value of PIN_BUTTON_2
#define FAKE_GROUND            7
#define PIN_BUZZER             8   // Piezo buzzer
#define FAKE_VCC               9
/* -------------------------------------------------------------------------- */
/* Display */
#define LED_ON_OLED_BIG
#define COORD_X_LED            15
#define COORD_Y_LED            45
/* -------------------------------------------------------------------------- */
/* Sensors info */
#define SENSOR_COUNT           2
#define SENSOR_EXISTS_01
#define SENSOR_EXISTS_02
//
const char SENSOR_01_NAME[] PROGMEM = "A1321";
// #define SENSOR_01_NAME         "A1321"
#define SENSOR_01_ADC_REF      482.0
#define SENSOR_01_SLOPE_LOW    0.957
#define SENSOR_01_SLOPE_HIGH   0.986
#define SENSOR_01_CALIBRATION  0
//
const char SENSOR_02_NAME[] PROGMEM = "A1322";
// #define SENSOR_02_NAME         "A1322"
#define SENSOR_02_ADC_REF      405
#define SENSOR_02_SLOPE_LOW    0.775
#define SENSOR_02_SLOPE_HIGH   0.225
#define SENSOR_02_CALIBRATION  0
//
const char SENSOR_03_NAME[] PROGMEM = "JBC";
// #define SENSOR_03_NAME         "JBC"
#define SENSOR_03_ADC_REF      415.00
#define SENSOR_03_SLOPE_LOW    0.7932
#define SENSOR_03_SLOPE_HIGH   0.7932
#define SENSOR_03_CALIBRATION  0
/* -------------------------------------------------------------------------- */
