#include "SMissil.h"

using namespace std;

SMissil::SMissil(int _id, const string &_marca, const Posicao &_posicao, double _prob_avaria)
    : SensorBinario(_id, _marca, _posicao, _prob_avaria)
{
}

SMissil::~SMissil()
{
}

Sensor *SMissil::Clone() const
{
    return new SMissil(*this);
}

int SMissil::Prioridade() const
{
    return 40;
}
