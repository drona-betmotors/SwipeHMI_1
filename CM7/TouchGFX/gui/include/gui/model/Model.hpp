#ifndef MODEL_HPP
#define MODEL_HPP

#include "stdint.h"

class ModelListener;

class Model
{
public:
    Model();

    void bind(ModelListener* listener)
    {
        modelListener = listener;
    }

    void tick();
    void update_value();
    void setDcdcStatus(bool status);
    void setAirCompStatus(bool status);
    void setHeaterStatus(bool status);
    void setSteeringStatus(bool status);
    void setRearBrakePressureLimits(uint16_t, uint16_t);
    void updateTxData(uint8_t *buffer, uint32_t id);
protected:
    ModelListener* modelListener;
};

#endif // MODEL_HPP
