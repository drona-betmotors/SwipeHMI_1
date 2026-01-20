#include <gui/screen1_screen/Screen1View.hpp>

Screen1View::Screen1View():
	sliderValueChangedCallback(this, &Screen1View::sliderValueChangedCallbackHandler),
    sliderValueConfirmedCallback(this, &Screen1View::sliderValueConfirmedCallbackHandler),
	radioButtonSelectedCallback(this, &Screen1View::radioButtonSelectedHandler)
{
	steeringToggleVal = 0;
	airCompToggleVal = 0;
	heaterToggleVal = 0;
	dcdcToggleVal = 0;
	auxToggleVal = 0;
	selectHysterisis = 0;
	presenter->rearBrakePressLimit(airCompMinDefaultVal, airCompMaxDefaultVal);
	presenter->dcdcStatus(0);
	presenter->airCompStatus(0);
	presenter->heaterStatus(0);
	presenter->steeringStatus(0);
}

void Screen1View::setupScreen()
{
	Screen1ViewBase::setupScreen();
	steeringSetpointSlider.setStopValueCallback(sliderValueConfirmedCallback);
	targetCoolantSlider.setStopValueCallback(sliderValueConfirmedCallback);
	Unicode::snprintf(steeringSetpointBuffer, 10, "%d", 1000);
	steeringSetpoint.invalidate();
	Unicode::snprintfFloat(flowRateBuffer, FLOWRATE_SIZE, "%d", 0);
	flowRate.invalidate();
	Unicode::snprintfFloat(highSidePressureBuffer, HIGHSIDEPRESSURE_SIZE, "%d", 0);
	highSidePressure.invalidate();
	Unicode::snprintfFloat(lowSidePressureBuffer, LOWSIDEPRESSURE_SIZE, "%d", 0);
	lowSidePressure.invalidate();
	Unicode::snprintfFloat(currTempBuffer, CURRTEMP_SIZE, "%d", 50);
	currTemp.invalidate();
	Unicode::snprintf(hvhStatusBuffer, HVHSTATUS_SIZE, "%d", 0);
	hvhStatus.invalidate();
	Unicode::snprintf(hvhCoolantTempBuffer, HVHCOOLANTTEMP_SIZE, "%d", 0);
	hvhCoolantTemp.invalidate();
	Unicode::snprintf(hvhActualPowerBuffer, LOWSIDEPRESSURE_SIZE, "%d", 0);
	hvhActualPower.invalidate();
	radioButtonGroup1.setRadioButtonSelectedHandler(radioButtonSelectedCallback);
	Unicode::snprintf(airCompMinBuffer, AIRCOMPMIN_SIZE, "%d", 6);
	airCompMin.invalidate();
	airCompMinDefaultVal = 6;
	Unicode::snprintf(airCompMaxBuffer, AIRCOMPMAX_SIZE, "%d", 9);
	airCompMax.invalidate();
	airCompMaxDefaultVal = 9;
	presenter->rearBrakePressLimit(airCompMinDefaultVal, airCompMaxDefaultVal);
//	Unicode::snprintf(airCompTractVoltBuffer, HVHCOOLANTTEMP_SIZE, "%d", 0);
//	airCompTractVolt.invalidate();
//	Unicode::snprintf(airCompPowerBuffer, HVHACTUALPOWER_SIZE, "%d", 0);
//	airCompPower.invalidate();
}

void Screen1View::tearDownScreen()
{
    Screen1ViewBase::tearDownScreen();
}

void Screen1View :: handleTickEvent()
{

}

void Screen1View::updateSteeringStatusInfo(SteeringData_t data)
{
	Unicode::snprintf(flowRateBuffer, FLOWRATE_SIZE, "%d", data.flowRate);
	flowRate.invalidate();
	Unicode::snprintfFloat(highSidePressureBuffer, HIGHSIDEPRESSURE_SIZE, "%.2f", ((float)data.pressureHighSide * 0.069 ));
	highSidePressure.invalidate();
	Unicode::snprintfFloat(lowSidePressureBuffer, LOWSIDEPRESSURE_SIZE, "%.2f", ((float)data.pressureLowSide * 0.069));
	lowSidePressure.invalidate();
}

void Screen1View::updateHeatingInfo(HeatingData_t data)
{
	Unicode::snprintf(hvhStatusBuffer, HVHSTATUS_SIZE, "%d", data.status);
	hvhStatus.invalidate();
	Unicode::snprintf(hvhCoolantTempBuffer, HVHCOOLANTTEMP_SIZE, "%d", (data.coolantOutTemp - 50));
	hvhCoolantTemp.invalidate();
	Unicode::snprintfFloat(hvhActualPowerBuffer, HVHACTUALPOWER_SIZE, "%.1", ((float)data.actualCurrent * 0.25));
	hvhActualPower.invalidate();
}

void Screen1View::updateAirCompInfo(AirCompData_t data)
{
	Unicode::snprintf(airCompTractVoltBuffer, HVHCOOLANTTEMP_SIZE, "%d", (data.airCompTractVolt * 4));
	airCompTractVolt.invalidate();
	Unicode::snprintfFloat(airCompPowerBuffer, HVHACTUALPOWER_SIZE, "%.2f", ((float)data.airCompPower * 10));
	airCompPower.invalidate();
	if(airCompToggleVal == 1) {
		if(data.hysterisis == 1) {
			hysterisisToggle.forceState(true);
			hysterisisToggle.invalidate();
		} else if(data.hysterisis == 0) {
			hysterisisToggle.forceState(false);
			hysterisisToggle.invalidate();
		}
	}
}

void Screen1View::updateDcdcInfo(DCDC_Rx_t data)
{
	Unicode::snprintfFloat(dcdcCurrentBuffer, DCDCCURRENT_SIZE, "%.2f", ((float) data.lvCurrent * 0.5) - 140);
	dcdcCurrent.invalidate();
	Unicode::snprintfFloat(dcdcVoltageBuffer, DCDCVOLTAGE_SIZE, "%.2f", ((float) data.lvVoltage * 0.2));
	dcdcVoltage.invalidate();
}

void Screen1View::hysterisisLoop(Brake_Rx_t data)
{
	Unicode::snprintfFloat(rearBrakePressureBuffer, HVHSTATUS_SIZE, "%.2f", ((float)data.rearPressure * 0.001));
	rearBrakePressure.invalidate();
//	if(airCompToggleVal == 1) {
//
//		if((data.rearPressure / 1000) >= airCompMaxDefaultVal) { // turn off
//			presenter->airCompStatus(0);
//			hysterisisToggle.forceState(false);
//			hysterisisToggle.invalidate();
//			// FDCAN_TxFrame(TxMessages.airCompData.txBuffer, AIRCOMP_TX, true);
//		}
//		else if((data.rearPressure / 1000) < airCompMinDefaultVal) { // turn on
//			presenter->airCompStatus(1);
//			hysterisisToggle.forceState(true);
//			hysterisisToggle.invalidate();
//			// FDCAN_TxFrame(TxMessages.airCompData.txBuffer, AIRCOMP_TX, true);
//		}
//	}
}

void Screen1View::sliderValueChangedCallbackHandler(const touchgfx::Slider& src, int value)
{
    if (&src == &steeringSetpointSlider)
    {
    	Unicode::snprintf(steeringSetpointBuffer, STEERINGSETPOINT_SIZE, "%d", value);
    	steeringSetpoint.invalidate();
    }
    if(&src == &targetCoolantSlider)
    {
    	Unicode::snprintf(currTempBuffer, CURRTEMP_SIZE, "%d", value);
		currTemp.invalidate();
    }
}

void Screen1View::sliderValueConfirmedCallbackHandler(const touchgfx::Slider& src, int value)
{
    if (&src == &steeringSetpointSlider && steeringToggleVal == 1)
    {
    	Unicode::snprintf(steeringSetpointBuffer, STEERINGSETPOINT_SIZE, "%d", value);
    	steeringSetpoint.invalidate();
    	TxMessages.steering[0] = 3;
    	TxMessages.steering[1] = (uint8_t) value;
    	TxMessages.steering[2] = (uint8_t) (value >> 8);
    	TxMessages.steering[3] = 0;
    	TxMessages.steering[4] = 0;
    	TxMessages.steering[5] = 0;
    	TxMessages.steering[6] = 0;
    	TxMessages.steering[7] = 0;
    	presenter->update(TxMessages.steering, STEERING_SETPOINT);
    	// FDCAN_TxFrame(TxMessages.steering, STEERING_SETPOINT, true);
    }
    if(&src == &targetCoolantSlider && heaterToggleVal == 1) {
    	Unicode::snprintf(currTempBuffer, CURRTEMP_SIZE, "%d", value);
    	currTemp.invalidate();
    	TxMessages.heatingData.txBuffer[1] = (uint8_t) 1;
    	TxMessages.heatingData.txBuffer[3] = (uint8_t) value;
    	presenter->update(TxMessages.heatingData.txBuffer, HEATING_TX);
    	// FDCAN_TxFrame(TxMessages.heatingData.txBuffer, HEATING_TX, false);
    }
}

void Screen1View::radioButtonSelectedHandler(const AbstractButton& src)
{
    if (&src == &hysterisisMinValueSet)
    {
    	selectHysterisis = 0; // update the min value
    }
    else if (&src == &hysterisisMaxValueSet)
    {
    	selectHysterisis = 1; // update the max value
    }
}

void Screen1View::steeringToggleCallback()
{
	steeringToggleVal = steeringToggleVal ^ 1;
	steeringToggle.invalidate();
	if(steeringToggleVal == 0) {
		Unicode::snprintf(steeringSetpointBuffer, 10, "%d", 1000);
		steeringSetpoint.invalidate();
	}
	if(steeringToggleVal == 1) {
//		TxMessages.steering[0] = 3;
//		TxMessages.steering[1] = (uint8_t) 1000;
//		TxMessages.steering[2] = (uint8_t) (1000 >> 8);
//		TxMessages.steering[3] = 0;
//		TxMessages.steering[4] = 0;
//		TxMessages.steering[5] = 0;
//		TxMessages.steering[6] = 0;
//		TxMessages.steering[7] = 0;
//		auxToggle.forceState(true);
//		auxToggleVal = 1;
		presenter->steeringStatus(1);
	}
	else {
//		TxMessages.steering[0] = 0;
//		TxMessages.steering[1] = 0;
//		TxMessages.steering[2] = 0;
//		TxMessages.steering[3] = 0;
//		TxMessages.steering[4] = 0;
//		TxMessages.steering[5] = 0;
//		TxMessages.steering[6] = 0;
//		TxMessages.steering[7] = 0;
		presenter->steeringStatus(0);
	}
}

void Screen1View::heaterToggleCallback()
{
	heaterToggleVal = heaterToggleVal ^ 1;
	heaterToggle.invalidate();
	if(heaterToggleVal == 1) {
		presenter->heaterStatus(1);
	}
	else
		presenter->heaterStatus(0);
}

void Screen1View::airCompToggleCallback()
{
	airCompToggleVal = airCompToggleVal ^ 1;
	airCompToggle.invalidate();
	if(airCompToggleVal == 1) {
		presenter->airCompStatus(1);
	} else {
		presenter->airCompStatus(0);
	}
}

void Screen1View::auxToggleCallback()
{
//	auxToggleVal = auxToggleVal ^ 1;
//	if(auxToggleVal == 0) {
//		presenter->dcdcStatus(0);
//		presenter->airCompStatus(0);
//		presenter->heaterStatus(0);
//		presenter->steeringStatus(0);
//	} else {
//		presenter->dcdcStatus(1);
//		presenter->airCompStatus(1);
//		presenter->heaterStatus(1);
//		presenter->steeringStatus(1);
//	}
}

void Screen1View::dcdcToggleCallback()
{
	dcdcToggleVal = dcdcToggleVal ^ 1;
	if(dcdcToggleVal == 1) {
		presenter->dcdcStatus(1);
	} else {
		presenter->dcdcStatus(0);
	}
//	FDCAN_TxFrame(TxMessages.dcdcData.txBuffer, DCDC_TX, false);
}

void Screen1View::increaseHysterisisPressed()
{
	if(selectHysterisis == 0) {
		airCompMinDefaultVal++;
		Unicode::snprintf(airCompMinBuffer, AIRCOMPMIN_SIZE, "%d", airCompMinDefaultVal);
		airCompMin.invalidate();
	} else {
		airCompMaxDefaultVal++;
		Unicode::snprintf(airCompMaxBuffer, AIRCOMPMAX_SIZE, "%d", airCompMaxDefaultVal);
		airCompMax.invalidate();
	}
	presenter->rearBrakePressLimit(airCompMinDefaultVal, airCompMaxDefaultVal);
}

void Screen1View::decreaseHysterisisPressed()
{
	if(selectHysterisis == 0) {
		if(airCompMinDefaultVal > 0) {
			airCompMinDefaultVal--;
			Unicode::snprintf(airCompMinBuffer, AIRCOMPMIN_SIZE, "%d", airCompMinDefaultVal);
			airCompMin.invalidate();
		}
	} else {
		if(airCompMaxDefaultVal > 0) {
			airCompMaxDefaultVal--;
			Unicode::snprintf(airCompMaxBuffer, AIRCOMPMAX_SIZE, "%d", airCompMaxDefaultVal);
			airCompMax.invalidate();
		}
	}
	presenter->rearBrakePressLimit(airCompMinDefaultVal, airCompMaxDefaultVal);
}
