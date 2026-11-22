#ifndef MINDUCAO_H
#define MINDUCAO_H

#include "Motor.h"

using namespace std;

/**
 * @brief Motor de indução (tag XML `MINDUCAO`).
 *
 * Como o MCombustao (e o Tubarao da Ficha 5), só escreve o que o distingue: o nome do
 * tipo, a cópia e o ritmo de aquecimento. Foi acrescentado sem mexer na Fábrica: esta
 * classe e uma linha no Catálogo.
 */
class MInducao : public Motor
{
protected:
    /** @brief Aquece 3 graus por ciclo a trabalhar. */
    virtual double Aquecimento() const;

public:
    /** @brief Cria um motor de indução vazio (os dados vêm do XML ou do menu). */
    MInducao();

    /**
     * @brief Cria um motor de indução com os seus dados (como o construtor com dados do Tubarao).
     *
     * Passa tudo ao Motor na lista de inicialização. Permite criar motores no código
     * (testes ou demonstração) sem passar pelo XML.
     * @param _id Identificador único na fábrica.
     * @param _marca Marca.
     * @param _posicao Posição (X, Y) na fábrica.
     * @param _consumo_hora Consumo por hora de trabalho.
     */
    MInducao(int _id, const string &_marca, const Posicao &_posicao, double _consumo_hora);

    /** @brief Destrutor. */
    virtual ~MInducao();

    /** @brief Tag XML deste tipo: o nome do tipo só existe aqui. */
    virtual string QuemEs() const { return "MINDUCAO"; }

    /** @brief Cópia nova deste motor (o chamador fica dono). */
    virtual Motor *Clone() const;
};

#endif // MINDUCAO_H
