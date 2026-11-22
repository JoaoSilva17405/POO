#include "MInducao.h"
#include "ElementoXML.h"

#include <ostream>

using namespace std;

const double MInducao::RENDIMENTO_OMISSAO = 91;

MInducao::MInducao()
    : Motor()
{
    RENDIMENTO = RENDIMENTO_OMISSAO;
}

MInducao::MInducao(int _id, const string &_marca, const Posicao &_posicao, double _consumo_hora,
                   double _rendimento)
    : Motor(_id, _marca, _posicao, _consumo_hora)
{
    RENDIMENTO = _rendimento;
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

void MInducao::LerCamposXML(const ElementoXML &elemento)
{
    // Como o Tubarao chama o Peixe: primeiro o que é comum a todos os motores.
    Motor::LerCamposXML(elemento);
    double rendimento = elemento.Real("RENDIMENTO", RENDIMENTO);
    // Um rendimento é uma percentagem: fora de ]0, 100] fica o que já tinha.
    if (rendimento > 0 && rendimento <= 100)
        RENDIMENTO = rendimento;
}

void MInducao::Escreve(ostream &f) const
{
    Motor::Escreve(f);
    f << " | rendimento: " << RENDIMENTO << "%";
}

void MInducao::EscreveCamposXML(ostream &f) const
{
    Motor::EscreveCamposXML(f);
    f << "\t\t\t<RENDIMENTO>" << RENDIMENTO << "</RENDIMENTO>" << endl;
}
