/* -------------------------------------------------------------------------- */
// Copyright (c) Nikola Vukićević 2025.
/* -------------------------------------------------------------------------- */
void initSensorsInfo(struct SolderingStation &station) {

	/* ----- SENSOR #1 (A1321) ----- */
#ifdef SENSOR_EXISTS_01
    station.sensors[0] = &SENSOR_01;

    // sprintf(SENSOR_01.name, SENSOR_01_NAME);
    snprintf_P(SENSOR_01.name, PSTR("%S"), SENSOR_01_NAME);
	SENSOR_01.tempRef     = SENSOR_TEMP_REF;
    SENSOR_01.adcRef      = SENSOR_01_ADC_REF;
    SENSOR_01.slopeLow    = SENSOR_01_SLOPE_LOW; // 1.027; 1.0575;
    SENSOR_01.slopeHigh   = SENSOR_01_SLOPE_HIGH;
    SENSOR_01.calibration = SENSOR_01_CALIBRATION;
#endif

	/* ----- SENSOR #2 (A1322) ----- */	
#ifdef SENSOR_EXISTS_02
    station.sensors[1] = &SENSOR_02;

    // sprintf(SENSOR_02.name, SENSOR_02_NAME);
    snprintf_P(SENSOR_02.name, PSTR("%S"), SENSOR_02_NAME);
    SENSOR_02.tempRef     = SENSOR_TEMP_REF;
	SENSOR_02.adcRef      = SENSOR_02_ADC_REF;
    SENSOR_02.slopeLow    = SENSOR_02_SLOPE_LOW;
    SENSOR_02.slopeHigh   = SENSOR_02_SLOPE_HIGH;
    SENSOR_02.calibration = SENSOR_02_CALIBRATION;
#endif

    /* ----- SENSOR #3 (TK-12) ----- */
#ifdef SENSOR_EXISTS_03
    station.sensors[2] = &SENSOR_03;

    // sprintf(SENSOR_03.name, SENSOR_03_NAME);
    snprintf_P(SENSOR_03.name, PSTR("%S"), SENSOR_03_NAME);
    SENSOR_03.tempRef     = SENSOR_TEMP_REF;
    SENSOR_03.adcRef      = SENSOR_03_ADC_REF;
    SENSOR_03.slopeLow    = SENSOR_03_SLOPE_LOW;
    SENSOR_03.slopeHigh   = SENSOR_03_SLOPE_HIGH;
    SENSOR_03.calibration = SENSOR_03_CALIBRATION;
#endif

    /* ----- SENSOR #4 (TK-16) ----- */
#ifdef SENSOR_EXISTS_04
    station.sensors[3] = &SENSOR_04;
    
    // sprintf(SENSOR_04.name, SENSOR_04_NAME);
    snprintf_P(SENSOR_04.name, PSTR("%S"), SENSOR_04_NAME);
    SENSOR_04.tempRef     = SENSOR_TEMP_REF;
    SENSOR_04.adcRef      = SENSOR_04_ADC_REF;
    SENSOR_04.slopeLow    = SENSOR_04_SLOPE_LOW;
    SENSOR_04.slopeHigh   = SENSOR_04_SLOPE_HIGH;
    SENSOR_04.calibration = SENSOR_04_CALIBRATION;
#endif

    /* ----- SENSOR #5 (TK-18) ----- */
#ifdef SENSOR_EXISTS_05
    station.sensors[4] = &SENSOR_05;
    
    // sprintf(SENSOR_05.name, "TK-X5");
    snprintf_P(SENSOR_05.name, PSTR("%S"), SENSOR_05_NAME);
    SENSOR_05.tempRef     = SENSOR_TEMP_REF;
    SENSOR_05.adcRef      = 415;
    SENSOR_05.slopeLow    = 0.7932;
    SENSOR_05.slopeHigh   = 0.7932;
    SENSOR_05.calibration = 0;
#endif
}
/* -------------------------------------------------------------------------- */
void initTimersInfo(struct SolderingStation &station) {
    station.timerTemp.time           = TIMER_SET_T_DEF;
    station.timerTemp.previousMillis = 0;
    station.timerTemp.running        = false;

    station.timerCal.time            = TIMER_SET_C_DEF;
    station.timerCal.previousMillis  = 0;
    station.timerCal.running         = false;

    station.timerSens.time           = TIMER_SEL_S_DEF;
    station.timerSens.previousMillis = 0;
    station.timerSens.running        = false;

    station.timerCalSens.time        = TIMER_SENS_DEF;
    station.timerCalSens.running     = false;
    // station.timerCalSens.previousMillis = 0;

    station.timerInactive.time           = TIMER_INACTIVE_DEF; // 0
    station.timerInactive.previousMillis = station.timerInactive.currentMillis;
    station.timerInactive.running        = true;
    // station.timerInactive.currentMillis  = millis();

#ifdef ENCODER_DEBOUNCE
    station.timerBounce.time           = TIMER_BOUNCE;
    station.timerBounce.previousMicros = micros();
    station.timerBounce.encoderRead    = true;
#endif

    station.timerRegulate.time = TEMP_READ_RATE;

    // station.timerClock.time           = TEMP_READ_RATE;
    // station.timerClock.previousMillis = millis();
}
/* -------------------------------------------------------------------------- */
#ifdef SAMPLE_SMOOTHING
void initSmoothingBuffer(struct SolderingStation &station) {
    station.smoothingBuffer.size       = TEMP_SAMP_AVG;
    station.smoothingBuffer.indexFirst = 0;
    station.smoothingBuffer.indexLast  = station.smoothingBuffer.size - 1;
    station.smoothingBuffer.sum        = 0;
    // TODO - init array if there are problems with 'strange initial values'
}
#endif
/* -------------------------------------------------------------------------- */
void readEncoderPin_A() {
    readEncoderPins(Station);
    wdt_reset();
}
/* -------------------------------------------------------------------------- */
void readEncoderPin_B() {
    readEncoderPins(Station);
    wdt_reset();
}
/* -------------------------------------------------------------------------- */
void regulateTimer(struct Timer &timer, struct SolderingStation &station) {
    // TODO !!!
    // if (timer.trigger == false && station.timerCalSens.trigger == true) return;
    if (timer.running == false) return;

    timer.currentMillis = millis();
    boolean tick = timer.currentMillis - timer.previousMillis >= timer.time;

    if (tick == false) return;

    timer.previousMillis = timer.currentMillis;
    initModeDefault(station);
    // Serial.println("regulate timer");
}
/* -------------------------------------------------------------------------- */
#ifdef ENCODER_DEBOUNCE
void regulateEncoderBounceTimer(struct TimerBounce &timer) {
    timer.currentMicros = micros();

    if (timer.currentMicros - timer.previousMicros >= timer.time) {
        timer.encoderRead = true;
        return;
    }

    if (timer.currentMicros < timer.previousMicros) {
        timer.encoderRead = true;
        return;
    }
}
#endif
/* -------------------------------------------------------------------------- */
void regulateTimerCalSens(struct Timer &timer) {
    timer.currentMillis = millis();
    bool tick           = timer.currentMillis - timer.previousMillis >= timer.time; // 1ms

    if (tick == false) return;

    timer.running = true;
}
/* -------------------------------------------------------------------------- */
// void regulateTimerAux(struct Timer &timer) {
//     timer.currentMillis = millis();
//     bool tick           = timer.currentMillis - timer.previousMillis >= timer.time; // 1ms

//     if (tick == false) return;

//     timer.running = true;
// }
/* -------------------------------------------------------------------------- */
void correctTimerInactive(struct SolderingStation &station) {
    if (station.timerInactive.running == false) return;

    station.timerInactive.currentMillis = millis();
    boolean tick = station.timerInactive.currentMillis -
		           station.timerInactive.previousMillis >=
				   station.timerInactive.time; // 1ms

    if (tick == false) return;

    station.timerInactive.running = false;
    station.mode                  = MODE_INACTIVE;
    station.tempSet               = TEMP_INACTIVE;
    beep(station, TIMER_BUZZER_LONG);
    // Serial.println(station.tempSetSave);
}
/* -------------------------------------------------------------------------- */
void resetTimerInactive(struct SolderingStation &station) {
    // Serial.println("Wakeup");
    station.timerInactive.previousMillis = millis();
    station.timerInactive.running        = true;
}
/* -------------------------------------------------------------------------- */
void initModeDefault(struct SolderingStation &station) {
#ifdef SERIAL_MESSAGES_DEBUG
    if (station.mode != MODE_DEFAULT) Serial.println("INIT Default mode");
#endif

    station.timerCalSens.running = false;
    station.previousMode         = station.mode;
    station.mode                 = MODE_DEFAULT;
    station.tempSet              = station.tempSetSave;
}
/* -------------------------------------------------------------------------- */
void initModeSetTemp(struct SolderingStation &station) {
#ifdef SERIAL_MESSAGES_DEBUG
    if (station.previousMode != MODE_SET_TEMP) Serial.println("INIT Set Temp");
#endif

    station.previousMode             = station.mode;
    station.mode                     = MODE_SET_TEMP;
    station.timerTemp.running        = true;
    station.timerTemp.previousMillis = millis();
}
/* -------------------------------------------------------------------------- */
void initModeBtnHold(struct SolderingStation &station) {
#ifdef SERIAL_MESSAGES_DEBUG
//    if (station.previousMode != MODE_BTN_HOLD) Serial.println("INIT Button down");
#endif

    station.previousMode      = station.mode;
    station.mode              = MODE_BTN_HOLD;
    // station.timerCalSens.time = TIMER_SENS_DEF; // TODO - check if this line is needed
}
/* -------------------------------------------------------------------------- */
void initModeCalibration(struct SolderingStation &station) {
#ifdef SERIAL_MESSAGES_DEBUG
    if (station.previousMode != MODE_SET_CAL) Serial.println("INIT Calibration");
#endif

    // if (station.click) {
    //     station.timerCalSens.trigger = true;
    // }
    // else {
    //     station.timerCalSens.trigger = false;
    // }

    station.previousMode            = station.mode;
    station.mode                    = MODE_SET_CAL;
    // station.timerCalSens.time       = 0; // TODO - check if this line is needed
    station.timerCal.running        = true;
    station.timerCal.previousMillis = millis();
}
/* -------------------------------------------------------------------------- */
void initModeSelectSensor(struct SolderingStation &station) {
#ifdef SERIAL_MESSAGES_DEBUG
    if (station.previousMode != MODE_SEL_SENS) Serial.println("INIT Select sensor");
#endif

    station.previousMode             = station.mode;
    station.mode                     = MODE_SEL_SENS;
    station.timerSens.running        = true;
    station.timerSens.previousMillis = millis();
}
/* -------------------------------------------------------------------------- */
// void auxSerialWriteInfo(char *name, struct SolderingStation station) {
//     Serial.print("(");
//     Serial.print(station.mode);
//     Serial.print(") ");
//     Serial.print(name);
//     Serial.print(": ");

//     switch (station.mode) {
//         case MODE_SET_TEMP: Serial.println(station.tempSet);             break;
//         case MODE_SET_CAL:  Serial.println(station.userCalibration);     break;
//         case MODE_SEL_SENS: Serial.println(station.currentSensor->name); break;
//         default: break;
//     }
// }
/* -------------------------------------------------------------------------- */
// void auxSerialWriteDebug(char *name, int tick, struct SolderingStation station) {
//     Serial.print("(");
//     Serial.print(station.mode);
//     Serial.print(") ");
//     Serial.print(name);
    
//     if (tick > 0) {
//         Serial.println(" + 1");
//     }
//     else {
//         Serial.println(" - 1");
//     }
// }
/* ----------------------------------------------------------------------------------- */
// old (A = 2; B = 3): [ 0, -1,  1,  0,  1,  0,  0, -1,  -1,  0,  0,  1,  0,  1, -1,  0 ]
// new (A = 2; B = 3): [ 0,  1, -1,  0, -1,  0,  0,  1,   1,  0,  0, -1,  0, -1,  1,  0 ]
// new (A = 3; B = 2): [ 0, -1,  1,  0,  1,  0,  0, -1,  -1,  0,  0,  1,  0,  1, -1,  0 ]
/* ----------------------------------------------------------------------------------- */
int8_t readTurn(struct SolderingStation &station) {
#ifdef ENCODER_DEBOUNCE
    regulateEncoderBounceTimer(station.timerBounce);
    if (station.timerBounce.encoderRead == false) return 0;
#endif

    static const int8_t turnDirectionTable[] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, -1, 0 };
    uint8_t pinsReadout;
    
    pinsReadout = PIND & MASK_PINS_ENC_AB;

    station.turnReadout >>= 2;
    station.turnReadout  |= pinsReadout;

#ifdef ENCODER_DEBOUNCE
    station.timerBounce.previousMicros = micros();
    station.timerBounce.encoderRead    = false;
#endif

    return turnDirectionTable[station.turnReadout];
}
/* -------------------------------------------------------------------------- */
void readEncoderPins(struct SolderingStation &station) {
    station.turnDirection += readTurn(station);
    // station.acc =  correct_acc(station.tempSet, station.acc, station.accGranica, ACC_1, ACC_2);

    boolean press   = station.click == 1 && station.previousClick == 0;
    boolean hold    = station.click == 1 && station.previousClick == 1;
    boolean release = station.click == 0 && station.previousClick == 1;

    if (press == true) {
        // Serial.println("Button push");

        station.timerCalSens.running        = false;
        station.timerCalSens.previousMillis = millis();

        if (station.mode == MODE_DEFAULT) {
            initModeBtnHold(station);
        }
        else {
            initModeDefault(station);
        }
    }

    // Holding down the encoder button:

    if (station.mode == MODE_BTN_HOLD && hold == true && station.timerCalSens.running == true) {
        initModeSelectSensor(station);
    }

    // Quick release to enter calibration mode:
    
    if (station.mode == MODE_BTN_HOLD && release == true && station.timerCalSens.running == false) {
        // Serial.println("Button release");
        initModeCalibration(station);
    }

    station.previousClick = station.click;
}
/* -------------------------------------------------------------------------- */
#ifdef STATION_WITH_BUTTONS
void readButtons(struct SolderingStation &station) {
    station.button1 = (PIND & MASK_PIN_BTN_1); // no need for bit shifting since press means "LOW"
    station.button2 = (PIND & MASK_PIN_BTN_2); // no need for bit shifting since press means "LOW"
}
#endif
/* -------------------------------------------------------------------------- */
#ifdef STATION_WITH_BUTTONS
void reactToButtons(struct SolderingStation &station) {
    if (station.button1 == LOW) {
        station.tempSet     = TEMP_PRESET_1;
        station.tempSetSave = station.tempSet;
        initModeSetTemp(station);
        return;
    }

    if (station.button2 == HIGH) {
        station.tempSet     = TEMP_PRESET_2;
        station.tempSetSave = station.tempSet;
        initModeSetTemp(station);
        return;
    }
}
#endif
/* -------------------------------------------------------------------------- */
void updateStation(struct SolderingStation &station) {
#ifdef STATION_WITH_BUTTONS
    reactToButtons(station);
#endif
    if (station.turnDirection == 0) return;
    encoderTurn(station);
    station.turnDirection = 0;
}
/* -------------------------------------------------------------------------- */
void encoderTurn(struct SolderingStation &station) {
    resetTimerInactive(station);

    if (station.mode < MODE_SET_CAL) {
        initModeSetTemp(station);
        // station.previousTempSet = station.tempSet;
        station.tempSet    += station.turnDirection * station.turnAcceleration;
        station.tempSet     = limitTempSet(station.tempSet, TEMP_SET_MIN, TEMP_SET_MAX);
        station.tempSetSave = station.tempSet;
        
#ifdef SERIAL_MESSAGES_INFO
        auxSerialWriteInfo("Temperature", station);
#endif
        
        return;
    }

    if (station.mode == MODE_SET_CAL || station.mode == MODE_BTN_HOLD) { // TODO !!!!
        initModeCalibration(station);
        // station.previousCalibration = station.calibration;
        setCalibration(station);
        
#ifdef SERIAL_MESSAGES_INFO
        auxSerialWriteInfo("Calibration", station);
#endif
        
        return;
    }

    if (station.mode == MODE_SEL_SENS) {
        initModeSelectSensor(station);
        selectSensor(station);

#ifdef SERIAL_MESSAGES_INFO
        auxSerialWriteInfo("Sensor", station);
#endif

        return;
    }

    if (station.mode == MODE_INACTIVE) {
        initModeDefault(station);
        return;
    }
}
/* -------------------------------------------------------------------------- */
void setCalibration(struct SolderingStation &station) {
    station.userCalibration += station.turnDirection * station.turnAcceleration;

    if (station.userCalibration > CALIBRATION_LIMIT) {
        station.userCalibration = CALIBRATION_LIMIT;
        return;
    }

    if (station.userCalibration < -CALIBRATION_LIMIT) {
        station.userCalibration = -CALIBRATION_LIMIT;
        return;
    }        
}
/* -------------------------------------------------------------------------- */
void selectSensor(struct SolderingStation &station) {
    station.sensorIndex += station.turnDirection;

    if (station.sensorIndex < 1) {
        station.sensorIndex = 1; // station.sensorCount - 1;
    }

    if (station.sensorIndex > station.sensorCount) {
        station.sensorIndex = station.sensorCount;
    }

    station.currentSensor = station.sensors[station.sensorIndex - 1];
}
/* -------------------------------------------------------------------------- */
void beep(struct SolderingStation &station, uint8_t duration) {
    station.timerBuzzer = duration;
    #ifdef SERIAL_MESSAGES_BUZZER
    Serial.println(station.timerBuzzer);
    #endif
    digitalWrite(PIN_BUZZER, LOW);
}
/* -------------------------------------------------------------------------- */
void killBeep() {
    digitalWrite(PIN_BUZZER, HIGH);
}
/* -------------------------------------------------------------------------- */
void checkBuzzer(struct SolderingStation &station) {
    if (station.timerBuzzer > 0) {
        station.timerBuzzer--;
#ifdef SERIAL_MESSAGES_BUZZER
        Serial.println(station.timerBuzzer);
#endif
    } else {
        station.timerBuzzer = 0;
        killBeep();
        // analogWrite(PIN_BUZZER, BUZZER_LEVEL);
    }
}
/* -------------------------------------------------------------------------- */
void regulateLoop_Default(struct SolderingStation &station, Adafruit_SH1106 &display) {
#ifdef OLED_DRAW
    // Serial.println("Default draw");
    // if (station.tempMeasured < TEMP_NO_TIP) {
    if (station.tempSensor < SENSOR_NO_TIP_VALUE) {
        drawDefault(station, display);
    } else {
        drawNoTip(station, display);
    }
#endif
}
/* -------------------------------------------------------------------------- */
void regulateLoop_SetTemp(struct SolderingStation &station, Adafruit_SH1106 &display) {
    regulateTimer(station.timerTemp, station);
#ifdef OLED_DRAW
    drawSetTemp(station, display);
#endif
}
/* -------------------------------------------------------------------------- */
void regulateLoop_BtnHold(struct SolderingStation &station, Adafruit_SH1106 &display) {
    regulateTimerCalSens(station.timerCalSens);
#ifdef OLED_DRAW
    drawDefault(station, display);
#endif
}
/* -------------------------------------------------------------------------- */
void regulateLoop_SetCal(struct SolderingStation &station, Adafruit_SH1106 &display) {
    regulateTimer(station.timerCal, station);
#ifdef OLED_DRAW
    drawCalibrateSensor(station, display);
#endif
}
/* -------------------------------------------------------------------------- */
void regulateLoop_SelSens(struct SolderingStation &station, Adafruit_SH1106 &display) {
    regulateTimer(station.timerSens, station);
#ifdef OLED_DRAW
    drawSelectSensor(station, display);
#endif
}
/* -------------------------------------------------------------------------- */
void regulateLoop_Inactive(struct SolderingStation &station, Adafruit_SH1106 &display) {
#ifdef OLED_DRAW
    drawInactive(station, display);
#endif
}
/* -------------------------------------------------------------------------- */

