#ifndef SCREEN1VIEW_HPP
#define SCREEN1VIEW_HPP

#include <gui_generated/screen1_screen/Screen1ViewBase.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>
#include "fdcan.h"

class Screen1View : public Screen1ViewBase
{
public:
    Screen1View();
    virtual ~Screen1View() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
    virtual void handleTickEvent();
    void updateSteeringStatusInfo(SteeringData_t);
    void updateHeatingInfo(HeatingData_t);
    void steeringToggleCallback();
    void dcdcToggleCallback();
    void heaterToggleCallback();
    void auxToggleCallback();
    void airCompToggleCallback();
    void increaseHysterisisPressed();
    void decreaseHysterisisPressed();
    void updateAirCompInfo(AirCompData_t);
    void updateDcdcInfo(DCDC_Rx_t);
    void hysterisisLoop(Brake_Rx_t);
protected:
	uint8_t steeringToggleVal;
	uint8_t airCompToggleVal;
	uint8_t heaterToggleVal;
	uint8_t dcdcToggleVal;
	uint8_t auxToggleVal;
	uint8_t selectHysterisis;
	uint16_t airCompMinDefaultVal;
	uint16_t airCompMaxDefaultVal;

	void radioButtonSelectedHandler(const AbstractButton& src);

	touchgfx::Callback<Screen1View, const touchgfx::Slider&, int> sliderValueConfirmedCallback;
	touchgfx::Callback<Screen1View, const touchgfx::Slider&, int> sliderValueChangedCallback;
	touchgfx::Callback<Screen1View, const AbstractButton&> radioButtonSelectedCallback;
	/*
	 * Callback Handler Declarations
	 */
	void sliderValueConfirmedCallbackHandler(const touchgfx::Slider& src, int value);
	void sliderValueChangedCallbackHandler(const touchgfx::Slider& src, int value);
};

#endif // SCREEN1VIEW_HPP
