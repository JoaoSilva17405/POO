#include "SLuz.h"

SLuz::SLuz()
    : SensorAnalogico(45, 100, 50)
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
