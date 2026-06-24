#ifndef CARTA_H
#define CARTA_H

#include <string>
using namespace std;

/**
 * ============================================================
 * CARTA CRC - Clase: Carta
 * ============================================================
 * Responsabilidades:
 *   - Conocer su valor nominal
 *   - Conocer su tipo o palo
 *   - Informar su valor para el juego de blackjack
 *
 * Colaboraciones:
 *   - Baraja (la Carta es parte de la Baraja)
 *   - Mano   (la Carta se agrega a una Mano)
 * ============================================================
 */

/**
 * @class Carta
 * @brief Representa una carta individual de la baraja.
 *
 * Cada carta tiene un nombre (A, 2, 3, ..., 10, J, Q, K),
 * un palo (Corazones, Diamantes, Treboles, Picas) y un valor
 * numerico usado en el juego de blackjack.
 * Los ases valen 1 u 11; J, Q, K valen 10.
 */
class Carta {
private:
    string nombre;  ///< Nombre de la carta: "A", "2"..."10", "J", "Q", "K"
    string palo;    ///< Palo: "Corazones", "Diamantes", "Treboles", "Picas"
    int    valor;   ///< Valor numerico en blackjack

public:
    /**
     * @brief Constructor de la carta.
     * @param nombre Nombre de la carta (ej. "A", "K", "7").
     * @param palo   Palo de la carta.
     * @param valor  Valor numerico inicial (el As se gestiona en Mano).
     *
     * Precondicion : nombre y palo son strings validos; valor >= 1.
     * Postcondicion: La carta queda inicializada con los valores dados.
     */
    Carta(string nombre, string palo, int valor);

    /**
     * @brief Retorna el nombre de la carta.
     * @return string con el nombre (ej. "A", "10", "Q").
     *
     * Precondicion : La carta esta inicializada.
     * Postcondicion: No modifica el estado del objeto.
     */
    string obtenerNombre() const;

    /**
     * @brief Retorna el palo de la carta.
     * @return string con el palo.
     *
     * Precondicion : La carta esta inicializada.
     * Postcondicion: No modifica el estado del objeto.
     */
    string obtenerPalo() const;

    /**
     * @brief Retorna el valor numerico de la carta.
     * @return Entero con el valor (1-11).
     *
     * Precondicion : La carta esta inicializada.
     * Postcondicion: No modifica el estado del objeto.
     */
    int obtenerValor() const;

    /**
     * @brief Establece el nombre de la carta.
     * @param nombre Nuevo nombre.
     *
     * Precondicion : nombre es un string valido.
     * Postcondicion: El nombre de la carta cambia al valor dado.
     */
    void establecerNombre(string nombre);

    /**
     * @brief Establece el palo de la carta.
     * @param palo Nuevo palo.
     *
     * Precondicion : palo es un string valido.
     * Postcondicion: El palo de la carta cambia al valor dado.
     */
    void establecerPalo(string palo);

    /**
     * @brief Establece el valor numerico de la carta.
     * @param valor Nuevo valor.
     *
     * Precondicion : valor >= 1.
     * Postcondicion: El valor de la carta cambia al dado.
     */
    void establecerValor(int valor);

    /**
     * @brief Indica si la carta es una figura (J, Q, K).
     * @return true si es figura, false en caso contrario.
     *
     * Precondicion : La carta esta inicializada.
     * Postcondicion: No modifica el estado del objeto.
     */
    bool esFigura() const;

    /**
     * @brief Indica si la carta es un As.
     * @return true si es As, false en caso contrario.
     *
     * Precondicion : La carta esta inicializada.
     * Postcondicion: No modifica el estado del objeto.
     */
    bool esAs() const;

    /**
     * @brief Retorna una representacion en texto de la carta.
     * @return string con formato "nombre de palo".
     *
     * Precondicion : La carta esta inicializada.
     * Postcondicion: No modifica el estado del objeto.
     */
    string toString() const;
};

#endif // CARTA_H
