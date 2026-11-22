#include "SensorAnalogico.h"
#include "ElementoXML.h"
#include "Uteis.h"

#include <ostream>

using namespace std;

SensorAnalogico::SensorAnalogico(int _min, int _max, int _valor_aviso)
    : Sensor(_valor_aviso)
{
    MIN = _min;
    MAX = _max;
}

SensorAnalogico::~SensorAnalogico()
{
}

int SensorAnalogico::Gerar_Valor() const
{
    // Leitura aleatória pura: cada ciclo é independente do anterior.
    return Uteis::Aleatorio(MIN, MAX);
}

void SensorAnalogico::LerCamposXML(const ElementoXML &elemento)
{
    Sensor::LerCamposXML(elemento);
    int min = elemento.Inteiro("MIN", MIN);
    int max = elemento.Inteiro("MAX", MAX);
    // Uma gama invertida no XML não se aceita: ficam os limites do tipo.
    if (min <= max)
    {
        MIN = min;
        MAX = max;
    }
}

void SensorAnalogico::Descricao_Especifica(ostream &f) const
{
    Sensor::Descricao_Especifica(f);
    f << " | gama " << MIN << "-" << MAX;
}

void SensorAnalogico::EscreveCamposXML(ostream &f) const
{
    Sensor::EscreveCamposXML(f);
    f << "\t\t\t<MIN>" << MIN << "</MIN>" << endl;
    f << "\t\t\t<MAX>" << MAX << "</MAX>" << endl;
}
