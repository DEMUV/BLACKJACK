#ifndef BARAJA_H
#define BARAJA_H

#include <vector>
#include "Carta.h"
using namespace std;

/**
 * ============================================================
 * CARTA CRC - Clase: Baraja
 * ============================================================
 * Responsabilidades:
 *   - Crear un mazo completo de 52 cartas
 *   - Barajar el mazo aleatoriamente
 *   - Repartir la siguiente carta disponible
 *   - Informar cuantas cartas quedan
 *   - Restablecer/reiniciar el mazo
 *
 * Colaboraciones:
 *   - Carta   (la Baraja contiene objetos Carta)
 *   - Crupier (el Crupier solicita cartas a la Baraja)
 * ============================================================
 */

/**
 * @class Baraja
 * @brief Representa un mazo de 52 cartas de una baraja estandar.
 *
 * La baraja contiene las 4 familias (Corazones, Diamantes,
 * Treboles, Picas) con los 13 valores cada una. Permite
 * barajar y repartir cartas de forma aleatoria.
 */
class Baraja {
private:
    vector<Carta> cartas;       ///< Las 52 cartas del mazo
    int           siguienteCarta; ///< Indice de la proxima carta a repartir

    /** @brief Crea las 13 cartas de un palo y las agrega al mazo. */
    void crearPalo(const string& palo);

public:
    /**
     * @brief Constructor: crea e inicializa el mazo completo.
     *
     * Precondicion : Ninguna.
     * Postcondicion: El mazo contiene 52 cartas sin barajar.
     * Modelo verbal: Se llama a crearPalo para cada uno de los
     *                4 palos, generando las 52 cartas totales.
     */
    Baraja();

    /**
     * @brief Baraja el mazo usando el algoritmo Fisher-Yates.
     *
     * Precondicion : El mazo tiene al menos una carta.
     * Postcondicion: Las cartas estan en orden aleatorio y el
     *                indice siguiente se reinicia a 0.
     * Modelo verbal: Se recorre el vector de atras hacia adelante;
     *                en cada posicion se intercambia la carta con
     *                otra elegida aleatoriamente.
     */
    void barajar();

    /**
     * @brief Reparte la siguiente carta disponible del mazo.
     * @return La carta en la posicion actual del indice.
     *
     * Precondicion : Quedan cartas en el mazo (siguienteCarta < 52).
     * Postcondicion: El indice avanza una posicion.
     * Modelo verbal: Se retorna la carta en la posicion
     *                'siguienteCarta' y se incrementa el indice.
     */
    Carta repartirCarta();

    /**
     * @brief Retorna el numero de cartas que quedan por repartir.
     * @return Entero con las cartas disponibles.
     *
     * Precondicion : Ninguna.
     * Postcondicion: No modifica el estado del objeto.
     */
    int cartasRestantes() const;

    /**
     * @brief Reinicia la baraja: vuelve al inicio sin re-barajar.
     *
     * Precondicion : Ninguna.
     * Postcondicion: El indice siguiente regresa a 0.
     */
    void reiniciar();

    /**
     * @brief Indica si la baraja tiene el mazo completo (52 cartas).
     * @return true si el mazo tiene 52 cartas inicializadas.
     *
     * Precondicion : Ninguna.
     * Postcondicion: No modifica el estado del objeto.
     */
    bool mazoCompleto() const;

    /**
     * @brief Muestra en consola todas las cartas del mazo.
     *
     * Precondicion : Ninguna.
     * Postcondicion: No modifica el estado del objeto.
     */
    void mostrarBaraja() const;
};

#endif // BARAJA_H
