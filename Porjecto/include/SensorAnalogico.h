#ifndef SENSORANALOGICO_H
#define SENSORANALOGICO_H

#include "Sensor.h"

using namespace std;

/**
 * @brief Família dos sensores de valor contínuo (luz, humidade, temperatura).
 *
 * Cada leitura é um valor aleatório entre MIN e MAX. Os limites por omissão vêm do tipo
 * concreto (construtor) e podem ser mudados no XML com `<MIN>` e `<MAX>`. A geração fica
 * escrita uma só vez aqui, em vez de uma vez por tipo.
 */
class SensorAnalogico : public Sensor
{
    /** @brief Menor leitura possível. */
    int MIN;
    /** @brief Maior leitura possível. */
    int MAX;

protected:
    /**
     * @brief Cria um sensor analógico com os seus dados e a gama e o valor de aviso do tipo.
     *
     * Os dados comuns sobem para o Sensor na lista de inicialização.
     * @param _id Identificador único na fábrica.
     * @param _marca Marca.
     * @param _posicao Posição (X, Y) na fábrica.
     * @param _prob_avaria Probabilidade de avaria por ciclo, em %.
     * @param _min Menor leitura.
     * @param _max Maior leitura.
     * @param _valor_aviso Valor de aviso por omissão.
     */
    SensorAnalogico(int _id, const string &_marca, const Posicao &_posicao, double _prob_avaria, int _min,
                    int _max, int _valor_aviso);

    /** @brief Leitura aleatória entre MIN e MAX. */
    virtual int Gerar_Valor() const;

    /** @brief Lê os campos do Sensor e, se existirem, MIN e MAX (uma gama invertida é ignorada). */
    virtual void LerCamposXML(const ElementoXML &elemento);

    /** @brief Acrescenta MIN e MAX, para o ficheiro poder ser carregado de novo com a mesma gama. */
    virtual void EscreveCamposXML(ostream &f) const;

public:
    /** @brief Destrutor. */
    virtual ~SensorAnalogico();

    /**
     * @brief Escreve o Sensor e acrescenta a gama.
     *
     * Como o `Tubarao::Escreve`: chama o da classe mãe e acrescenta o seu.
     * @param f Destino da escrita.
     */
    virtual void Escreve(ostream &f) const;
};

#endif // SENSORANALOGICO_H
