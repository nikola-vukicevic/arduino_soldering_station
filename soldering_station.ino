/* -------------------------------------------------------------------------- */
// Copyright (c) Nikola Vukićević 2025.
/* -------------------------------------------------------------------------- */
#define CONFIG_01
#define STATION_WITH_BUTTONS
// #include "config_01.h"
#include "config_02.h"
#include "config_main.h"
/* -------------------------------------------------------------------------- */
// Adafruit_SH1106G Display = Adafruit_SH1106G(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Adafruit_SH1106 Display(OLED_RESET);
struct SolderingStation Station;
#ifdef SENSOR_EXISTS_01
struct SensorInfo SENSOR_01;
#endif
#ifdef SENSOR_EXISTS_02
struct SensorInfo SENSOR_02;
#endif
#ifdef SENSOR_EXISTS_03
struct SensorInfo SENSOR_03;
#endif
#ifdef SENSOR_EXISTS_04
struct SensorInfo SENSOR_04;
#endif
#ifdef SENSOR_EXISTS_05
struct SensorInfo SENSOR_05;
#endif
// struct StationClock Clock;
uint32_t Counter, CounterFps, PreviousMilliseconds;
/* -------------------------------------------------------------------------- */
void setup() {
    #ifndef IRON_LIVE
    Serial.begin(SERIAL_RATE);
    Serial.println("INIT");
    #endif

    pinMode(PIN_ENCODER_A,   INPUT);
    pinMode(PIN_ENCODER_B,   INPUT);
    pinMode(PIN_ENCODER_SW,  INPUT);
    pinMode(PIN_HEATER,      OUTPUT);
    pinMode(PIN_BUZZER,      OUTPUT);
    pinMode(PIN_TEMPERATURE, INPUT);
    #ifdef STATION_WITH_BUTTONS
    pinMode(PIN_BUTTON_1,    INPUT_PULLUP);
    pinMode(PIN_BUTTON_2,    INPUT_PULLUP);
    #endif

    // Fake VCC for v2:
    #ifdef FAKE_GROUND
    pinMode(FAKE_GROUND,     OUTPUT);
    digitalWrite(FAKE_GROUND, LOW);
    #endif
    #ifdef FAKE_VCC
    pinMode(FAKE_VCC,        OUTPUT);
    digitalWrite(FAKE_VCC,    HIGH);
    #endif

    // killBeep();
    // digitalWrite(PIN_BUZZER, LOW);

    attachInterrupt(digitalPinToInterrupt(PIN_ENCODER_A), readEncoderPin_A, CHANGE);
    attachInterrupt(digitalPinToInterrupt(PIN_ENCODER_B), readEncoderPin_B, CHANGE);

    initTimersInfo(Station);
    initSensorsInfo(Station);
    
    // initSensorsInfoDodatni(Station);

    #ifdef SAMPLE_SMOOTHING
    initSmoothingBuffer(Station);
    #endif

    Counter    = 0;
    CounterFps = 0;

    Station.mode                 = MODE_DEFAULT;
    Station.turnReadout          = 0b11; // 11 bin
    Station.previousClick        = 0;
    Station.turnAcceleration     = TURN_ACCELERATION;
    Station.tempSet              = TEMP_DEFAULT;
    Station.tempSetSave          = TEMP_DEFAULT;
    Station.userCalibration      = 0;
    // Station.userCalibrationStep  = 10;
    Station.sensorCount          = SENSOR_COUNT;
    Station.sensorIndex          = 1; // 1 - A1321, 2 - A1322, 3 - T245
    Station.currentSensor        = Station.sensors[0];
    Station.tempTrend            = 0;
    Station.tempToleranceUp      = TEMP_TOLERANCE_UP;
    Station.tempToleranceDown    = TEMP_TOLERANCE_DOWN;
    Station.initMillis           = millis();

    Wire.setWireTimeout(1000, true);
    wdt_enable(WDTO_2S);

    // delay(PWUP_DELAY);
    // delay(2000);
    Display.begin();
    // Display.begin(0x3C, true);
    // Display.setContrast(0);
}
/* -------------------------------------------------------------------------- */
void loop() {
#ifdef SERIAL_MESSAGES_FPS
    getFps(CounterFps, PreviousMilliseconds, 1000);  
#endif

    Station.click = !(PIND & MASK_PIN_ENC_SW); // !digitalRead(PIN_K);
    
    if (Station.click == 1 || Station.previousClick == 1) {
        readEncoderPins(Station); // All button events handled here
    }

#ifdef STATION_WITH_BUTTONS
    readButtons(Station);
#endif

    updateStation(Station);

    regulateTemperature(Station); // iron ON/OFF regulated here, as well as sample smoothing
    regulateClock(Station);
    correctTimerInactive(Station);
    checkBuzzer(Station);

    switch (Station.mode) {
        case MODE_DEFAULT:  regulateLoop_Default(Station, Display);  break;
        case MODE_SET_TEMP: regulateLoop_SetTemp(Station, Display);  break;
        case MODE_BTN_HOLD: regulateLoop_BtnHold(Station, Display);  break;
        case MODE_SET_CAL:  regulateLoop_SetCal(Station, Display);   break;
        case MODE_SEL_SENS: regulateLoop_SelSens(Station, Display);  break;
        case MODE_INACTIVE: regulateLoop_Inactive(Station, Display); break;
        default: regulateLoop_Default(Station, Display); break;
    }

    Counter++;
    
    wdt_reset();
}
/* -------------------------------------------------------------------------- */
