#include <gui/screen1_screen/Screen1View.hpp>
#include <gui/screen1_screen/Screen1Presenter.hpp>

Screen1Presenter::Screen1Presenter(Screen1View& v)
    : view(v)
{

}

void Screen1Presenter::activate()
{

}

void Screen1Presenter::deactivate()
{

}

void Screen1Presenter::updateSteering(SteeringData_t data)
{
	view.updateSteeringStatusInfo(data);
}

void Screen1Presenter::updateHeating(HeatingData_t data)
{
	view.updateHeatingInfo(data);
}

void Screen1Presenter::updateAirComp(AirCompData_t data)
{
	view.updateAirCompInfo(data);
}

void Screen1Presenter::hysterisis(Brake_Rx_t data)
{
	view.hysterisisLoop(data);
}

void Screen1Presenter::updateDcdc(DCDC_Rx_t data)
{
	view.updateDcdcInfo(data);
}
