#ifndef ARBOL_HPP
#define ARBOL_HPP

#include "NodoArbol.hpp"

#include <string>
#include <vector>
#include <algorithm>
using namespace std;

class Arbol
{
public:
    Arbol();
    ~Arbol();

    void insertar(Paciente* p);
    bool eliminar(int habitacion); // Opción U. Devuelve false si no existe o es la ficticia
    void vaciar();                 
    bool esVacio();
    int contarNodos();             

    void dibujar();                // Opción M
    void mostrarApendicitis();     // Opción N: inorden solo del subárbol izquierdo
    void mostrarHernias();         // Opción O: inorden solo del subárbol derecho
    void mostrarInorden();         // Opción P: inorden completo (sin el ficticio)

    // Opción Q (devuelven nullptr si no hay pacientes de ese tipo)
    Paciente* menorApendicitis();
    Paciente* mayorApendicitis();
    Paciente* menorHernias();
    Paciente* mayorHernias();

    int contarImpares();           // Opción R
    void mostrarHojas();           // Opción T

private:
    pnodoAbb raiz;
    Paciente* ficticio;

    pnodoAbb insertarRec(pnodoAbb nodo, Paciente* p);
    pnodoAbb eliminarRec(pnodoAbb nodo, int habitacion, bool& eliminado);
    void vaciarRec(pnodoAbb nodo);
    int contarNodosRec(pnodoAbb nodo);
    void inordenRec(pnodoAbb nodo);
    Paciente* menor(pnodoAbb nodo);
    Paciente* mayor(pnodoAbb nodo);
    int contarImparesRec(pnodoAbb nodo);
    void mostrarHojasRec(pnodoAbb nodo);
    int altura(pnodoAbb nodo);
    void dibujarNodo(vector<string>& output, vector<string>& linkAbove, pnodoAbb nodo, int nivel, int minPos,
                     char linkChar);
};

#endif 