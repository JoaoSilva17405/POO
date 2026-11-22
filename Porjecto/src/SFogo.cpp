#include "SFogo.h"

using namespace std;

SFogo::SFogo(int _id, const string &_marca, const Posicao &_posicao, double _prob_avaria)
    : SensorBinario(_id, _marca, _posicao, _prob_avaria)
{
}

SFogo::~SFogo()
{
}

Sensor *SFogo::Clone() const
{
    return new SFogo(*this);
}
