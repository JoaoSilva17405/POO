#include "SensorAnalogico.h"
#include "ElementoXML.h"
#include "Uteis.h"

#include <ostream>

using namespace std;

SensorAnalogico::SensorAnalogico(int _id, const string &_marca, const Posicao &_posicao, double _prob_avaria,
                                 int _min, int _max, int _valor_aviso)
    : Sensor(_id, _marca, _posicao, _prob_avaria, _valor_aviso)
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

void SensorAnalogico::Escreve(ostream &f) const
{
    Sensor::Escreve(f);
    f << " | gama " << MIN << "-" << MAX;
}

void SensorAnalogico::EscreveCamposXML(ostream &f) const
{
    Sensor::EscreveCamposXML(f);
    f << "\t\t\t<MIN>" << MIN << "</MIN>" << endl;
    f << "\t\t\t<MAX>" << MAX << "</MAX>" << endl;
}
