#ifndef SMISSIL_H
#define SMISSIL_H

#include <string>

#include "SensorBinario.h"

using namespace std;

/**
 * @brief Sensor de mísseis (tag XML `SMISSIL`, a que o Simulador.exe reconhece): binário. É o alarme mais grave: prioridade 40.
 *
 * Como o Tubarao da Ficha 5, só escreve o que o distingue. Foi acrescentado sem mexer na
 * Fábrica: esta classe e uma linha no Catálogo.
 */
class SMissil : public SensorBinario
{
public:
    /** @brief Cria um sensor vazio (os dados vêm do XML). */
    SMissil();

    /** @brief Destrutor. */
    virtual ~SMissil();

    /** @brief Tag XML deste tipo: o nome do tipo só existe aqui. */
    virtual string QuemEs() const { return "SMISSIL"; }

    /** @brief Cópia nova deste sensor (o chamador fica dono). */
    virtual Sensor *Clone() const;

    /** @brief Prioridade do alarme: 40. */
    virtual int Prioridade() const;
};

#endif // SMISSIL_H
