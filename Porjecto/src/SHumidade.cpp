#include "SHumidade.h"

using namespace std;

SHumidade::SHumidade(int _id, const string &_marca, const Posicao &_posicao, double _prob_avaria)
    : SensorAnalogico(_id, _marca, _posicao, _prob_avaria, 30, 55, 50)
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
