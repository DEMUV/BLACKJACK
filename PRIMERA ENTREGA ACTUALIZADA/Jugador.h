#ifndef JUGADOR_H
#define JUGADOR_H

#include <string>
#include "Mano.h"
using namespace std;

/**
 * ============================================================
 * CARTA CRC - Clase: Jugador (clase base)
 * ============================================================
 * Responsabilidades:
 *   - Mantener y mostrar su mano de cartas
 *   - Calcular el valor de su mano
 *   - Saber cuantas cartas tiene
 *   - Determinar si se paso (valor > 21)
 *   - Determinar si tiene blackjack
 *   - Gestionar su saldo y apuesta
 *   - Decidir si quiere mas cartas (polimorfismo)
 *
 * Colaboraciones:
 *   - Mano    (el Jugador posee una Mano)
 *   - Crupier (el Crupier interactua con el Jugador)
 * ============================================================
 */

/**
 * @class Jugador
 * @brief Clase base que modela a cualquier participante del juego.
 *
 * Sirve de superclase para JugadorHumano y Crupier mediante herencia.
 * Encapsula los atributos comunes: nombre, mano y saldo.
 */
class Jugador {
protected:
    string nombre;  ///< Nombre del jugador
    Mano   mano;    ///< Mano de cartas del jugador
    int    saldo;   ///< Saldo en fichas/dinero del jugador
    int    apuesta; ///< Apuesta actual

public:
    /**
     * @brief Constructor del jugador.
     * @param nombre Nombre del jugador.
     * @param saldo  Saldo inicial.
     *
     * Precondicion : nombre es un string valido; saldo >= 0.
     * Postcondicion: El jugador queda inicializado con mano vacia.
     */
    Jugador(string nombre, int saldo = 0);

    /** @brief Destructor virtual para soporte de polimorfismo. */
    virtual ~Jugador() = default;

    /**
     * @brief Retorna el nombre del jugador.
     * @return string con el nombre.
     */
    string obtenerNombre() const;

    /**
     * @brief Retorna una referencia a la mano del jugador.
     * @return Referencia constante a la Mano.
     */
    const Mano& obtenerMano() const;

    /**
     * @brief Retorna el valor actual de la mano.
     * @return Entero con el valor total.
     */
    int obtenerValorMano() const;

    /**
     * @brief Muestra la mano completa en consola.
     *
     * Precondicion : Ninguna.
     * Postcondicion: No modifica el estado.
     */
    virtual void mostrarMano() const;

    /**
     * @brief Agrega una carta a la mano del jugador.
     * @param carta Carta a agregar.
     *
     * Precondicion : carta es un objeto Carta valido.
     * Postcondicion: La carta queda en la mano.
     * Modelo verbal: Se delega la operacion a la clase Mano.
     */
    void recibirCarta(const Carta& carta);

    /**
     * @brief Indica si el jugador se paso de 21.
     * @return true si el valor de la mano supera 21.
     */
    bool sePaso() const;

    /**
     * @brief Indica si el jugador tiene blackjack natural.
     * @return true si tiene As + carta de valor 10 en 2 cartas.
     */
    bool tieneBlackjack() const;

    /**
     * @brief Limpia la mano para una nueva ronda.
     *
     * Precondicion : Ninguna.
     * Postcondicion: La mano queda vacia.
     */
    void limpiarMano();

    /**
     * @brief Retorna el saldo actual del jugador.
     * @return Entero con el saldo.
     */
    int obtenerSaldo() const;

    /**
     * @brief Establece la apuesta del jugador para la ronda.
     * @param monto Monto a apostar.
     *
     * Precondicion : monto > 0 y monto <= saldo.
     * Postcondicion: La apuesta queda registrada.
     */
    void establecerApuesta(int monto);

    /**
     * @brief Retorna la apuesta actual.
     * @return Entero con la apuesta.
     */
    int obtenerApuesta() const;

    /**
     * @brief Suma dinero al saldo (ganancia).
     * @param monto Monto a agregar.
     */
    void ganar(int monto);

    /**
     * @brief Resta la apuesta del saldo (perdida).
     */
    void perder();

    /**
     * @brief Metodo virtual puro: cada subclase decide si quiere mas cartas.
     * @return true si quiere otra carta (pedir), false si se planta.
     *
     * Precondicion : La mano tiene al menos 2 cartas.
     * Postcondicion: No modifica la mano.
     */
    virtual bool quiereMasCartas() = 0;
};

#endif // JUGADOR_H
