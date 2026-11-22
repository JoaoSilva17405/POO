#include "Sensor.h"
#include "ElementoXML.h"
#include "Fabrica.h"

#include <ostream>
#include <sstream>

using namespace std;

Sensor::Sensor(int _id, const string &_marca, const Posicao &_posicao, double _prob_avaria, int _valor_aviso)
    : Dispositivo(_id, _marca, _posicao, _prob_avaria)
{
    VALOR = 0;
    VALOR_AVISO = _valor_aviso;
    Ja_Avisei = false;
}

Sensor::~Sensor()
{
}

bool Sensor::EmAlarme() const
{
    return VALOR >= VALOR_AVISO;
}

void Sensor::Funcionar()
{
    VALOR = Gerar_Valor();
    if (EmAlarme())
    {
        // Regista-se uma só vez por entrada em alarme. A flag fica com a resposta da
        // Fábrica: fora de uma fábrica ninguém recebeu o registo, por isso não fica marcado.
        if (!Ja_Avisei)
            Ja_Avisei = Avisar_Alarme(this);
    }
    else
        Ja_Avisei = false; // saiu de alarme: a próxima entrada volta a ser registada
}

int Sensor::Prioridade() const
{
    return 0;
}

void Sensor::Reagir(Fabrica *F)
{
    // A Fábrica passa-se a si própria, como pede o PRD: os tipos com reação própria
    // chamam os Aviso_* do enunciado, que são públicos. Verifica-se o nulo antes de usar.
    if (!F)
        return;
    ostringstream msg;
    msg << "ALARME: " << QuemEs() << " " << GetID() << " (" << GetMarca() << ") leu " << VALOR
        << " (aviso: " << VALOR_AVISO << ").";
    F->Notificar_Gestor(msg.str());
}

void Sensor::LerCamposXML(const ElementoXML &elemento)
{
    Dispositivo::LerCamposXML(elemento);
    VALOR_AVISO = elemento.Inteiro("VALOR_AVISO", VALOR_AVISO);
    // Só existe num ficheiro gravado; "85%" dá 85. A leitura seguinte substitui-o.
    VALOR = elemento.Inteiro("VALOR_ATUAL", VALOR);
}

void Sensor::Escreve(ostream &f) const
{
    Dispositivo::Escreve(f); // primeiro a parte comum, como o Tubarao chama o Peixe
    f << " | valor: " << VALOR << " (aviso: " << VALOR_AVISO << ")";
    if (Esta_Avariado())
        f << " | AVARIADO";
    else if (EmAlarme())
        f << " | ALARME";
    else
        f << " | normal";
}

void Sensor::EscreveCamposXML(ostream &f) const
{
    Dispositivo::EscreveCamposXML(f);
    f << "\t\t\t<VALOR_AVISO>" << VALOR_AVISO << "</VALOR_AVISO>" << endl;
    f << "\t\t\t<PROB_AVARIA>" << Probabilidade_Avaria() << "</PROB_AVARIA>" << endl;
    f << "\t\t\t<VALOR_ATUAL>" << VALOR << "</VALOR_ATUAL>" << endl;
}
