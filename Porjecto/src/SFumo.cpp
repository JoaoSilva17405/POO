#include "SFumo.h"

using namespace std;

SFumo::SFumo(int _id, const string &_marca, const Posicao &_posicao, double _prob_avaria)
    : SensorBinario(_id, _marca, _posicao, _prob_avaria)
{
}

SFumo::~SFumo()
{
}

Sensor *SFumo::Clone() const
{
    return new SFumo(*this);
}

int SFumo::Prioridade() const
{
    return 30;
}
