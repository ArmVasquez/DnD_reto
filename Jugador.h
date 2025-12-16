#pragma once
#include <iostream>
#include "LinkedList.h"
#include "Monstruo.h"

class Jugador {
public:
    Jugador();
    Jugador(std::string nombre);
    ~Jugador();

    std::string getUsuario();
    void setUsuario(std::string nombre);
    void mostrarVencidos();
    void agregarVencidos(Monstruo *m);

private:
    std::string usuario;
    LinkedList <Monstruo*> Vencidos;
};