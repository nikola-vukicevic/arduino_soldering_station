/* -------------------------------------------------------------------------- */
// Copyright (c) Nikola Vukićević 2025.
/* -------------------------------------------------------------------------- */
#define SAMPLE_SMOOTHING
#define TEMP_READ_RATE         100  // milliseconds
#define TEMP_SAMP_AVG          10   // if smoothing is active, this is the size of temp samples buffer
                                 // (note: value should be set according to TEMP_READ_RATE)
#define SENSOR_TEMP_REF        330  // degrees Celsius
// #define ENCODER_DEBOUNCE
/* -------------------------------------------------------------------------- */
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
#define SENSOR_COUNT           3
//
#define SENSOR_EXISTS_01
#define SENSOR_EXISTS_02
#define SENSOR_EXISTS_03
//
#define SENSOR_01_NAME         "A1321"
#define SENSOR_01_ADC_REF      482.0
#define SENSOR_01_SLOPE_LOW    0.957
#define SENSOR_01_SLOPE_HIGH   0.986
#define SENSOR_01_CALIBRATION  0
//
#define SENSOR_02_NAME         "A1322"
#define SENSOR_02_ADC_REF      405
#define SENSOR_02_SLOPE_LOW    0.775
#define SENSOR_02_SLOPE_HIGH   0.225
#define SENSOR_02_CALIBRATION  0
//
#define SENSOR_03_NAME         "JBC"
#define SENSOR_03_ADC_REF      415.00
#define SENSOR_03_SLOPE_LOW    0.7932
#define SENSOR_03_SLOPE_HIGH   0.7932
#define SENSOR_03_CALIBRATION  0
/* -------------------------------------------------------------------------- */
