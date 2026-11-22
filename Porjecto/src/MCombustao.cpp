#include "MCombustao.h"

using namespace std;

MCombustao::MCombustao()
    : Motor()
{
}

MCombustao::MCombustao(int _id, const string &_marca, const Posicao &_posicao, double _consumo_hora)
    : Motor(_id, _marca, _posicao, _consumo_hora)
{
}

MCombustao::~MCombustao()
{
}

double MCombustao::Aquecimento() const
{
    return 8;
}

Motor *MCombustao::Clone() const
{
    return new MCombustao(*this);
}
