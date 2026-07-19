#include "ControladorJuego.h"
#include <iostream>
#include <string>
using namespace std;

int main() {
    string nombre;
    cout << "Ingresa tu nombre: ";
    cin >> nombre;

    ControladorJuego juego(nombre, 1000);
    juego.iniciar();

    return 0;
}
