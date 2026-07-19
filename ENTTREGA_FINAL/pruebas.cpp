

#include <cassert>
#include <iostream>
#include "Carta.h"
#include "Mano.h"
#include "Baraja.h"
#include "Jugador.h"
#include "JugadorHumano.h"
#include "Crupier.h"
using namespace std;


void probarCarta() {
    cout << "[Carta] ";

    Carta c("A", "Corazones", 1);
    assert(c.obtenerNombre() == "A");
    assert(c.obtenerPalo()   == "Corazones");
    assert(c.obtenerValor()  == 1);
    assert(c.esAs()    == true);
    assert(c.esFigura()== false);

    Carta k("K", "Picas", 10);
    assert(k.esFigura()== true);
    assert(k.esAs()    == false);
    assert(k.obtenerValor() == 10);

    Carta t("7", "Treboles", 7);
    assert(t.esFigura()== false);
    assert(t.esAs()    == false);

    cout << "OK\n";
}


void probarMano() {
    cout << "[Mano] ";

    
    Mano m;
    m.agregarCarta(Carta("5", "Corazones", 5));
    m.agregarCarta(Carta("7", "Picas",     7));
    assert(m.obtenerValor()       == 12);
    assert(m.obtenerCantidadCartas() == 2);
    assert(m.sePaso()             == false);

    
    Mano m2;
    m2.agregarCarta(Carta("A", "Corazones", 1));
    m2.agregarCarta(Carta("7", "Picas",     7));
    assert(m2.obtenerValor() == 18); 

    
    Mano m3;
    m3.agregarCarta(Carta("A",  "Corazones", 1));
    m3.agregarCarta(Carta("7",  "Picas",     7));
    m3.agregarCarta(Carta("K",  "Treboles", 10));
    assert(m3.obtenerValor() == 18); 

    
    Mano m4;
    m4.agregarCarta(Carta("K", "Picas",     10));
    m4.agregarCarta(Carta("Q", "Corazones", 10));
    m4.agregarCarta(Carta("5", "Diamantes",  5));
    assert(m4.sePaso() == true);
    assert(m4.obtenerValor() == 25);

    
    Mano m5;
    m5.agregarCarta(Carta("A",  "Corazones", 1));
    m5.agregarCarta(Carta("K",  "Picas",    10));
    assert(m5.esBlackjack()    == true);
    assert(m5.obtenerValor()   == 21);

    
    m5.limpiar();
    assert(m5.obtenerCantidadCartas() == 0);

    cout << "OK\n";
}


void probarBaraja() {
    cout << "[Baraja] ";

    Baraja b;
    assert(b.mazoCompleto()     == true);
    assert(b.cartasRestantes()  == 52);

    b.barajar();
    assert(b.cartasRestantes()  == 52);

    Carta c = b.repartirCarta();
    assert(b.cartasRestantes()  == 51);
    assert(!c.obtenerNombre().empty());

    b.reiniciar();
    assert(b.cartasRestantes()  == 52);

    cout << "OK\n";
}


void probarCrupier() {
    cout << "[Crupier] ";

    Crupier cr;

    
    cr.recibirCarta(Carta("9", "Picas",     9));
    cr.recibirCarta(Carta("7", "Corazones", 7));
    assert(cr.obtenerValorMano() == 16);
    assert(cr.quiereMasCartas()  == true);
    cr.limpiarMano();

    
    cr.recibirCarta(Carta("10", "Picas",    10));
    cr.recibirCarta(Carta("7",  "Corazones", 7));
    assert(cr.obtenerValorMano() == 17);
    assert(cr.quiereMasCartas()  == false);

    cout << "OK\n";
}


void probarDeterminarGanador() {
    cout << "[determinarGanador] ";

    Crupier cr;
    JugadorHumano jh("Test", 500);

    
    jh.recibirCarta(Carta("K", "Picas",     10));
    jh.recibirCarta(Carta("10","Corazones", 10));
    cr.recibirCarta(Carta("9", "Picas",      9));
    cr.recibirCarta(Carta("9", "Corazones",  9));
    assert(cr.determinarGanador(jh) == 1);

    jh.limpiarMano();
    cr.limpiarMano();

    
    jh.recibirCarta(Carta("K", "Picas",    10));
    jh.recibirCarta(Carta("Q", "Corazones",10));
    jh.recibirCarta(Carta("5", "Treboles",  5));
    cr.recibirCarta(Carta("9", "Picas",     9));
    cr.recibirCarta(Carta("8", "Corazones", 8));
    assert(cr.determinarGanador(jh) == -1);

    jh.limpiarMano();
    cr.limpiarMano();

    
    jh.recibirCarta(Carta("9", "Picas",     9));
    jh.recibirCarta(Carta("9", "Corazones", 9));
    cr.recibirCarta(Carta("K", "Picas",    10));
    cr.recibirCarta(Carta("8", "Corazones", 8));
    assert(cr.determinarGanador(jh) == 0);

    cout << "OK\n";
}

int main() {
    cout << "=== PRUEBAS UNITARIAS BLACKJACK ===\n\n";

    try {
        probarCarta();
        probarMano();
        probarBaraja();
        probarCrupier();
        probarDeterminarGanador();
        cout << "\nTodas las pruebas pasaron exitosamente.\n";
    } catch (const exception& e) {
        cout << "\nERROR: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
