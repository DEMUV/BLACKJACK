#include "Crupier.h"
#include <iostream>
using namespace std;

Crupier::Crupier() : Jugador("Crupier", 0) {
    baraja.barajar();
}

void Crupier::iniciarJuego() {
    if (baraja.cartasRestantes() < 15) {
        baraja.reiniciar();
        baraja.barajar();
        cout << "[Se baraja un nuevo mazo]\n";
    }
}

void Crupier::repartirCartasIniciales(Jugador& jugador) {
    jugador.recibirCarta(baraja.repartirCarta());
    this->recibirCarta(baraja.repartirCarta());
    jugador.recibirCarta(baraja.repartirCarta());
    this->recibirCarta(baraja.repartirCarta());
}

void Crupier::darCarta(Jugador& jugador) {
    jugador.recibirCarta(baraja.repartirCarta());
}

void Crupier::mostrarManoOculta() const {
    cout << "\nMano del Crupier:\n";
    mano.mostrarPrimeraCarta();
}

void Crupier::mostrarMano() const {
    cout << "\nMano del Crupier:\n";
    mano.mostrarMano();
    cout << "  Total: " << mano.obtenerValor() << "\n";
}

bool Crupier::quiereMasCartas() {
    return mano.obtenerValor() < 17;
}

int Crupier::determinarGanador(const Jugador& jugador) const {
    int valorJugador  = jugador.obtenerMano().obtenerValor();
    int valorCrupier  = mano.obtenerValor();
    bool bjJugador    = jugador.tieneBlackjack();
    bool bjCrupier    = mano.esBlackjack();

    // Blackjack natural del jugador sin blackjack del crupier
    if (bjJugador && !bjCrupier) return 1;
    // Ambos tienen blackjack => empate
    if (bjJugador && bjCrupier)  return 0;

    // Jugador se paso
    if (jugador.sePaso())  return -1;
    // Crupier se paso
    if (this->sePaso())    return  1;

    // Empate con al menos 17
    if (valorJugador == valorCrupier && valorJugador >= 17) return 0;

    // Comparacion normal
    if (valorJugador > valorCrupier) return  1;
    if (valorJugador < valorCrupier) return -1;
    return 0; // Empate exacto
}

void Crupier::nuevaRonda() {
    limpiarMano();
}
