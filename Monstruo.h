#pragma once
#include <iostream>
#include <string>

class Monstruo {
public:
    Monstruo();
    Monstruo(std::string nam, std::string typ, std::string siz, std::string al, int a, int h, double c);

    std::string getName();
    std::string getType();
    std::string getSize();
    std::string getAlign();
    int getAC();
    int getHP();
    double getCR();

    void setName(std::string newName);
    void setType(std::string newType);
    void setSize(std::string newSize);
    void setAlign(std::string newAlign);
    void setAC(int newAc);
    void setHP(int newHP);
    void setCR(double newCR);


    void mostrarInformacion();

    bool operator<(Monstruo& otro){
        return name < otro.name;
    }

    bool operator==(Monstruo& otro) {
        return name == otro.name;
    }

    friend std::ostream& operator<<(std::ostream& os, const Monstruo& m) {
        os << m.name << " ac: " << m.ac << " hp: " << m.hp;
        return os;
    }


private:
    std::string name;
    std::string type;
    std::string size;
    std::string align;
    int ac;
    int hp;
    double cr;
};