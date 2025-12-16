#include "Calabozo.h"
#include <iostream>

Calabozo::Calabozo() : ruta(nullptr), itRuta(nullptr) {}

Calabozo::~Calabozo() {}

bool Calabozo::generarCalabozo(std::string filename) {
    if (!cuartosGrafo.loadFromFile(filename)) {
        return false;
    }

    std::cout << "Carga de archivo para calabozo exitosa" << std::endl;
    return true;
}

unsigned int Calabozo::getSize() {
    return cuartosGrafo.getVertexCount();
}

bool Calabozo::generarCuarto(unsigned int c, Monstruo& copia) {
    Cuartos cuarto(c + 1, copia);

    if (!cuartosGrafo.setVertexData(c, cuarto)) {
        return false;
    }
    return true;
}

void Calabozo::mostrarCalabozo(){
    cuartosGrafo.printGraph();
    return;
}

bool Calabozo::trazaRuta(unsigned int inicio, unsigned int fin) {
    if (!cuartosGrafo.bfsPath(inicio, fin)) {
        return false;
    }

    ruta = cuartosGrafo.getLastPath();
    itRuta = ruta->begin();

    return true;
}

Cuartos* Calabozo::cuartoActualRuta() {
    if (!ruta || itRuta == ruta->end()) {
        return nullptr;
    }

    unsigned int verticeActual = *itRuta;
    Cuartos* data = cuartosGrafo.getVertexData(verticeActual);
    return data;
}

bool Calabozo::avanzaRuta() {
    if (!ruta || itRuta == ruta->end()) {
        return false;
    }

    ++itRuta;
    
    if (itRuta == ruta->end()) {
        return false; 
    }

    return true;
}