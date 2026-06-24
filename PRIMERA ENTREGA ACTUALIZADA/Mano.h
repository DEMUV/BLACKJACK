#ifndef MANO_H
#define MANO_H

#include <vector>
#include "Carta.h"
using namespace std;

/**
 * ============================================================
 * CARTA CRC - Clase: Mano
 * ============================================================
 * Responsabilidades:
 *   - Saber cuantas cartas hay en la mano
 *   - Conocer el valor total de la mano (con logica de As)
 *   - Mostrar las cartas de la mano
 *   - Agregar una carta a la mano
 *   - Determinar si la mano es blackjack (21 con 2 cartas)
 *
 * Colaboraciones:
 *   - Carta   (la Mano contiene objetos Carta)
 *   - Jugador (el Jugador posee una Mano)
 *   - Crupier (el Crupier posee una Mano)
 * ============================================================
 */

/**
 * @class Mano
 * @brief Representa la mano de cartas de un jugador o del crupier.
 *
 * Gestiona una coleccion de objetos Carta y calcula el valor
 * total aplicando la regla del As (1 u 11) de blackjack.
 */
class Mano {
private:
    vector<Carta> cartas; ///< Cartas que componen la mano

public:
    /**
     * @brief Constructor por defecto. Crea una mano vacia.
     *
     * Precondicion : Ninguna.
     * Postcondicion: La mano esta vacia (sin cartas).
     */
    Mano();

    /**
     * @brief Agrega una carta a la mano.
     * @param carta La carta que se va a agregar.
     *
     * Precondicion : carta es un objeto Carta valido.
     * Postcondicion: La carta queda incluida en la mano.
     * Modelo verbal: Se toma la carta recibida y se inserta
     *                al final del vector de cartas.
     */
    void agregarCarta(const Carta& carta);

    /**
     * @brief Calcula y retorna el valor total de la mano.
     * @return Entero con la suma de valores; el As se cuenta
     *         como 11 si no supera 21, o como 1 en caso contrario.
     *
     * Precondicion : La mano tiene al menos una carta.
     * Postcondicion: No modifica el estado de la mano.
     * Modelo verbal: Se suman los valores de todas las cartas.
     *                Por cada As presente se verifica si sumar 10
     *                adicionales (11-1) mantiene el total <= 21.
     */
    int obtenerValor() const;

    /**
     * @brief Retorna la cantidad de cartas en la mano.
     * @return Entero con el numero de cartas.
     *
     * Precondicion : Ninguna.
     * Postcondicion: No modifica el estado de la mano.
     */
    int obtenerCantidadCartas() const;

    /**
     * @brief Muestra todas las cartas de la mano en consola.
     *
     * Precondicion : Ninguna.
     * Postcondicion: No modifica el estado de la mano.
     * Modelo verbal: Se recorre el vector de cartas e imprime
     *                la representacion en texto de cada una.
     */
    void mostrarMano() const;

    /**
     * @brief Muestra solo la primera carta (para el crupier al inicio).
     *
     * Precondicion : La mano tiene al menos una carta.
     * Postcondicion: No modifica el estado de la mano.
     */
    void mostrarPrimeraCarta() const;

    /**
     * @brief Indica si el valor de la mano supera 21 (se paso).
     * @return true si el valor > 21.
     *
     * Precondicion : La mano tiene al menos una carta.
     * Postcondicion: No modifica el estado de la mano.
     */
    bool sePaso() const;

    /**
     * @brief Indica si la mano es exactamente blackjack
     *        (As + figura/10 en las dos primeras cartas).
     * @return true si es blackjack natural.
     *
     * Precondicion : La mano tiene exactamente 2 cartas.
     * Postcondicion: No modifica el estado de la mano.
     */
    bool esBlackjack() const;

    /**
     * @brief Limpia todas las cartas de la mano.
     *
     * Precondicion : Ninguna.
     * Postcondicion: La mano queda vacia.
     */
    void limpiar();

    /**
     * @brief Retorna la carta en la posicion indicada.
     * @param indice Posicion (0-based).
     * @return Referencia constante a la Carta.
     *
     * Precondicion : indice >= 0 e indice < cantidadCartas.
     * Postcondicion: No modifica el estado de la mano.
     */
    const Carta& obtenerCarta(int indice) const;
};

#endif // MANO_H
