#include <iostream>
#include "Cuartos.h"

Cuartos::Cuartos(){
    id = -1;
}

Cuartos::Cuartos(unsigned int idCuarto, Monstruo& m){
    id = idCuarto;
    monstruo = m;
}

Cuartos::~Cuartos(){

}

int Cuartos::getId(){
    return id;
}

void Cuartos::setId(int idCuarto) {
    id = idCuarto;
}

Monstruo& Cuartos::getMonstruo(){
    return monstruo;
}

void Cuartos::setMonstruo(Monstruo& m) {
    monstruo = m;
}

void Cuartos::mostrar(){
        std::cout << "El cuarto " << id << " tiene: " ;
        std::cout << monstruo << "\n";
}
