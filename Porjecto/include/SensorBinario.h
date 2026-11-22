#ifndef SENSORBINARIO_H
#define SENSORBINARIO_H

#include "Sensor.h"

using namespace std;

/**
 * @brief Família dos sensores que só leem 0 ou 1 (fumo, míssil, fogo).
 *
 * Lê 1 com a probabilidade PROB_1 (em %, lida do XML quando existe; por omissão baixa,
 * para estes alarmes serem raros), senão 0. O valor de aviso por omissão é 1.
 */
class SensorBinario : public Sensor
{
    /** @brief Probabilidade de ler 1 em cada ciclo, em % (PROB_1 no XML). */
    double PROB_1;

    /** @brief Probabilidade de ler 1 quando o XML não indica PROB_1, em %. */
    static const double PROB_1_OMISSAO;

protected:
    /**
     * @brief Cria um sensor binário com os seus dados (valor de aviso 1, PROB_1 por omissão).
     *
     * Os dados comuns sobem para o Sensor na lista de inicialização.
     * @param _id Identificador único na fábrica.
     * @param _marca Marca.
     * @param _posicao Posição (X, Y) na fábrica.
     * @param _prob_avaria Probabilidade de avaria por ciclo, em %.
     */
    SensorBinario(int _id, const string &_marca, const Posicao &_posicao, double _prob_avaria);

    /** @brief 1 com a probabilidade PROB_1, senão 0. */
    virtual int Gerar_Valor() const;

    /** @brief Lê os campos do Sensor e PROB_1. */
    virtual void LerCamposXML(const ElementoXML &elemento);

    /** @brief Acrescenta PROB_1 (como no Empresa1XML.xml). */
    virtual void EscreveCamposXML(ostream &f) const;

public:
    /** @brief Destrutor. */
    virtual ~SensorBinario();

    /**
     * @brief Escreve o Sensor e acrescenta a probabilidade de ler 1.
     *
     * Como o `Tubarao::Escreve`: chama o da classe mãe e acrescenta o seu.
     * @param f Destino da escrita.
     */
    virtual void Escreve(ostream &f) const;
};

#endif // SENSORBINARIO_H
