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
     * @brief Cria um sensor analógico com a gama e o valor de aviso por omissão do tipo.
     * @param _min Menor leitura.
     * @param _max Maior leitura.
     * @param _valor_aviso Valor de aviso por omissão.
     */
    SensorAnalogico(int _min, int _max, int _valor_aviso);

    /** @brief Leitura aleatória entre MIN e MAX. */
    virtual int Gerar_Valor() const;

    /** @brief Lê os campos do Sensor e, se existirem, MIN e MAX (uma gama invertida é ignorada). */
    virtual void LerCamposXML(const ElementoXML &elemento);

    /** @brief Acrescenta a gama à descrição do Sensor. */
    virtual void Descricao_Especifica(ostream &f) const;

    /** @brief Acrescenta MIN e MAX, para o ficheiro poder ser carregado de novo com a mesma gama. */
    virtual void EscreveCamposXML(ostream &f) const;

public:
    /** @brief Destrutor. */
    virtual ~SensorAnalogico();
};

#endif // SENSORANALOGICO_H
