#ifndef MINDUCAO_H
#define MINDUCAO_H

#include "Motor.h"

using namespace std;

/**
 * @brief Motor de indução (tag XML `MINDUCAO`).
 *
 * Como o MCombustao (e o Tubarao da Ficha 5), só escreve o que o distingue: o nome do
 * tipo, a cópia, o ritmo de aquecimento e o rendimento. O rendimento é lido e escrito no
 * XML (`<RENDIMENTO>`) pelos ganchos do Motor. Foi acrescentado sem mexer na Fábrica:
 * esta classe e uma linha no Catálogo.
 */
class MInducao : public Motor
{
    /** @brief Rendimento do motor, em % (entre 0, exclusive, e 100). */
    double RENDIMENTO;

    /** @brief Rendimento de um motor que não o indica (XML sem a tag ou construtor vazio). */
    static const double RENDIMENTO_OMISSAO;

protected:
    /** @brief Aquece 3 graus por ciclo a trabalhar. */
    virtual double Aquecimento() const;

    /**
     * @brief Lê os campos do Motor e depois o RENDIMENTO.
     *
     * Um rendimento fora de ]0, 100] não se aceita: fica o que o motor já tinha.
     * @param elemento Elemento XML do motor.
     */
    virtual void LerCamposXML(const ElementoXML &elemento);

    /**
     * @brief Escreve as tags do Motor e acrescenta `<RENDIMENTO>`.
     * @param f Destino da escrita.
     */
    virtual void EscreveCamposXML(ostream &f) const;

public:
    /** @brief Cria um motor de indução vazio, com rendimento de 91% (os dados vêm do XML). */
    MInducao();

    /**
     * @brief Cria um motor de indução com os seus dados (como o construtor com dados do Tubarao).
     *
     * Passa os dados comuns ao Motor na lista de inicialização e guarda o rendimento.
     * Permite criar motores no código (testes ou demonstração) sem passar pelo XML.
     * @param _id Identificador único na fábrica.
     * @param _marca Marca.
     * @param _posicao Posição (X, Y) na fábrica.
     * @param _consumo_hora Consumo por hora de trabalho.
     * @param _rendimento Rendimento em % (por omissão, 91).
     */
    MInducao(int _id, const string &_marca, const Posicao &_posicao, double _consumo_hora,
             double _rendimento = RENDIMENTO_OMISSAO);

    /** @brief Destrutor. */
    virtual ~MInducao();

    /**
     * @brief Escreve o Motor e acrescenta o rendimento.
     *
     * Como o `Tubarao::Escreve`: chama o da classe mãe e acrescenta o seu.
     * @param f Destino da escrita.
     */
    virtual void Escreve(ostream &f) const;

    /** @brief Tag XML deste tipo: o nome do tipo só existe aqui. */
    virtual string QuemEs() const { return "MINDUCAO"; }

    /** @brief Cópia nova deste motor (o chamador fica dono). */
    virtual Motor *Clone() const;
};

#endif // MINDUCAO_H
