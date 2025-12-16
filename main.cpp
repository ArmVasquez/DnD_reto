#include <iostream>
#include "Catalogo.h"
#include "Calabozo.h"

using namespace std;

int main() {
    unsigned int inicio, fin;
    Catalogo miCatalogo;
    Calabozo miCalabozo;

    if (!miCatalogo.cargarCSV("monsters.csv")) {
        std::cout << "No se pudo crear el catálogo" << std::endl;
        return 0;
    }

    std::cout << "Creando Calabozo ..." << std::endl;

    if(!miCalabozo.generarCalabozo("dungeon.txt")) {
        cout << "No se pudo crear el Dungeon" << endl;
        return 0;
    }

    for(unsigned int c = 0; c < miCalabozo.getSize(); c ++) {
        Monstruo *pMonster = nullptr, copiaMonstruo;

        pMonster = miCatalogo.obtenerMonstruoAleatorio();
        if(!pMonster) {
            cout << "No se pudo obtener un monstruo del catalogo" << endl;
            return 0;
        }

        copiaMonstruo = *pMonster;
        if(!miCalabozo.generarCuarto(c, copiaMonstruo)) {
            cout << "No se pudo insertar cuarto con monstruo al calabozo" << endl;
            return 0;
        }
    }

    miCalabozo.mostrarCalabozo();

    cout << "Elije una ruta:\n";
    do {
        cout << "Dame el cuarto inicial: ";
        cin >> inicio;
        cout << "Dame el cuarto final: ";
        cin >> fin;
    } while (fin > miCalabozo.getSize() || inicio == fin);

     if(!miCalabozo.trazaRuta(inicio, fin)) {
        cout << "No existe ruta de " << inicio << " a " << fin << "\n";
        return 0;
    }

    do {
        Cuartos *actual = nullptr;

        actual = miCalabozo.cuartoActualRuta();
        if(actual) {
            cout << "Entrando a " << *actual << "\n";
        }
    } while (miCalabozo.avanzaRuta());

    return 0;
}

