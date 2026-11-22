#ifndef MCOMBUSTAO_H
#define MCOMBUSTAO_H

#include "Motor.h"

using namespace std;

/**
 * @brief Motor de combustão (tag XML `MCOMBUSTAO`).
 *
 * Como o Tubarao da Ficha 5 (que acrescenta o GRAU_PERIGO ao Peixe), só escreve o que o
 * distingue: o nome do tipo, a cópia, o ritmo de aquecimento e o combustível. O
 * combustível é lido e escrito no XML (`<COMBUSTIVEL>`) pelos ganchos do Motor, sem
 * mexer na Fábrica.
 */
class MCombustao : public Motor
{
    /** @brief Combustível do motor (por exemplo, GASOLINA ou GASOLEO). */
    string COMBUSTIVEL;

    /** @brief Combustível de um motor que não o indica (XML sem a tag ou construtor vazio). */
    static const string COMBUSTIVEL_OMISSAO;

protected:
    /** @brief Aquece 8 graus por ciclo a trabalhar. */
    virtual double Aquecimento() const;

    /**
     * @brief Lê os campos do Motor e depois o COMBUSTIVEL.
     *
     * Um combustível vazio no XML não se aceita: fica o que o motor já tinha.
     * @param elemento Elemento XML do motor.
     */
    virtual void LerCamposXML(const ElementoXML &elemento);

    /**
     * @brief Escreve as tags do Motor e acrescenta `<COMBUSTIVEL>`.
     * @param f Destino da escrita.
     */
    virtual void EscreveCamposXML(ostream &f) const;

public:
    /** @brief Cria um motor de combustão vazio, a gasolina (os dados vêm do XML). */
    MCombustao();

    /**
     * @brief Cria um motor de combustão com os seus dados (como o construtor com dados do Tubarao).
     *
     * Passa os dados comuns ao Motor na lista de inicialização e guarda o combustível.
     * Permite criar motores no código (testes ou demonstração) sem passar pelo XML.
     * @param _id Identificador único na fábrica.
     * @param _marca Marca.
     * @param _posicao Posição (X, Y) na fábrica.
     * @param _consumo_hora Consumo por hora de trabalho.
     * @param _combustivel Combustível (por omissão, GASOLINA).
     */
    MCombustao(int _id, const string &_marca, const Posicao &_posicao, double _consumo_hora,
               const string &_combustivel = COMBUSTIVEL_OMISSAO);

    /** @brief Destrutor. */
    virtual ~MCombustao();

    /**
     * @brief Escreve o Motor e acrescenta o combustível.
     *
     * Como o `Tubarao::Escreve`: chama o da classe mãe e acrescenta o seu.
     * @param f Destino da escrita.
     */
    virtual void Escreve(ostream &f) const;

    /** @brief Tag XML deste tipo: o nome do tipo só existe aqui. */
    virtual string QuemEs() const { return "MCOMBUSTAO"; }

    /** @brief Cópia nova deste motor (o chamador fica dono). */
    virtual Motor *Clone() const;
};

#endif // MCOMBUSTAO_H
