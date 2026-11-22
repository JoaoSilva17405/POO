#include "SFumo.h"

SFumo::SFumo()
    : SensorBinario()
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
