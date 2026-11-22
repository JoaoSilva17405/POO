#ifndef SENSOR_H
#define SENSOR_H

#include <iosfwd>
#include <string>

#include "Dispositivo.h"

using namespace std;

class Fabrica;

/**
 * @brief Base abstrata dos sensores (enunciado: SENSOR com ID, MARCA, VALOR, PROBABILIDADE_AVARIA).
 *
 * Como o Peixe da Ficha 5, é o próprio sensor que decide sobre si: em cada ciclo gera uma
 * leitura (gancho `Gerar_Valor`, de cada família) e decide se está em alarme (gancho
 * `EmAlarme`, por omissão "valor >= valor de aviso"). Quando entra em alarme, regista-se
 * **uma vez** na Fábrica (como o `QueroSair` que põe o peixe no `LP_Assar`); a Fábrica
 * só trata os alarmes no fim do ciclo, por ordem de `Prioridade`, chamando `Reagir`.
 *
 * As duas famílias (SensorAnalogico e SensorBinario) escrevem a geração da leitura uma
 * só vez. Um tipo concreto só escreve `QuemEs`, `Clone` e, se precisar, `Prioridade`,
 * `EmAlarme` ou `Reagir`.
 */
class Sensor : public Dispositivo
{
    /** @brief Última leitura (VALOR_ATUAL no XML). */
    int VALOR;
    /** @brief Valor a partir do qual (ou abaixo do qual, na luz) o sensor está em alarme. */
    int VALOR_AVISO;
    /**
     * @brief Já se registou na Fábrica nesta entrada em alarme (como o Ja_Avisei_Quero_Sair da Ficha 5).
     *
     * Volta a falso quando o sensor sai de alarme: a entrada seguinte volta a ser registada.
     */
    bool Ja_Avisei;

protected:
    /**
     * @brief Cria um sensor com os dados comuns (SENSOR (ID, MARCA, VALOR,
     * PROBABILIDADE_AVARIA) do enunciado, mais a posição).
     *
     * Passa-os ao Dispositivo na lista de inicialização, como o `Tubarao : Peixe(...)` da
     * Ficha 5. A leitura (VALOR) começa a 0: é o próprio sensor que a gera em cada ciclo.
     * @param _id Identificador único na fábrica.
     * @param _marca Marca.
     * @param _posicao Posição (X, Y) na fábrica.
     * @param _prob_avaria Probabilidade de avaria por ciclo, em %.
     * @param _valor_aviso Valor de aviso por omissão do tipo (o XML pode mudá-lo).
     */
    Sensor(int _id, const string &_marca, const Posicao &_posicao, double _prob_avaria, int _valor_aviso);

    /**
     * @brief Gancho do ciclo: gera uma leitura nova (cada família tem a sua regra).
     * @return A leitura.
     */
    virtual int Gerar_Valor() const = 0;

    /**
     * @brief Gancho: diz se a leitura atual é de alarme.
     *
     * Por omissão, alarme a partir do valor de aviso. A luz redefine-o (alarme abaixo).
     */
    virtual bool EmAlarme() const;

    /**
     * @brief Ciclo do sensor (gancho do Dispositivo::Ciclo, que já tratou a avaria).
     *
     * Gera a leitura. Se estiver em alarme e ainda não se registou, regista-se na Fábrica
     * (a flag fica com a resposta, como na Ficha 5). Fora de alarme, repõe a flag.
     */
    virtual void Funcionar();

    /** @brief Valor de aviso (para as subclasses que redefinem EmAlarme). */
    int Get_Valor_Aviso() const { return VALOR_AVISO; }

    /**
     * @brief Última leitura (para as subclasses que redefinem EmAlarme, como o SLuz).
     *
     * Protegida: quem está fora vê a leitura pelo Escreve (listagem) ou pelo EscreveXML.
     */
    int Get_Valor() const { return VALOR; }

    /** @brief Lê VALOR_AVISO e VALOR_ATUAL (este só existe num ficheiro gravado). */
    virtual void LerCamposXML(const ElementoXML &elemento);

    /** @brief Escreve VALOR_AVISO, PROB_AVARIA e VALOR_ATUAL (a tag que o Simulador.exe mostra). */
    virtual void EscreveCamposXML(ostream &f) const;

public:
    /** @brief Destrutor virtual: a Fábrica liberta os sensores pela classe base. */
    virtual ~Sensor();

    /**
     * @brief Escreve o sensor: a parte do Dispositivo, a leitura, o valor de aviso e se está
     * normal, em alarme ou avariado.
     *
     * Como o `Tubarao::Escreve`: chama o da classe mãe e acrescenta o seu.
     * @param f Destino da escrita.
     */
    virtual void Escreve(ostream &f) const;

    /** @brief Cópia nova deste sensor, do mesmo tipo concreto (usada pelo Catálogo; o chamador fica dono). */
    virtual Sensor *Clone() const = 0;

    /**
     * @brief Prioridade do alarme: a Fábrica trata primeiro os de prioridade maior.
     *
     * Por omissão 0 (só avisa o gestor). Míssil 40, fumo 30, humidade 20, luz 10.
     */
    virtual int Prioridade() const;

    /**
     * @brief Consequência do alarme, chamada pela Fábrica no fim do ciclo.
     *
     * Por omissão avisa o gestor com a leitura. Os tipos com uma reação própria (fumo,
     * humidade, luz, míssil) redefinem-no para chamar o `Aviso_*` do enunciado.
     * @param F A Fábrica que está a tratar os alarmes (não dono).
     */
    virtual void Reagir(Fabrica *F);


    /** @brief Diz se a última leitura é de alarme (usado pela Fábrica nas listagens e nos testes). */
    bool Em_Alarme() const { return EmAlarme(); }
};

#endif // SENSOR_H
