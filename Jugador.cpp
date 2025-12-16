#include "Jugador.h"
#include <iostream>

Jugador::Jugador(){
    usuario = " ";
}

Jugador::Jugador (std::string nombre){
    usuario = nombre;
}

Jugador::~Jugador(){
    while (!Vencidos.isEmpty()) {
        Monstruo* m = *Vencidos.begin();
        delete m;
        Vencidos.deleteFromStart();
    }
    Vencidos.deleteList();
}
std::string Jugador::getUsuario(){
    return usuario;
}

void Jugador::setUsuario(std::string nombre) {
    usuario = nombre;
}

void Jugador::agregarVencidos(Monstruo* m) {
    if (m == nullptr) {
        return;
    }

    Vencidos.insertAtEnd(new (std::nothrow) Monstruo(*m));
}

void Jugador::mostrarVencidos(){
    std::cout << "Monstruos vencidos de " << usuario << ":\n";
    Vencidos.printList();
}
