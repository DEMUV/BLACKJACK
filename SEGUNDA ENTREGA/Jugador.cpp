#include "Jugador.h"
#include <iostream>
using namespace std;

Jugador::Jugador(string nombre, int saldo)
    : nombre(nombre), saldo(saldo), apuesta(0) {}

string Jugador::obtenerNombre() const { return nombre; }

const Mano& Jugador::obtenerMano() const { return mano; }

int Jugador::obtenerValorMano() const { return mano.obtenerValor(); }

void Jugador::mostrarMano() const {
    cout << "\nMano de " << nombre << ":\n";
    mano.mostrarMano();
    cout << "  Total: " << mano.obtenerValor() << "\n";
}

void Jugador::recibirCarta(const Carta& carta) {
    mano.agregarCarta(carta);
}

bool Jugador::sePaso() const { return mano.sePaso(); }

bool Jugador::tieneBlackjack() const { return mano.esBlackjack(); }

void Jugador::limpiarMano() { mano.limpiar(); }

int Jugador::obtenerSaldo()   const { return saldo;   }
int Jugador::obtenerApuesta() const { return apuesta; }

void Jugador::establecerApuesta(int monto) { apuesta = monto; }

void Jugador::ganar(int monto) { saldo += monto; }

void Jugador::perder() { saldo -= apuesta; }
