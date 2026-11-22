#ifndef SHUMIDADE_H
#define SHUMIDADE_H

#include <string>

#include "SensorAnalogico.h"

using namespace std;

/**
 * @brief Sensor de humidade (tag XML `SHUMIDADE`): analógico, gama por omissão 30-55, aviso 50. Prioridade 20.
 *
 * Como o Tubarao da Ficha 5, só escreve o que o distingue. Foi acrescentado sem mexer na
 * Fábrica: esta classe e uma linha no Catálogo.
 */
class SHumidade : public SensorAnalogico
{
public:
    /** @brief Cria um sensor vazio (os dados vêm do XML). */
    SHumidade();

    /** @brief Destrutor. */
    virtual ~SHumidade();

    /** @brief Tag XML deste tipo: o nome do tipo só existe aqui. */
    virtual string QuemEs() const { return "SHUMIDADE"; }

    /** @brief Cópia nova deste sensor (o chamador fica dono). */
    virtual Sensor *Clone() const;

    /** @brief Prioridade do alarme: 20. */
    virtual int Prioridade() const;
};

#endif // SHUMIDADE_H
