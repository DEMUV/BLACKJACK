#include "Mano.h"
#include <iostream>
using namespace std;

Mano::Mano() {}

void Mano::agregarCarta(const Carta& carta) {
    cartas.push_back(carta);
}

int Mano::obtenerValor() const {
    int total = 0;
    int ases  = 0;

    for (const auto& c : cartas) {
        total += c.obtenerValor();
        if (c.esAs()) ases++;
    }

    // Ajustar ases: si sumar 10 no supera 21, contar el As como 11
    while (ases > 0 && total + 10 <= 21) {
        total += 10;
        ases--;
    }

    return total;
}

int Mano::obtenerCantidadCartas() const {
    return (int)cartas.size();
}

void Mano::mostrarMano() const {
    for (const auto& c : cartas) {
        cout << "  " << c.toString() << " (valor: " << c.obtenerValor() << ")\n";
    }
}

void Mano::mostrarPrimeraCarta() const {
    if (!cartas.empty()) {
        cout << "  " << cartas[0].toString() << "\n";
        cout << "  [carta oculta]\n";
    }
}

bool Mano::sePaso() const {
    return obtenerValor() > 21;
}

bool Mano::esBlackjack() const {
    if (cartas.size() != 2) return false;
    bool tieneAs    = (cartas[0].esAs()     || cartas[1].esAs());
    bool tieneDiez  = (cartas[0].obtenerValor() == 10 || cartas[1].obtenerValor() == 10);
    return tieneAs && tieneDiez;
}

void Mano::limpiar() {
    cartas.clear();
}

const Carta& Mano::obtenerCarta(int indice) const {
    return cartas[indice];
}
