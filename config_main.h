/* -------------------------------------------------------------------------- */
// Copyright (c) Nikola Vukićević 2025.
/* -------------------------------------------------------------------------- */
#include <Adafruit_SH1106.h>
#include <avr/wdt.h>
/* -------------------------------------------------------------------------- */
#define OLED_DRAW
// #define IRON_DEBUG
#define IRON_LIVE
// #define DRAW_COUNTER
#define DRAW_CLOCK
// #define SERIAL_MESSAGES_BUZZER
// #define SERIAL_MESSAGES_FPS
// #define SERIAL_MESSAGES_DEBUG
// #define SERIAL_MESSAGES_INFO
/* -------------------------------------------------------------------------- */
#define i2C_ADDRESS         0x3C
#define OLED_RESET          -1   // QT-PY / XIAO
#define SCREEN_WIDTH        128
#define SCREEN_HEIGHT       64
#define SERIAL_RATE         115200
#define PWUP_DELAY          10
#define PIN_ENCODER_A       2   // Encoder A
#define PIN_ENCODER_B       3   // Encoder B
#define PIN_ENCODER_SW      4   // Encoder button
#define PIN_HEATER          10  // Heater (default 10)
#define PIN_TEMPERATURE     A0  // Temperature sensor
#define MASK_PINS_ENC_AB    0b00001100  // set according to values of PIN_A and PIN_B
#define MASK_PIN_ENC_SW     0b00010000  // set according to value of PIN_K
#define MASK_PIN_HEATER     0b00000100  // set according to value of PIN_IRON
// #define PIN_BUTTON_1        5
// #define PIN_BUTTON_2        6
// #define MASK_PIN_BTN_1      0b00100000  // set according to value of PIN_BUTTON_1
// #define MASK_PIN_BTN_2      0b01000000  // set accordint to value of PIN_BUTTON_2
// #define BUZZER_LEVEL        340
/* Modes */
#define MODE_DEFAULT        1
#define MODE_SET_TEMP       2
#define MODE_BTN_HOLD       3
#define MODE_SET_CAL        4
#define MODE_SEL_SENS       5
#define MODE_INACTIVE       6
/* Temperatures */
#define TEMP_SET_MIN        200  // degrees Celsius
#define TEMP_SET_MAX        420  // degrees Celsius
#define TEMP_DEFAULT        250  // degrees Celsius
#define TEMP_INACTIVE       200  // degrees Celsius
#define TEMP_DISPLAY_LIMIT  999  // degrees Celsius
#define TEMP_TOLERANCE_UP   3    // degrees Celsius
#define TEMP_TOLERANCE_DOWN 3    // degrees Celsius
#define TEMP_PRESET_1       360  // degrees Celsius
#define TEMP_PRESET_2       280  // degrees Celsius
// #define TEMP_DIFF_BEEP      25   // degrees Celsius
// #define TEMP_SENSOR_NO_TIP  1000 // degrees Celsius
// Moved to config_0x.h files:
// #define TEMP_READ_RATE      100  // milliseconds
// #define TEMP_SAMP_AVG       10   // if smoothing is active, this is the size of temp samples buffer
//                                  // (note: value should be set according to TEMP_READ_RATE)
// #define SENSOR_TEMP_REF     330  // degrees Celsius
#define CALIBRATION_LIMIT   50   // degrees Celsius
#define TURN_ACCELERATION   5    // steps (one "detent" on the encoder eqauls this many degrees)
/* Timers */
#define TIMER_SET_T_DEF     400    // Default time (ms) for exiting set temp mode
#define TIMER_SET_C_DEF     1600   // Default time (ms) for exiting calibration mode
#define TIMER_SEL_S_DEF     1600   // Default time (ms) for exiting select sensor mode
#define TIMER_SENS_DEF      800    // Default time (ms) for entering select sensor mode
#define TIMER_INACTIVE_DEF  900000 // Default time (ms) for entering inactive mode (15 min)
#define TIMER_BUZZER_LONG   10     // Default time (loop counts) for buzzer duration
#define TIMER_BUZZER_SHORT  1      // Default time (loop counts) for short buzzer beep
// #define TIMER_BOUNCE        40     // Default time (microseconds) between two consecutive
//                                    // encoder readouts
/* Display */
#define COORD_X_TEMP        48
#define COORD_Y_TEMP        31
/* -------------------------------------------------------------------------- */
struct Timer {
    uint32_t time;
    uint32_t currentMillis, previousMillis;
    bool     running;
};
/* -------------------------------------------------------------------------- */
#ifdef ENCODER_DEBOUNCE
// Encoder bounces require a more precise timer.
// (but, there's no point in using 64 bit integers
// instead of 32 bit ones, since the micros() function
// uses 32 bit integers).
struct TimerBounce {
    uint16_t time;
    uint32_t currentMicros, previousMicros;
    bool     encoderRead;
};
#endif
/* -------------------------------------------------------------------------- */
struct SensorInfo {
    float   tempRef;
    float   slopeLow;
    float   slopeHigh;
    int16_t adcRef;
    int8_t  calibration;
    char    name[6];
};
/* -------------------------------------------------------------------------- */
struct StationClock {
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
};
/* -------------------------------------------------------------------------- */
#ifdef SAMPLE_SMOOTHING
struct SmoothingBuffer {
    int16_t samples[TEMP_SAMP_AVG];
    uint8_t indexFirst;
    uint8_t indexLast;
    int16_t sum;
    uint8_t size;
};
#endif
/* -------------------------------------------------------------------------- */
struct SolderingStation {
    uint8_t  turnReadout;
    uint8_t  turnAcceleration;
    int8_t   turnDirection;
    uint8_t  button1;
    uint8_t  button2;
    uint16_t tempSet;
    uint16_t tempSetSave;
    uint16_t tempSensor;
    uint8_t  click;
    uint8_t  previousClick;
    uint8_t  isHeaterOn;
    uint8_t  isLedOn;
    int16_t  tempMeasured;
    uint16_t tempMeasuredFinal; // previously: tempDisplay
    int16_t  previousTempMeasured;
#ifndef SAMPLE_SMOOTHING
    uint16_t previousTempDisplay;
#endif
    int8_t   tempTrend;
    uint8_t  tempToleranceUp;
    uint8_t  tempToleranceDown;
    uint8_t  sensorIndex;
    uint8_t  sensorCount;
    uint16_t timerBuzzer;
    int8_t   userCalibration;
    // uint8_t  userCalibrationStep;
    uint8_t  mode; // 1 - default
                   // 2 - set temperature
                   // 3 - calibration
                   // 4 - select sensor
                   // 5 - inactive
    uint8_t previousMode;
    uint32_t initMillis;
    struct StationClock clock;
    struct SensorInfo *currentSensor;
    struct SensorInfo *sensors[SENSOR_COUNT];
    // Smoothing v2.0:
#ifdef SAMPLE_SMOOTHING
    struct SmoothingBuffer smoothingBuffer;        
#endif
    // Timers:
    struct Timer timerTemp;
    struct Timer timerCalSens;
    struct Timer timerCal;
    struct Timer timerSens;
    struct Timer timerInactive;
    struct Timer timerRegulate;
    // struct Timer timerClock;
    #ifdef ENCODER_DEBOUNCE
    struct TimerBounce timerBounce;
    #endif
};
/* -------------------------------------------------------------------------- */
