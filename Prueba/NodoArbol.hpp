#ifndef NODOARBOL_HPP
#define NODOARBOL_HPP

#include <iostream>
#include "Paciente.hpp"
using namespace std;

class NodoArbol
{
public:
    NodoArbol(Paciente* v, NodoArbol* izq = nullptr, NodoArbol* der = nullptr);
    ~NodoArbol();

private:
    Paciente* valor;  
    NodoArbol* izq;   
    NodoArbol* der;   

    friend class Arbol;
};

typedef NodoArbol* pnodoAbb;

#endif 