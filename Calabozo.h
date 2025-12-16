#pragma once
#include <iostream>
#include "Catalogo.h"
#include "Cuartos.h"
#include "graph.h"
#include "LinkedList.h"

class Calabozo {
public:
    Calabozo();
    ~Calabozo();

    bool generarCalabozo(std::string filename);
    unsigned int getSize();
    bool generarCuarto(unsigned int c, Monstruo& copia);
    void mostrarCalabozo();

    bool trazaRuta(unsigned int inicio, unsigned int fin);
    bool avanzaRuta();
    Cuartos* cuartoActualRuta();

private:
    Graph<Cuartos> cuartosGrafo;
    LinkedList<unsigned int>* ruta;
    LinkedList<unsigned int>::Iterator itRuta;
};
