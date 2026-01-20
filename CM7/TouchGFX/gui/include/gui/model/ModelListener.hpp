#ifndef MODELLISTENER_HPP
#define MODELLISTENER_HPP

#include <gui/model/Model.hpp>
#include "fdcan.h"

class ModelListener
{
public:
    ModelListener() : model(0) {}
    
    virtual ~ModelListener() {}

    void bind(Model* m)
    {
        model = m;
    }

    virtual void updateSteering(SteeringData_t data) {}
    virtual void updateHeating(HeatingData_t data) {}
    virtual void updateAirComp(AirCompData_t data) {}
    virtual void hysterisis(Brake_Rx_t data) {}
    virtual void updateDcdc(DCDC_Rx_t data) {}
protected:
    Model* model;
};

#endif // MODELLISTENER_HPP
