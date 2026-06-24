#include "Carta.h"

// ---------------------------------------------------------------
// Constructor
// ---------------------------------------------------------------
Carta::Carta(string nombre, string palo, int valor)
    : nombre(nombre), palo(palo), valor(valor) {}

// ---------------------------------------------------------------
// Getters
// ---------------------------------------------------------------
string Carta::obtenerNombre() const { return nombre; }
string Carta::obtenerPalo()   const { return palo;   }
int    Carta::obtenerValor()  const { return valor;  }

// ---------------------------------------------------------------
// Setters
// ---------------------------------------------------------------
void Carta::establecerNombre(string n) { nombre = n; }
void Carta::establecerPalo(string p)   { palo   = p; }
void Carta::establecerValor(int v)     { valor  = v; }

// ---------------------------------------------------------------
// Metodos de consulta
// ---------------------------------------------------------------
bool Carta::esFigura() const {
    return (nombre == "J" || nombre == "Q" || nombre == "K");
}

bool Carta::esAs() const {
    return (nombre == "A");
}

string Carta::toString() const {
    return nombre + " de " + palo;
}
