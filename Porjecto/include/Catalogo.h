#ifndef CATALOGO_H
#define CATALOGO_H

#include <list>
#include <string>

using namespace std;

class Motor;
class Sensor;

/**
 * @brief Registo de protótipos: o **único sítio** que enumera os tipos concretos de dispositivo.
 *
 * O construtor regista um protótipo de cada classe concreta (uma linha por tipo). Para
 * criar um dispositivo a partir de uma tag XML, o Catálogo procura o protótipo com esse
 * `QuemEs()` e devolve um `Clone()` dele. Assim, a Fábrica e o Load nunca fazem `if`
 * sobre a tag, e um tipo novo é **uma classe nova + uma linha no construtor do Catálogo**.
 *
 * Os registos estão separados por categoria (motores e sensores), para cada criação
 * devolver logo o tipo certo, sem *double dispatch*.
 *
 * É dono dos protótipos (liberta-os no destrutor) e não é copiável. Os protótipos nunca
 * entram na simulação.
 */
class Catalogo
{
    /** @brief Protótipos de motores (dono). */
    list<Motor *> LM_Prototipos;
    /** @brief Protótipos de sensores (dono). */
    list<Sensor *> LS_Prototipos;

    /** @brief Protótipo de motor com esta tag, ou nullptr. */
    Motor *Prototipo_Motor(const string &tag) const;

    /** @brief Protótipo de sensor com esta tag, ou nullptr. */
    Sensor *Prototipo_Sensor(const string &tag) const;

    /** @brief Tag normalizada: sem espaços nas pontas e em maiúsculas. */
    static string Normalizar(const string &tag);

public:
    /** @brief Regista um protótipo de cada tipo concreto (uma linha por tipo). */
    Catalogo();

    /** @brief Liberta todos os protótipos. */
    ~Catalogo();

    /** @brief Cópia proibida: os protótipos seriam libertados duas vezes. */
    Catalogo(const Catalogo &) = delete;

    /** @brief Atribuição proibida, pela mesma razão. */
    Catalogo &operator=(const Catalogo &) = delete;

    /**
     * @brief Regista um protótipo de motor, com a chave `QuemEs()`.
     *
     * Se a tag já estiver registada, o protótipo anterior é substituído e libertado.
     * Usado pelo construtor e pelos testes (que registam tipos definidos só nos testes).
     * @param prototipo Protótipo (o Catálogo fica dono; nullptr é ignorado).
     */
    void Registar_Motor(Motor *prototipo);

    /**
     * @brief Cria um motor novo do tipo com esta tag (chamado pela Fábrica no Load e no menu).
     * @param tag Tag XML do tipo (sem distinguir maiúsculas/minúsculas).
     * @return Motor novo (o chamador fica dono) ou nullptr se o tipo não existir.
     */
    Motor *CriarMotor(const string &tag) const;

    /** @brief Tags dos tipos de motor registados, pela ordem de registo. */
    list<string> Tipos_Motor() const;

    /**
     * @brief Regista um protótipo de sensor, com a chave `QuemEs()` (como o Registar_Motor).
     * @param prototipo Protótipo (o Catálogo fica dono; nullptr é ignorado).
     */
    void Registar_Sensor(Sensor *prototipo);

    /**
     * @brief Cria um sensor novo do tipo com esta tag (chamado pela Fábrica no Load).
     * @param tag Tag XML do tipo (sem distinguir maiúsculas/minúsculas).
     * @return Sensor novo (o chamador fica dono) ou nullptr se o tipo não existir.
     */
    Sensor *CriarSensor(const string &tag) const;

    /** @brief Tags dos tipos de sensor registados, pela ordem de registo. */
    list<string> Tipos_Sensor() const;
};

#endif // CATALOGO_H
