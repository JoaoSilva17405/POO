#include "MCombustao.h"
#include "ElementoXML.h"
#include "Uteis.h"

#include <ostream>

using namespace std;

const string MCombustao::COMBUSTIVEL_OMISSAO = "GASOLINA";

MCombustao::MCombustao()
    : Motor()
{
    COMBUSTIVEL = COMBUSTIVEL_OMISSAO;
}

MCombustao::MCombustao(int _id, const string &_marca, const Posicao &_posicao, double _consumo_hora,
                       const string &_combustivel)
    : Motor(_id, _marca, _posicao, _consumo_hora)
{
    COMBUSTIVEL = _combustivel;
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

void MCombustao::LerCamposXML(const ElementoXML &elemento)
{
    // Como o Tubarao chama o Peixe: primeiro o que é comum a todos os motores.
    Motor::LerCamposXML(elemento);
    string combustivel = Uteis::Trim(elemento.Texto("COMBUSTIVEL", COMBUSTIVEL));
    // Uma tag vazia não apaga o combustível: fica o que já tinha.
    if (!combustivel.empty())
        COMBUSTIVEL = combustivel;
}

void MCombustao::Escreve(ostream &f) const
{
    Motor::Escreve(f);
    f << " | combustivel: " << COMBUSTIVEL;
}

void MCombustao::EscreveCamposXML(ostream &f) const
{
    Motor::EscreveCamposXML(f);
    // O combustível é texto livre: tem de ser escapado, como a marca.
    f << "\t\t\t<COMBUSTIVEL>" << Uteis::Escapar_XML(COMBUSTIVEL) << "</COMBUSTIVEL>" << endl;
}
