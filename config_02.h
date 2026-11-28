/* -------------------------------------------------------------------------- */
// Copyright (c) Nikola Vukićević 2025.
/* -------------------------------------------------------------------------- */
// #define SAMPLE_SMOOTHING
/* -------------------------------------------------------------------------- */
#define FAKE_GROUND        7
#define PIN_BUZZER         8   // Piezo buzzer
#define FAKE_VCC           9
/* -------------------------------------------------------------------------- */
/* Display */
#define LED_ON_OLED_BIG
#define COORD_X_LED        15
#define COORD_Y_LED        45
/* -------------------------------------------------------------------------- */
/* Sensors info */
#ifdef SAMPLE_SMOOTHING
    #define SENSOR_COUNT   2
    #define TEMP_SAMP_AVG  6
# else
    #define SENSOR_COUNT   3
#endif
//
#define SENSOR_EXISTS_01
#define SENSOR_EXISTS_02
#define SENSOR_EXISTS_03
//
#define A1321_ADC_REF      465.0
#define A1321_SLOPE_LOW    0.957
#define A1321_SLOPE_HIGH   0.985
#define A1321_CALIBRATION  0.000
//
#define A1322_ADC_REF      405
#define A1322_SLOPE_LOW    0.775
#define A1322_SLOPE_HIGH   0.225
#define A1322_CALIBRATION  0.000
/* -------------------------------------------------------------------------- */
