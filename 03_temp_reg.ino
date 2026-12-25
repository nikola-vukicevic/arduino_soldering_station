/* -------------------------------------------------------------------------- */
// Copyright (c) Nikola Vukićević 2025.
/* -------------------------------------------------------------------------- */
void regulateTemperature(struct SolderingStation &station) {
    getTempReadout(station);
    getTempTrend(station);
    calculateIronAndLed(station);
    regulateIron(station);
}
/* -------------------------------------------------------------------------- */
void getTempReadout(struct SolderingStation &station) {
    station.timerRegulate.currentMillis = millis();

    boolean tick = station.timerRegulate.currentMillis -
		           station.timerRegulate.previousMillis >=
				   station.timerRegulate.time;

    if (tick == false) return;

    // Serial.println("Read sensor");
    // TODO: station.previousTempMeasured = station.tempMeasured;
    station.previousTempMeasured = station.tempMeasured;
    station.tempSensor           = analogRead(PIN_TEMPERATURE);
    station.tempMeasured         = mapSensToTemp(station.tempSensor, station.currentSensor);
    station.tempMeasured        += station.userCalibration; // * station.userCalibrationStep;
	// (int) mapSensToTemp() ?

    if (station.tempMeasured < 0)                  station.tempMeasured = 0;
    if (station.tempMeasured > TEMP_DISPLAY_LIMIT) station.tempMeasured = 0;

    // Serial.println(abs(station.tempMeasured - station.previousTempMeasured));
    // if (abs(station.tempMeasured - station.previousTempMeasured) >= TEMP_THRESHOLD_BEEP) {
    if (abs(station.tempMeasured - station.previousTempMeasured) >= TEMP_THRESHOLD_BEEP) {
#ifdef SERIAL_MESSAGES_BUZZER
        Serial.println("BOOM");
#endif
        beep(station, TIMER_BUZZER_SHORT);
    }

#ifdef SAMPLE_SMOOTHING
    sampleSmoothing(station);
#else
    sampleSmoothingSimple(station);
#endif
    // station.tempDisplay = station.tempMeasured;

#ifndef SAMPLE_SMOOTHING    
    station.previousTempDisplay = station.tempMeasuredFinal;
#endif

    station.timerRegulate.previousMillis = station.timerRegulate.currentMillis;
}
/* -------------------------------------------------------------------------- */
// boolean regulateTemperatureActiveModes(struct SolderingStation &station) {
    // station.tempMeasured = map(Station.tempSensor, 0, 1023, 200, 420);
    // struct SensorInfo *s = station.currentSensor;
    // station.tempMeasured = map(Station.tempSensor, s->ardVal1, s->ardVal2, s->t1, s->t2);
    // station.tempMeasured = map(Station.tempSensor, station.currentSensor->ardVal1, station.currentSensor->ardVal2, station.currentSensor->t1, station.currentSensor->t2);
// }
/* -------------------------------------------------------------------------- */
#ifdef SAMPLE_SMOOTHING
void regulateSmoothingIndex(uint8_t &index, uint8_t lastPossibleIndex) {
    if (index < lastPossibleIndex) {
        index++;
    } else {
        index = 0;
    }
}

void sampleSmoothing(struct SolderingStation &station) {
    // Spikes caused by sensor imperfections won't be considered:
    // TODO - this needs to be fixed (or dropped)
    // if (abs(station.tempMeasured - station.previousTemp) > TEMP_THRESHOLD_SPIKE) station.tempMeasured = (station.tempMeasured + station.previousTemp) / 2;

    // If there was no "spike", the new sample is added to the array and
    // the oldest recorded sample is removed from the array:

    station.smoothingBuffer.sum -= station.smoothingBuffer.samples[station.smoothingBuffer.indexFirst];
    station.smoothingBuffer.sum += station.tempMeasured;
    
    regulateSmoothingIndex(station.smoothingBuffer.indexFirst, station.smoothingBuffer.size - 1);
    regulateSmoothingIndex(station.smoothingBuffer.indexLast,  station.smoothingBuffer.size - 1);

    station.smoothingBuffer.samples[station.smoothingBuffer.indexLast] = station.tempMeasured;
    station.tempMeasuredFinal = station.smoothingBuffer.sum / station.smoothingBuffer.size;
}
#else
void sampleSmoothingSimple(struct SolderingStation &station) {
    station.tempMeasuredFinal = station.tempMeasured;
    // station.tempDisplay += station.tempMeasured;
    // station.tempDisplay /= 2;
}
#endif
/* -------------------------------------------------------------------------- */
void calculateIronAndLed(struct SolderingStation &station) {
#ifdef IRON_DEBUG
    if (station.tempMeasured <= station.tempSet) {
        station.isHeaterOn = 1;
        station.isLedOn    = 1;
    } else {
        station.isHeaterOn = 0;
        station.isLedOn    = 0;
    }
#endif

#ifdef IRON_LIVE
    if (station.tempTrend > 0) {
        if (station.tempMeasuredFinal <= station.tempSet + station.tempToleranceUp) {
            station.isHeaterOn = 1;
            station.isLedOn    = 1;
        } else {
            station.isHeaterOn = 0;
            station.isLedOn    = 0;
        }
    } else {
        if (station.tempMeasuredFinal <= station.tempSet - station.tempToleranceDown) {
            station.isHeaterOn = 1;
            station.isLedOn    = 1;
            return;
        } else {
            station.isHeaterOn = 0;
            station.isLedOn    = 0;
            return;
        }
    }
#endif
}
/* -------------------------------------------------------------------------- */
void regulateIron(struct SolderingStation &station) {
    if (station.isHeaterOn) {
        // digitalWrite(PIN_HEATER, HIGH);
        PORTB = PORTB | MASK_PIN_HEATER;
    }
    else {
        // digitalWrite(PIN_HEATER, LOW);
        PORTB = PORTB & ~MASK_PIN_HEATER;
    }
}
/* -------------------------------------------------------------------------- */
int limitTempSet(int position, int limit_1, int limit_2) {
    if (position < limit_1) {
        return limit_1;
    }

    if (position > limit_2) {
        return limit_2;
    }

    return position;
}
/* -------------------------------------------------------------------------- */
int mapSensToTemp(float sensVal, struct SensorInfo *sensor) {
    if (sensVal <= sensor->adcRef) {
        return (int) (sensor->tempRef + (sensVal - sensor->adcRef) * sensor->slopeLow  + sensor->calibration);
    } else {
        return (int) (sensor->tempRef + (sensVal - sensor->adcRef) * sensor->slopeHigh + sensor->calibration);
    }
}
/* -------------------------------------------------------------------------- */
void getTempTrend(struct SolderingStation &station) {
    if (station.tempMeasured > station.previousTempMeasured) {
        station.tempTrend = 1;
        return;
    }

    if (station.tempMeasured < station.previousTempMeasured) {
        station.tempTrend = -1;
        return;
    }

    station.tempTrend = 0;
}
/* -------------------------------------------------------------------------- */
