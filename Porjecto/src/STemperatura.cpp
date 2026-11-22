#include "STemperatura.h"

STemperatura::STemperatura()
    : SensorAnalogico(15, 55, 50)
{
}

STemperatura::~STemperatura()
{
}

Sensor *STemperatura::Clone() const
{
    return new STemperatura(*this);
}
