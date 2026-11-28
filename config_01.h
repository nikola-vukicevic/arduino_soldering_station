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
#define A1321_1_ADC_REF      465.0
#define A1321_1_SLOPE_LOW    0.915
#define A1321_1_SLOPE_HIGH   0.520
#define A1321_1_CALIBRATION  0.000
//
#define A1321_2_ADC_REF      488.5
#define A1321_2_SLOPE_LOW    0.857
#define A1321_2_SLOPE_HIGH   0.650
#define A1321_2_CALIBRATION  0.000
/* -------------------------------------------------------------------------- */
