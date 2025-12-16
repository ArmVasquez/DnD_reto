#pragma once
#include <iostream>
#include "Monstruo.h"

class Cuartos {
public:
    Cuartos();
    Cuartos(unsigned int idCuarto, Monstruo& m);
    ~Cuartos();

    int getId();
    void setId(int idCuarto);
    Monstruo& getMonstruo();
    void setMonstruo(Monstruo& m);
    void mostrar();

    friend std::ostream& operator<<(std::ostream& os, const Cuartos& room){
        os << "Cuarto con: " << room.monstruo;
        return os;
    }

private:
    int id;
    Monstruo monstruo;
};