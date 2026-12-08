#include "Arbol.hpp"

Arbol::Arbol()
{
    raiz = nullptr;
    ficticio = new Paciente();
    ficticio->setHabitacion(200);
}

Arbol::~Arbol()
{
    vaciar();
    delete ficticio;
}


void Arbol::insertar(Paciente* p)
{
    if(!raiz)
        raiz = new NodoArbol(ficticio);
    raiz = insertar(raiz, p);
}

pnodoAbb Arbol::insertar(pnodoAbb nodo, Paciente* p)
{
    if(!nodo)
        return new NodoArbol(p);
    if(p->getHabitacion() < nodo->valor->getHabitacion())
        nodo->izq = insertar(nodo->izq, p);
    else
        nodo->der = insertar(nodo->der, p);
    return nodo;
}


bool Arbol::eliminar(int habitacion)
{
    if(!raiz || habitacion == ficticio->getHabitacion())
        return false; 
    bool eliminado = false;
    raiz = eliminar(raiz, habitacion, eliminado);
    return eliminado;
}

pnodoAbb Arbol::eliminar(pnodoAbb nodo, int habitacion, bool& eliminado)
{
    if(!nodo)
        return nullptr; 

    if(habitacion < nodo->valor->getHabitacion()) {
        nodo->izq = eliminar(nodo->izq, habitacion, eliminado);
        return nodo;
    }
    if(habitacion > nodo->valor->getHabitacion()) {
        nodo->der = eliminar(nodo->der, habitacion, eliminado);
        return nodo;
    }

    if(!nodo->izq || !nodo->der) {
        pnodoAbb hijo = nodo->izq ? nodo->izq : nodo->der;
        delete nodo;
        eliminado = true;
        return hijo;
    }

    pnodoAbb pred = nodo->izq;
    while(pred->der)
        pred = pred->der;
    nodo->valor = pred->valor;
    nodo->izq = eliminar(nodo->izq, pred->valor->getHabitacion(), eliminado);
    return nodo;
}


void Arbol::vaciar()
{
    vaciar(raiz);
    raiz = nullptr;
}

void Arbol::vaciar(pnodoAbb nodo)
{
    if(!nodo)
        return;
    vaciar(nodo->izq);
    vaciar(nodo->der);
    delete nodo; 
}

bool Arbol::esVacio() { return raiz == nullptr; }

int Arbol::contarNodos()
{
    if(!raiz)
        return 0;
    return contarNodos(raiz) - 1; 
}

int Arbol::contarNodos(pnodoAbb nodo)
{
    if(!nodo)
        return 0;
    return 1 + contarNodos(nodo->izq) + contarNodos(nodo->der);
}

