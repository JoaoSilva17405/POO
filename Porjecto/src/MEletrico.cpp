#include "MEletrico.h"
#include "ElementoXML.h"

#include <ostream>

using namespace std;

const double MEletrico::POTENCIA_OMISSAO = 150;

MEletrico::MEletrico()
    : Motor()
{
    POTENCIA_KW = POTENCIA_OMISSAO;
}

MEletrico::MEletrico(int _id, const string &_marca, const Posicao &_posicao, double _consumo_hora,
                     double _potencia_kw)
    : Motor(_id, _marca, _posicao, _consumo_hora)
{
    POTENCIA_KW = _potencia_kw;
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

void MEletrico::LerCamposXML(const ElementoXML &elemento)
{
    // Como o Tubarao chama o Peixe: primeiro o que é comum a todos os motores.
    Motor::LerCamposXML(elemento);
    double potencia = elemento.Real("POTENCIA_KW", POTENCIA_KW);
    // Uma potência nula ou negativa não faz sentido: fica a que já tinha.
    if (potencia > 0)
        POTENCIA_KW = potencia;
}

void MEletrico::Escreve(ostream &f) const
{
    Motor::Escreve(f);
    f << " | potencia: " << POTENCIA_KW << " kW";
}

void MEletrico::EscreveCamposXML(ostream &f) const
{
    Motor::EscreveCamposXML(f);
    f << "\t\t\t<POTENCIA_KW>" << POTENCIA_KW << "</POTENCIA_KW>" << endl;
}
