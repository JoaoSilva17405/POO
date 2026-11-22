#ifndef MELETRICO_H
#define MELETRICO_H

#include "Motor.h"

using namespace std;

/**
 * @brief Motor elétrico (tag XML `MELETRICO`).
 *
 * Como o MCombustao (e o Tubarao da Ficha 5), só escreve o que o distingue: o nome do
 * tipo, a cópia, o ritmo de aquecimento e a potência. A potência é lida e escrita no XML
 * (`<POTENCIA_KW>`) pelos ganchos do Motor. Foi acrescentado sem mexer na Fábrica: esta
 * classe e uma linha no Catálogo.
 */
class MEletrico : public Motor
{
    /** @brief Potência do motor, em kW. */
    double POTENCIA_KW;

    /** @brief Potência de um motor que não a indica (XML sem a tag ou construtor vazio). */
    static const double POTENCIA_OMISSAO;

protected:
    /** @brief Aquece 5 graus por ciclo a trabalhar. */
    virtual double Aquecimento() const;

    /**
     * @brief Lê os campos do Motor e depois a POTENCIA_KW.
     *
     * Uma potência que não seja positiva não se aceita: fica a que o motor já tinha.
     * @param elemento Elemento XML do motor.
     */
    virtual void LerCamposXML(const ElementoXML &elemento);

    /**
     * @brief Escreve as tags do Motor e acrescenta `<POTENCIA_KW>`.
     * @param f Destino da escrita.
     */
    virtual void EscreveCamposXML(ostream &f) const;

public:
    /** @brief Cria um motor elétrico vazio, de 150 kW (os dados vêm do XML). */
    MEletrico();

    /**
     * @brief Cria um motor elétrico com os seus dados (como o construtor com dados do Tubarao).
     *
     * Passa os dados comuns ao Motor na lista de inicialização e guarda a potência.
     * Permite criar motores no código (testes ou demonstração) sem passar pelo XML.
     * @param _id Identificador único na fábrica.
     * @param _marca Marca.
     * @param _posicao Posição (X, Y) na fábrica.
     * @param _consumo_hora Consumo por hora de trabalho.
     * @param _potencia_kw Potência em kW (por omissão, 150).
     */
    MEletrico(int _id, const string &_marca, const Posicao &_posicao, double _consumo_hora,
              double _potencia_kw = POTENCIA_OMISSAO);

    /** @brief Destrutor. */
    virtual ~MEletrico();

    /**
     * @brief Escreve o Motor e acrescenta a potência.
     *
     * Como o `Tubarao::Escreve`: chama o da classe mãe e acrescenta o seu.
     * @param f Destino da escrita.
     */
    virtual void Escreve(ostream &f) const;

    /** @brief Tag XML deste tipo: o nome do tipo só existe aqui. */
    virtual string QuemEs() const { return "MELETRICO"; }

    /** @brief Cópia nova deste motor (o chamador fica dono). */
    virtual Motor *Clone() const;
};

#endif // MELETRICO_H
