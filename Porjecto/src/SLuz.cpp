#include "SLuz.h"

using namespace std;

SLuz::SLuz(int _id, const string &_marca, const Posicao &_posicao, double _prob_avaria)
    : SensorAnalogico(_id, _marca, _posicao, _prob_avaria, 45, 100, 50)
{
}

SLuz::~SLuz()
{
}

Sensor *SLuz::Clone() const
{
    return new SLuz(*this);
}

int SLuz::Prioridade() const
{
    return 10;
}

bool SLuz::EmAlarme() const
{
    // Pouca luz é que é o alarme: está a escurecer.
    return Get_Valor() < Get_Valor_Aviso();
}
