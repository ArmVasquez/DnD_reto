#pragma once
#include <iostream>
#include <string>
#include "ArbolBinario.h"

class Catalogo {
public:
    Catalogo();
    ~Catalogo();

    bool cargarCSV(std::string archivo);
    Monstruo* obtenerMonstruoAleatorio();

private:
    ArbolBinario<Monstruo> arbol;

    void contarNodos(ArbolBinario<Monstruo>::Nodo* nodo, int& cont);
    void buscarPorNumero(ArbolBinario<Monstruo>::Nodo* nodo, int& cont, int elegido, Monstruo*& resultado);
};