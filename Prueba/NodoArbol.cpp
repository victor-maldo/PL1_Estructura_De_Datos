#include "NodoArbol.hpp"

NodoArbol::NodoArbol(Paciente* v, NodoArbol* izq, NodoArbol* der)
{
    this->valor = v;
    this->izq = izq;
    this->der = der;
}

NodoArbol::~NodoArbol() {}