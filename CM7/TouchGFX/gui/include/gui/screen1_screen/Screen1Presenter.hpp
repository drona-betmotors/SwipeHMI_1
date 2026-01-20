#ifndef SCREEN1PRESENTER_HPP
#define SCREEN1PRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>
#include "betDbc.h"

using namespace touchgfx;

class Screen1View;

class Screen1Presenter : public touchgfx::Presenter, public ModelListener
{
public:
    Screen1Presenter(Screen1View& v);

    /**
     * The activate function is called automatically when this screen is "switched in"
     * (ie. made active). Initialization logic can be placed here.
     */
    virtual void activate();

    /**
     * The deactivate function is called automatically when this screen is "switched out"
     * (ie. made inactive). Teardown functionality can be placed here.
     */
    virtual void deactivate();

    virtual ~Screen1Presenter() {}

    virtual void updateSteering(SteeringData_t data);
    virtual void updateHeating(HeatingData_t data);
    virtual void updateAirComp(AirCompData_t data);
    virtual void hysterisis(Brake_Rx_t data);
    virtual void updateDcdc(DCDC_Rx_t data);

    void dcdcStatus(uint8_t status) {
    	model->setDcdcStatus(status);
    }

    void airCompStatus(uint8_t status) {
		model->setAirCompStatus(status);
	}

    void heaterStatus(uint8_t status) {
		model->setHeaterStatus(status);
	}

    void steeringStatus(uint8_t status) {
		model->setSteeringStatus(status);
	}

    void rearBrakePressLimit(uint16_t min, uint16_t max) {
		model->setRearBrakePressureLimits(min, max);
	}

    void update(uint8_t *buffer, uint32_t id) {
		model->updateTxData(buffer, id);
	}

private:
    Screen1Presenter();

    Screen1View& view;
};

#endif // SCREEN1PRESENTER_HPP
