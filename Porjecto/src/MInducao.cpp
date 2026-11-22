#include "MInducao.h"

using namespace std;

MInducao::MInducao()
    : Motor()
{
}

MInducao::MInducao(int _id, const string &_marca, const Posicao &_posicao, double _consumo_hora)
    : Motor(_id, _marca, _posicao, _consumo_hora)
{
}

MInducao::~MInducao()
{
}

double MInducao::Aquecimento() const
{
    return 3;
}

Motor *MInducao::Clone() const
{
    return new MInducao(*this);
}
