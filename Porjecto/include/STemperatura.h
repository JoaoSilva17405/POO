#ifndef STEMPERATURA_H
#define STEMPERATURA_H

#include <string>

#include "SensorAnalogico.h"

using namespace std;

/**
 * @brief Sensor de temperatura (tag XML `STEMPERATURA`, do Empresa1XML.xml): analógico, gama por
 * omissão 15-55, aviso 50. Usa a reação por omissão: avisa o gestor.
 *
 * Como o Tubarao da Ficha 5, só escreve o que o distingue. Foi acrescentado sem mexer na
 * Fábrica: esta classe e uma linha no Catálogo.
 */
class STemperatura : public SensorAnalogico
{
public:
    /**
     * @brief Cria o sensor com os seus dados, como o construtor do Peixe da Ficha 5.
     *
     * Sem argumentos cria um sensor vazio, cujos dados vêm depois do XML (é o que o
     * Catálogo usa no protótipo). Os dados sobem para a família na lista de inicialização,
     * com a gama e o valor de aviso deste tipo.
     * @param _id Identificador único na fábrica.
     * @param _marca Marca.
     * @param _posicao Posição (X, Y) na fábrica.
     * @param _prob_avaria Probabilidade de avaria por ciclo, em %.
     */
    STemperatura(int _id = 0, const string &_marca = "", const Posicao &_posicao = Posicao(), double _prob_avaria = 0);

    /** @brief Destrutor. */
    virtual ~STemperatura();

    /** @brief Tag XML deste tipo: o nome do tipo só existe aqui. */
    virtual string QuemEs() const { return "STEMPERATURA"; }

    /** @brief Cópia nova deste sensor (o chamador fica dono). */
    virtual Sensor *Clone() const;
};

#endif // STEMPERATURA_H
