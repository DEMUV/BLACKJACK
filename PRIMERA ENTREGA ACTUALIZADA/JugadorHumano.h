#ifndef JUGADORHUMANO_H
#define JUGADORHUMANO_H

#include "Jugador.h"

/**
 * ============================================================
 * CARTA CRC - Clase: JugadorHumano (hereda de Jugador)
 * ============================================================
 * Responsabilidades:
 *   - Interactuar con el usuario via consola
 *   - Decidir si pide carta o se planta (entrada del usuario)
 *
 * Colaboraciones:
 *   - Jugador (clase base)
 *   - Crupier (el Crupier pregunta al JugadorHumano)
 * ============================================================
 */

/**
 * @class JugadorHumano
 * @brief Subclase de Jugador que representa a un jugador humano.
 *
 * Implementa quiereMasCartas() leyendo la decision del usuario
 * desde la entrada estandar.
 */
class JugadorHumano : public Jugador {
public:
    /**
     * @brief Constructor.
     * @param nombre Nombre del jugador humano.
     * @param saldo  Saldo inicial (por defecto 1000).
     *
     * Precondicion : nombre valido; saldo >= 0.
     * Postcondicion: Jugador listo con mano vacia.
     */
    JugadorHumano(string nombre, int saldo = 1000);

    /**
     * @brief Pregunta al usuario si desea otra carta.
     * @return true si el usuario ingresa 's', false con 'n'.
     *
     * Precondicion : La mano tiene al menos 2 cartas.
     * Postcondicion: No modifica la mano.
     * Modelo verbal: Se muestra la mano actual y se lee la
     *                decision del usuario por teclado. Se repite
     *                la pregunta hasta recibir 's' o 'n'.
     */
    bool quiereMasCartas() override;
};

#endif // JUGADORHUMANO_H
