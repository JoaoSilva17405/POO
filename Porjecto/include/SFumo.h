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
    /** @brief Cria um sensor vazio (os dados vêm do XML). */
    SFumo();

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
