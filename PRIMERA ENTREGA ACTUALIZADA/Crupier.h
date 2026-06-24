#ifndef CRUPIER_H
#define CRUPIER_H

#include "Jugador.h"
#include "Baraja.h"

/**
 * ============================================================
 * CARTA CRC - Clase: Crupier (hereda de Jugador)
 * ============================================================
 * Responsabilidades:
 *   - Barajar y repartir las cartas iniciales
 *   - Dar una carta adicional a cualquier jugador
 *   - Mostrar su mano (completa o parcial)
 *   - Calcular el valor de su propia mano
 *   - Pedir cartas hasta alcanzar al menos 17 (regla del crupier)
 *   - Determinar el ganador de cada ronda
 *   - Iniciar una nueva mano/ronda
 *
 * Colaboraciones:
 *   - Jugador  (el Crupier interactua con los Jugadores)
 *   - Baraja   (el Crupier usa la Baraja para repartir)
 *   - Mano     (el Crupier posee una Mano, via Jugador)
 * ============================================================
 */

/**
 * @class Crupier
 * @brief Subclase de Jugador que modela al crupier del casino.
 *
 * El crupier sigue una estrategia fija: pide carta si su total
 * es menor que 17, y se planta con 17 o mas.
 */
class Crupier : public Jugador {
private:
    Baraja baraja; ///< La baraja que maneja el crupier

public:
    /**
     * @brief Constructor del crupier.
     *
     * Precondicion : Ninguna.
     * Postcondicion: Crupier listo con baraja de 52 cartas.
     */
    Crupier();

    /**
     * @brief Baraja el mazo y prepara el juego para una nueva ronda.
     *
     * Precondicion : Ninguna.
     * Postcondicion: La baraja esta barajada y el indice en 0.
     * Modelo verbal: Se llama al metodo barajar() de la Baraja.
     *                Si quedan pocas cartas, se reinicia el mazo.
     */
    void iniciarJuego();

    /**
     * @brief Reparte 2 cartas al jugador y 2 al crupier.
     * @param jugador Referencia al jugador que recibe las cartas.
     *
     * Precondicion : La baraja tiene al menos 4 cartas.
     * Postcondicion: Jugador y crupier tienen 2 cartas cada uno.
     * Modelo verbal: Se reparten alternadamente: una al jugador,
     *                una al crupier, una al jugador, una al crupier.
     */
    void repartirCartasIniciales(Jugador& jugador);

    /**
     * @brief Da una carta adicional a un jugador.
     * @param jugador Referencia al jugador que recibe la carta.
     *
     * Precondicion : La baraja tiene al menos 1 carta.
     * Postcondicion: El jugador recibe una carta adicional.
     * Modelo verbal: Se solicita la siguiente carta a la baraja
     *                y se la envia al jugador mediante recibirCarta().
     */
    void darCarta(Jugador& jugador);

    /**
     * @brief Muestra la mano del crupier ocultando la segunda carta.
     *
     * Precondicion : El crupier tiene al menos 2 cartas.
     * Postcondicion: No modifica el estado.
     * Modelo verbal: Solo se muestra la primera carta; la segunda
     *                se muestra como [carta oculta].
     */
    void mostrarManoOculta() const;

    /**
     * @brief Muestra la mano completa del crupier.
     *
     * Precondicion : Ninguna.
     * Postcondicion: No modifica el estado.
     */
    void mostrarMano() const override;

    /**
     * @brief El crupier pide cartas hasta tener 17 o mas.
     * @return true si el crupier quiere otra carta (total < 17).
     *
     * Precondicion : El crupier tiene al menos 2 cartas.
     * Postcondicion: No modifica la mano (solo consulta).
     * Modelo verbal: Se compara el valor actual de la mano
     *                con 17; si es menor, retorna true.
     */
    bool quiereMasCartas() override;

    /**
     * @brief Determina el resultado de la ronda.
     * @param jugador Referencia constante al jugador.
     * @return  1 si gana el jugador
     *          0 si es empate
     *         -1 si gana el crupier
     *
     * Precondicion : Ambos (jugador y crupier) han terminado su turno.
     * Postcondicion: No modifica el estado de ninguno.
     * Modelo verbal: Se evaluan las condiciones en este orden:
     *   1. Si el jugador tiene blackjack y el crupier no => jugador gana.
     *   2. Si el jugador se paso => crupier gana.
     *   3. Si el crupier se paso => jugador gana.
     *   4. Si ambos tienen el mismo puntaje >= 17 => empate.
     *   5. Quien tenga mayor puntaje gana.
     */
    int determinarGanador(const Jugador& jugador) const;

    /**
     * @brief Prepara al crupier para una nueva ronda (limpia mano).
     *
     * Precondicion : Ninguna.
     * Postcondicion: La mano del crupier queda vacia.
     */
    void nuevaRonda();
};

#endif // CRUPIER_H
