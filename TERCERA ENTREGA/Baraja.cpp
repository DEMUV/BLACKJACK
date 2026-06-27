#include "Baraja.h"
#include <algorithm>
#include <random>
#include <iostream>
#include <ctime>
using namespace std;

// Valores de las cartas en blackjack
static const string NOMBRES[] = {"A","2","3","4","5","6","7","8","9","10","J","Q","K"};
static const int    VALORES[] = { 1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 10, 10, 10};

void Baraja::crearPalo(const string& palo) {
    for (int i = 0; i < 13; i++) {
        cartas.push_back(Carta(NOMBRES[i], palo, VALORES[i]));
    }
}

Baraja::Baraja() : siguienteCarta(0) {
    crearPalo("Corazones");
    crearPalo("Diamantes");
    crearPalo("Treboles");
    crearPalo("Picas");
}

void Baraja::barajar() {
    mt19937 generador(static_cast<unsigned>(time(nullptr)));
    shuffle(cartas.begin(), cartas.end(), generador);
    siguienteCarta = 0;
}

Carta Baraja::repartirCarta() {
    return cartas[siguienteCarta++];
}

int Baraja::cartasRestantes() const {
    return (int)cartas.size() - siguienteCarta;
}

void Baraja::reiniciar() {
    siguienteCarta = 0;
}

bool Baraja::mazoCompleto() const {
    return cartas.size() == 52;
}

void Baraja::mostrarBaraja() const {
    for (const auto& c : cartas) {
        cout << c.toString() << "\n";
    }
}
