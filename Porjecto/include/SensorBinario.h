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
    /** @brief Cria um sensor binário (valor de aviso 1, PROB_1 por omissão). */
    SensorBinario();

    /** @brief 1 com a probabilidade PROB_1, senão 0. */
    virtual int Gerar_Valor() const;

    /** @brief Lê os campos do Sensor e PROB_1. */
    virtual void LerCamposXML(const ElementoXML &elemento);

    /** @brief Acrescenta PROB_1 à descrição do Sensor. */
    virtual void Descricao_Especifica(ostream &f) const;

    /** @brief Acrescenta PROB_1 (como no Empresa1XML.xml). */
    virtual void EscreveCamposXML(ostream &f) const;

public:
    /** @brief Destrutor. */
    virtual ~SensorBinario();
};

#endif // SENSORBINARIO_H
