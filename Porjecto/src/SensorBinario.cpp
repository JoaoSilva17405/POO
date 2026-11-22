#include "SensorBinario.h"
#include "ElementoXML.h"
#include "Uteis.h"

#include <ostream>

using namespace std;

const double SensorBinario::PROB_1_OMISSAO = 1;

SensorBinario::SensorBinario(int _id, const string &_marca, const Posicao &_posicao, double _prob_avaria)
    : Sensor(_id, _marca, _posicao, _prob_avaria, 1)
{
    PROB_1 = PROB_1_OMISSAO;
}

SensorBinario::~SensorBinario()
{
}

int SensorBinario::Gerar_Valor() const
{
    return Uteis::Acontece(PROB_1) ? 1 : 0;
}

void SensorBinario::LerCamposXML(const ElementoXML &elemento)
{
    Sensor::LerCamposXML(elemento);
    PROB_1 = elemento.Real("PROB_1", PROB_1);
}

void SensorBinario::Escreve(ostream &f) const
{
    Sensor::Escreve(f);
    f << " | prob. de 1: " << PROB_1 << "%";
}

void SensorBinario::EscreveCamposXML(ostream &f) const
{
    Sensor::EscreveCamposXML(f);
    f << "\t\t\t<PROB_1>" << PROB_1 << "</PROB_1>" << endl;
}
