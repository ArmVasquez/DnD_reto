#include "Catalogo.h"
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <iostream>

Catalogo::Catalogo(){
    srand(time(nullptr));
}

Catalogo::~Catalogo() {

}

bool Catalogo::cargarCSV(std::string archivo) {
    std::ifstream monsters;

    monsters.open(archivo, std::ios::in);
    if (monsters.is_open()==false) {
        std::cout << "No se pudo abrir el archivo: " << archivo << "\n";
        return false;
    }

    std::string tmpCols;

    if(!getline(monsters,tmpCols)){
        std::cout << "El archivo no tiene header \n";
        monsters.close();
        return false;
    }

    std::cout << "Cargando archivo de monstruos..." << std::endl;

    std::string linea;
    while (getline(monsters, linea)) {
        std::stringstream ss(linea);

        std::string name, type, size, align, tmp_ac, tmp_hp, tmp_cr;
        int ac, hp;
        double cr;

        if (getline(ss, name, ',') &&
            getline(ss, tmp_cr, ',') &&
            getline(ss, type, ',') &&
            getline(ss, size, ',') &&
            getline(ss, tmp_ac, ',') &&
            getline(ss, tmp_hp, ',') &&
            getline(ss, align, ',')) {
                
            ac = std::stoi(tmp_ac);
            hp = std::stoi(tmp_hp);
            cr = std::stod(tmp_cr);

            Monstruo m(name, type, size, align, ac, hp, cr);
            if (!arbol.inserta(m)) {
                return false;
            }
        }
    }

    monsters.close();
    std::cout << "Carga completada.\n";
    return true;
}

Monstruo* Catalogo::obtenerMonstruoAleatorio() {
    int total = 0;
    contarNodos(arbol.getRaiz(), total);

    if (total == 0) return nullptr;

    int elegido = rand() % total + 1;
    int contador = 0;
    Monstruo *resultado = nullptr;
    buscarPorNumero(arbol.getRaiz(), contador, elegido, resultado);

    return resultado;
}


void Catalogo::contarNodos(ArbolBinario<Monstruo>::Nodo* nodo, int& cont) {
    if (!nodo) return;

    contarNodos(nodo->left, cont);
    cont++;
    contarNodos(nodo->right, cont);
}

void Catalogo::buscarPorNumero(ArbolBinario<Monstruo>::Nodo* nodo, int& cont, int elegido, Monstruo*& resultado) {
    if (!nodo || resultado) return;

    buscarPorNumero(nodo->left, cont, elegido, resultado);

    cont++;
    if (cont == elegido) {
        resultado = &nodo->data;
        return;
    }

    buscarPorNumero(nodo->right, cont, elegido, resultado);
}
