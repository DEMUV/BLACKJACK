#include "ControladorJuego.h"
#include <iostream>
#include <limits>
using namespace std;

ControladorJuego::ControladorJuego(string nombreJugador, int saldoInicial)
    : jugador(nombreJugador, saldoInicial) {}

void ControladorJuego::gestionarApuesta() {
    int monto = 0;
    int saldo = jugador.obtenerSaldo();
    cout << "\nTu saldo actual: $" << saldo << "\n";
    do {
        cout << "Ingresa tu apuesta (1 - " << saldo << "): $";
        cin >> monto;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            monto = 0;
        }
    } while (monto < 1 || monto > saldo);
    jugador.establecerApuesta(monto);
    cout << "Apuesta registrada: $" << monto << "\n";
}

void ControladorJuego::turnoJugador() {
    // Mostrar mano del jugador y primera carta del crupier
    jugador.mostrarMano();
    crupier.mostrarManoOculta();

    // Verificar blackjack inmediato
    if (jugador.tieneBlackjack()) {
        cout << "\n*** BLACKJACK! ***\n";
        return;
    }

    // Ciclo de pedir cartas
    while (!jugador.sePaso() && jugador.quiereMasCartas()) {
        crupier.darCarta(jugador);
        jugador.mostrarMano();
        if (jugador.sePaso()) {
            cout << "\n*** Te pasaste! ***\n";
        }
    }
}

void ControladorJuego::turnoCrupier() {
    cout << "\n--- Turno del Crupier ---\n";
    crupier.mostrarMano();

    if (jugador.sePaso()) {
        cout << "(El jugador ya se paso, el crupier gana.)\n";
        return;
    }

    while (crupier.quiereMasCartas() && !crupier.sePaso()) {
        crupier.darCarta(crupier);
        crupier.mostrarMano();
    }
    if (crupier.sePaso()) {
        cout << "*** El crupier se paso! ***\n";
    }
}

void ControladorJuego::procesarResultado() {
    int resultado = crupier.determinarGanador(jugador);
    int apuesta   = jugador.obtenerApuesta();

    cout << "\n========== RESULTADO ==========\n";
    jugador.mostrarMano();
    crupier.mostrarMano();

    if (resultado == 1) {
        int ganancia = jugador.tieneBlackjack() ? (apuesta * 3 / 2) : apuesta;
        jugador.ganar(ganancia);
        cout << "GANASTE $" << ganancia
             << "! Nuevo saldo: $" << jugador.obtenerSaldo() << "\n";
    } else if (resultado == -1) {
        jugador.perder();
        cout << "PERDISTE $" << apuesta
             << ". Nuevo saldo: $" << jugador.obtenerSaldo() << "\n";
    } else {
        cout << "EMPATE! Se devuelve tu apuesta. Saldo: $"
             << jugador.obtenerSaldo() << "\n";
    }
    cout << "================================\n";
}

void ControladorJuego::iniciar() {
    cout << "========================================\n";
    cout << "   BIENVENIDO AL BLACKJACK - Univalle   \n";
    cout << "========================================\n";

    char seguir = 's';
    while ((seguir == 's' || seguir == 'S') && jugador.obtenerSaldo() > 0) {
        // Preparar ronda
        jugador.limpiarMano();
        crupier.nuevaRonda();
        crupier.iniciarJuego();

        // Apuesta
        gestionarApuesta();

        // Repartir cartas iniciales
        crupier.repartirCartasIniciales(jugador);

        // Turno del jugador
        turnoJugador();

        // Turno del crupier (si el jugador no se paso ni tiene BJ puro)
        if (!jugador.sePaso()) {
            turnoCrupier();
        }

        // Resultado
        procesarResultado();

        if (jugador.obtenerSaldo() <= 0) {
            cout << "\nSin saldo. Fin del juego.\n";
            break;
        }

        do {
            cout << "\nJugar otra ronda? (s/n): ";
            cin >> seguir;
        } while (seguir != 's' && seguir != 'S' && seguir != 'n' && seguir != 'N');
    }

    cout << "\nGracias por jugar! Saldo final: $"
         << jugador.obtenerSaldo() << "\n";
}
