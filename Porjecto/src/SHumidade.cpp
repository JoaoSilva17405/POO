#include "SHumidade.h"

SHumidade::SHumidade()
    : SensorAnalogico(30, 55, 50)
{
}

SHumidade::~SHumidade()
{
}

Sensor *SHumidade::Clone() const
{
    return new SHumidade(*this);
}

int SHumidade::Prioridade() const
{
    return 20;
}
