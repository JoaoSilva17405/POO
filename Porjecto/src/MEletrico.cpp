#include "MEletrico.h"

using namespace std;

MEletrico::MEletrico()
    : Motor()
{
}

MEletrico::MEletrico(int _id, const string &_marca, const Posicao &_posicao, double _consumo_hora)
    : Motor(_id, _marca, _posicao, _consumo_hora)
{
}

MEletrico::~MEletrico()
{
}

double MEletrico::Aquecimento() const
{
    return 5;
}

Motor *MEletrico::Clone() const
{
    return new MEletrico(*this);
}
