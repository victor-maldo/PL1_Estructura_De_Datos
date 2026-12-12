#ifndef CONTROLADOR_HPP
#define CONTROLADOR_HPP

#include "Pila.hpp"
#include "Cola.hpp"
#include "Lista.hpp"
#include "Arbol.hpp"

class Controlador
{
public:
	Controlador();
	~Controlador();
	
	
	int pacientesEnPila();
	int pacientesEnSalaA();
	int pacientesEnSalaB();
	int pacientesEnSalaC();
	int pacientesEnSalaD();
	int pacientesEnListaApendicitis();
	int pacientesEnListaHernias();
	void genera12Pacientes();
	void muestraPacientes();
	void borraPacientesPila();
	void encolarPacientes();
	void muestraPacientesSalasAyB();
	void muestraPacientesSalasCyD();
	void borraPacientesColas();
	void enlistarPacientes();
	void muestraPacientesApendicitis();
	void muestraPacientesHernias();
	void buscarPacientes();
	int pacientesEnArbol();
	void crearYDibujarArbol();       // Opción M
	void muestraApendicitisArbol();  // Opción N
	void muestraHerniasArbol();      // Opción O
	void muestraArbolInorden();      // Opción P
	void buscarExtremosArbol();      // Opción Q
	void contarImparesArbol();       // Opción R
	void muestraHojasArbol();        // Opción T
	void eliminarPacienteArbol();    // Opción U
	
	
	void reiniciar();
	
private:
	Pila pilaPacientes;
	Cola salaA;
	Cola salaB;
	Cola salaC;
	Cola salaD;
	
	Lista quirofanoApendicitis;
	Lista quirofanoHernias;
	
	int contadorIdApendicitis;
	int contadorIdHernias;
	int contadorHabApendicitis;
	int contadorHabHernias;
	
	bool idUsado[100];      
	bool habUsada[300];     
	
	Arbol arbolPacientes;
};

#endif
