#include "JugadorHumano.h"
#include <iostream>
using namespace std;

JugadorHumano::JugadorHumano(string nombre, int saldo)
    : Jugador(nombre, saldo) {}

bool JugadorHumano::quiereMasCartas() {
    char respuesta;
    do {
        cout << "\n" << nombre << ", tu mano vale " << mano.obtenerValor()
             << ". Quieres otra carta? (s/n): ";
        cin >> respuesta;
    } while (respuesta != 's' && respuesta != 'S' &&
             respuesta != 'n' && respuesta != 'N');
    return (respuesta == 's' || respuesta == 'S');
}
