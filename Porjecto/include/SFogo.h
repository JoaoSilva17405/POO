#ifndef SFOGO_H
#define SFOGO_H

#include <string>

#include "SensorBinario.h"

using namespace std;

/**
 * @brief Sensor de fogo (tag XML `SFOGO`, do Empresa1XML.xml): binário. Usa a reação por omissão:
 * avisa o gestor.
 *
 * Como o Tubarao da Ficha 5, só escreve o que o distingue. Foi acrescentado sem mexer na
 * Fábrica: esta classe e uma linha no Catálogo.
 */
class SFogo : public SensorBinario
{
public:
    /** @brief Cria um sensor vazio (os dados vêm do XML). */
    SFogo();

    /** @brief Destrutor. */
    virtual ~SFogo();

    /** @brief Tag XML deste tipo: o nome do tipo só existe aqui. */
    virtual string QuemEs() const { return "SFOGO"; }

    /** @brief Cópia nova deste sensor (o chamador fica dono). */
    virtual Sensor *Clone() const;
};

#endif // SFOGO_H
