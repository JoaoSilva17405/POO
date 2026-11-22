#include "STemperatura.h"

using namespace std;

STemperatura::STemperatura(int _id, const string &_marca, const Posicao &_posicao, double _prob_avaria)
    : SensorAnalogico(_id, _marca, _posicao, _prob_avaria, 15, 55, 50)
{
}

STemperatura::~STemperatura()
{
}

Sensor *STemperatura::Clone() const
{
    return new STemperatura(*this);
}
