#ifndef CONTROLADORJUEGO_H
#define CONTROLADORJUEGO_H

#include "Crupier.h"
#include "JugadorHumano.h"

/**
 * ============================================================
 * CARTA CRC - Clase: ControladorJuego (Patron Controlador)
 * ============================================================
 * Responsabilidades:
 *   - Orquestar el flujo completo de una partida de Blackjack
 *   - Gestionar el turno del jugador y del crupier
 *   - Mostrar los resultados de cada ronda
 *   - Preguntar si se desea jugar otra ronda
 *   - Actualizar el saldo del jugador segun el resultado
 *
 * Colaboraciones:
 *   - Crupier       (el controlador coordina al crupier)
 *   - JugadorHumano (el controlador coordina al jugador)
 * ============================================================
 *
 * @class ControladorJuego
 * @brief Clase controladora que gestiona el flujo del juego Blackjack.
 *
 * Implementa el patron Controlador (GRASP): una unica clase recibe
 * los eventos del sistema y delega a Crupier y Jugador segun
 * la logica del juego.
 */
class ControladorJuego {
private:
    Crupier       crupier;  ///< El crupier del juego
    JugadorHumano jugador;  ///< El jugador humano

    /**
     * @brief Gestiona la apuesta inicial del jugador para la ronda.
     *
     * Precondicion : El jugador tiene saldo > 0.
     * Postcondicion: Se registra la apuesta del jugador.
     * Modelo verbal: Se pide al usuario que ingrese un monto
     *                entre 1 y su saldo actual; se valida y registra.
     */
    void gestionarApuesta();

    /**
     * @brief Ejecuta el turno del jugador (pedir/plantarse).
     *
     * Precondicion : El jugador tiene 2 cartas iniciales.
     * Postcondicion: El jugador tiene su mano final.
     * Modelo verbal: Mientras el jugador quiera mas cartas y
     *                no se haya pasado, se le reparte una carta.
     */
    void turnoJugador();

    /**
     * @brief Ejecuta el turno del crupier (segun regla de 17).
     *
     * Precondicion : El jugador ha completado su turno.
     * Postcondicion: El crupier tiene su mano final.
     * Modelo verbal: Mientras el crupier quiera mas cartas y
     *                no se haya pasado, se le reparte una carta.
     */
    void turnoCrupier();

    /**
     * @brief Procesa y muestra el resultado de la ronda.
     *
     * Precondicion : Ambos han completado su turno.
     * Postcondicion: El saldo del jugador se actualiza.
     * Modelo verbal: Se invoca determinarGanador(); se imprime
     *                el resultado y se aplica la ganancia/perdida
     *                al saldo del jugador.
     */
    void procesarResultado();

public:
    /**
     * @brief Constructor del controlador.
     * @param nombreJugador Nombre del jugador humano.
     * @param saldoInicial  Saldo con el que empieza el jugador.
     *
     * Precondicion : nombreJugador valido; saldoInicial > 0.
     * Postcondicion: Controlador listo con jugador y crupier.
     */
    ControladorJuego(string nombreJugador, int saldoInicial = 1000);

    /**
     * @brief Inicia y ejecuta el bucle principal del juego.
     *
     * Precondicion : El controlador esta inicializado.
     * Postcondicion: El juego termina cuando el jugador decide
     *                salir o se queda sin saldo.
     * Modelo verbal: Se repite el ciclo: apuesta -> repartir ->
     *                turno jugador -> turno crupier -> resultado.
     *                Al final de cada ronda se pregunta si
     *                desea continuar.
     */
    void iniciar();
};

#endif // CONTROLADORJUEGO_H
