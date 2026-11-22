#include "SensorBinario.h"
#include "ElementoXML.h"
#include "Uteis.h"

#include <ostream>

using namespace std;

const double SensorBinario::PROB_1_OMISSAO = 1;

SensorBinario::SensorBinario()
    : Sensor(1)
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

void SensorBinario::Descricao_Especifica(ostream &f) const
{
    Sensor::Descricao_Especifica(f);
    f << " | prob. de 1: " << PROB_1 << "%";
}

void SensorBinario::EscreveCamposXML(ostream &f) const
{
    Sensor::EscreveCamposXML(f);
    f << "\t\t\t<PROB_1>" << PROB_1 << "</PROB_1>" << endl;
}
