#include "SMissil.h"

SMissil::SMissil()
    : SensorBinario()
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
