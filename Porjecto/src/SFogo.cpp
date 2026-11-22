#include "SFogo.h"

SFogo::SFogo()
    : SensorBinario()
{
}

SFogo::~SFogo()
{
}

Sensor *SFogo::Clone() const
{
    return new SFogo(*this);
}
