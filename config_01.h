/* -------------------------------------------------------------------------- */
// Copyright (c) Nikola Vukićević 2025.
/* -------------------------------------------------------------------------- */
// #define SAMPLE_SMOOTHING
/* -------------------------------------------------------------------------- */
#define PIN_BUZZER         A3  // Piezo buzzer
/* -------------------------------------------------------------------------- */
/* Display */
#define LED_ON_OLED_SMALL
#define COORD_X_LED        124 // 5 je ako treba da bude "levo"
#define COORD_Y_LED        54
/* -------------------------------------------------------------------------- */
/* Sensors info */
#ifdef SAMPLE_SMOOTHING
    #define SENSOR_COUNT   2
    #define TEMP_SAMP_AVG  6
# else
    #define SENSOR_COUNT   2
#endif
#define SENSOR_EXISTS_01
#define SENSOR_EXISTS_02
//
#define SENSOR_01_NAME         "A21-1"
#define SENSOR_01_ADC_REF      465.0
#define SENSOR_01_SLOPE_LOW    0.905
#define SENSOR_01_SLOPE_HIGH   0.520
#define SENSOR_01_CALIBRATION  0.000
//
#define SENSOR_02_NAME         "A21-2"
#define SENSOR_02_ADC_REF      488.5
#define SENSOR_02_SLOPE_LOW    0.857
#define SENSOR_02_SLOPE_HIGH   0.650
#define SENSOR_02_CALIBRATION  0.000
/* -------------------------------------------------------------------------- */
