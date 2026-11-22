#ifndef SFUMO_H
#define SFUMO_H

#include <string>

#include "SensorBinario.h"

using namespace std;

/**
 * @brief Sensor de fumo (tag XML `SFUMO`): binário. Prioridade 30.
 *
 * Como o Tubarao da Ficha 5, só escreve o que o distingue. Foi acrescentado sem mexer na
 * Fábrica: esta classe e uma linha no Catálogo.
 */
class SFumo : public SensorBinario
{
public:
    /**
     * @brief Cria o sensor com os seus dados, como o construtor do Peixe da Ficha 5.
     *
     * Sem argumentos cria um sensor vazio, cujos dados vêm depois do XML (é o que o
     * Catálogo usa no protótipo). Os dados sobem para a família na lista de inicialização,
     * que lhes junta o valor de aviso 1.
     * @param _id Identificador único na fábrica.
     * @param _marca Marca.
     * @param _posicao Posição (X, Y) na fábrica.
     * @param _prob_avaria Probabilidade de avaria por ciclo, em %.
     */
    SFumo(int _id = 0, const string &_marca = "", const Posicao &_posicao = Posicao(), double _prob_avaria = 0);

    /** @brief Destrutor. */
    virtual ~SFumo();

    /** @brief Tag XML deste tipo: o nome do tipo só existe aqui. */
    virtual string QuemEs() const { return "SFUMO"; }

    /** @brief Cópia nova deste sensor (o chamador fica dono). */
    virtual Sensor *Clone() const;

    /** @brief Prioridade do alarme: 30. */
    virtual int Prioridade() const;
};

#endif // SFUMO_H
