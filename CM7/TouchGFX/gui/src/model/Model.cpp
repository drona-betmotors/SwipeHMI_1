#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>
#include "fdcan.h"

Model::Model() : modelListener(0)
{

}

void Model::tick()
{
	SteeringData_t steering;
	HeatingData_t heating;
	AirCompData_t airComp;
	Brake_Rx_t brake;
	DCDC_Rx_t dcdc;

	if(CAN_GetSteeringData(&steering))
		modelListener->updateSteering(steering);
	if(CAN_GetHeatingData(&heating))
		modelListener->updateHeating(heating);
	if(CAN_GetAirCompData(&airComp))
		modelListener->updateAirComp(airComp);
	if(CAN_GetBrakeData(&brake))
		modelListener->hysterisis(brake);
	if(CAN_GetDCDCData(&dcdc))
		modelListener->updateDcdc(dcdc);
}

void Model::setDcdcStatus(bool status)
{
	CAN_SetDCDCStatus(status);
}

void Model::setAirCompStatus(bool status)
{
	CAN_SetAirCompStatus(status);
}

void Model::setHeaterStatus(bool status)
{
	CAN_SetHeaterStatus(status);
}

void Model::setSteeringStatus(bool status)
{
	CAN_SetSteeringStatus(status);
}

void Model::setRearBrakePressureLimits(uint16_t min, uint16_t max)
{
	CAN_SetRearBrakePressLimits(min, max);
}

void Model::updateTxData(uint8_t *buffer, uint32_t id)
{
	updateTxBuffers(buffer, id);
}
