#pragma once
#include <iostream>
#include "Monstruo.h"

//Usare catálogo como  clase amiga para poder hacer uso de Nodo para el conteo de nodos
class Catalogo;

template <typename T>
class ArbolBinario {
private:
    class Nodo {
    public:
        T data;
        Nodo* left;
        Nodo* right;

        Nodo(T nData);
    };

    Nodo *root;

public:
    friend class Catalogo;

    ArbolBinario();
    ~ArbolBinario();
    T* buscaElenento(T nData);
    bool inserta(T nData);
    Nodo* BorrarArbolRecursivo(Nodo* actual);
    Nodo* getRaiz();
    bool borrarArbol();

};


#include "ArbolBinario.tpp"