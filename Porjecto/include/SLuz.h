#ifndef SLUZ_H
#define SLUZ_H

#include <string>

#include "SensorAnalogico.h"

using namespace std;

/**
 * @brief Sensor de luz (tag XML `SLUZ`): analógico, gama por omissão 45-100, aviso 50.
 *
 * É o único em alarme **abaixo** do valor de aviso (está a escurecer). Prioridade 10.
 *
 * Como o Tubarao da Ficha 5, só escreve o que o distingue. Foi acrescentado sem mexer na
 * Fábrica: esta classe e uma linha no Catálogo.
 */
class SLuz : public SensorAnalogico
{
protected:
    /** @brief A luz está em alarme **abaixo** do valor de aviso (ao contrário dos outros sensores). */
    virtual bool EmAlarme() const;

public:
    /** @brief Cria um sensor vazio (os dados vêm do XML). */
    SLuz();

    /** @brief Destrutor. */
    virtual ~SLuz();

    /** @brief Tag XML deste tipo: o nome do tipo só existe aqui. */
    virtual string QuemEs() const { return "SLUZ"; }

    /** @brief Cópia nova deste sensor (o chamador fica dono). */
    virtual Sensor *Clone() const;

    /** @brief Prioridade do alarme: 10. */
    virtual int Prioridade() const;
};

#endif // SLUZ_H
