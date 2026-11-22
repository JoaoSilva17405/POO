#ifndef STEMPERATURA_H
#define STEMPERATURA_H

#include <string>

#include "SensorAnalogico.h"

using namespace std;

/**
 * @brief Sensor de temperatura (tag XML `STEMPERATURA`, do Empresa1XML.xml): analógico, gama por
 * omissão 15-55, aviso 50. Usa a reação por omissão: avisa o gestor.
 *
 * Como o Tubarao da Ficha 5, só escreve o que o distingue. Foi acrescentado sem mexer na
 * Fábrica: esta classe e uma linha no Catálogo.
 */
class STemperatura : public SensorAnalogico
{
public:
    /** @brief Cria um sensor vazio (os dados vêm do XML). */
    STemperatura();

    /** @brief Destrutor. */
    virtual ~STemperatura();

    /** @brief Tag XML deste tipo: o nome do tipo só existe aqui. */
    virtual string QuemEs() const { return "STEMPERATURA"; }

    /** @brief Cópia nova deste sensor (o chamador fica dono). */
    virtual Sensor *Clone() const;
};

#endif // STEMPERATURA_H
