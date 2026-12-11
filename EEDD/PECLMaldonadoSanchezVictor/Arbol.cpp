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
	if(!p || p->getHabitacion() == ficticio->getHabitacion()){
		return;
	}
    if(!raiz)
        raiz = new NodoArbol(ficticio);
    raiz = insertarRec(raiz, p);
}

pnodoAbb Arbol::insertarRec(pnodoAbb nodo, Paciente* p)
{
    if(!nodo)
        return new NodoArbol(p);
    if(p->getHabitacion() < nodo->valor->getHabitacion())
        nodo->izq = insertarRec(nodo->izq, p);
    else
        nodo->der = insertarRec(nodo->der, p);
    return nodo;
}


bool Arbol::eliminar(int habitacion)
{
    if(!raiz || habitacion == ficticio->getHabitacion())
        return false; 
    bool eliminado = false;
    raiz = eliminarRec(raiz, habitacion, eliminado);
    return eliminado;
}

pnodoAbb Arbol::eliminarRec(pnodoAbb nodo, int habitacion, bool& eliminado)
{
    if(!nodo)
        return nullptr; 

    if(habitacion < nodo->valor->getHabitacion()) {
        nodo->izq = eliminarRec(nodo->izq, habitacion, eliminado);
        return nodo;
    }
    if(habitacion > nodo->valor->getHabitacion()) {
        nodo->der = eliminarRec(nodo->der, habitacion, eliminado);
        return nodo;
    }
	
	//Caso 0 o 1 hijo
    if(!nodo->izq || !nodo->der) {
        pnodoAbb hijo = nodo->izq ? nodo->izq : nodo->der;
		delete nodo->valor;
        delete nodo;
        eliminado = true;
        return hijo;
    }

	//Caso 2 hijos: buscamos el mayor del subárbol izquierdo para ponerlo en su lugar.
    pnodoAbb padrePred = nodo;
	pnodoAbb pred = nodo->izq;
    while(pred->der){
		padrePred = pred;
        pred = pred->der;
	}
	if (padrePred != nodo){
		padrePred->der = pred->izq;
		pred->izq = nodo->izq;
	}
	pred->der = nodo->der;
	
	delete nodo->valor;
	delete nodo;
	eliminado = true;
	
    return pred;
}


void Arbol::vaciar()
{
    vaciarRec(raiz);
    raiz = nullptr;
}

void Arbol::vaciarRec(pnodoAbb nodo)
{
	if (!nodo){
		return;
	}
    vaciarRec(nodo->izq);
	vaciarRec(nodo->der);
	if(nodo->valor != ficticio){
		delete nodo->valor;
	}
    delete nodo;
}

bool Arbol::esVacio() { 
	return !raiz || (!raiz->izq && !raiz->der); 
}

int Arbol::contarNodos()
{
    if(!raiz)
        return 0;
    return contarNodosRec(raiz) - 1; 
}

int Arbol::contarNodosRec(pnodoAbb nodo)
{
    if(!nodo)
        return 0;
    return 1 + contarNodosRec(nodo->izq) + contarNodosRec(nodo->der);
}

int Arbol::altura(pnodoAbb nodo){
	if (!nodo){
		return 0;
	}
	return 1 + max(altura(nodo->izq),altura(nodo->der));
}

void Arbol::dibujarNodo(vector<string>& output, vector<string>& linkAbove, pnodoAbb nodo, int nivel, int p, char linkChar){
	if(!nodo)
        return;

    int h = output.size();
    string SP = " ";

    if(p < 0) {
        string extra(-p, ' ');
        for(string& s : output)
            if(!s.empty())
                s = extra + s;
        for(string& s : linkAbove)
            if(!s.empty())
                s = extra + s;
    }
    if(nivel < h - 1)
        p = max(p, (int)output[nivel + 1].size());
    if(nivel > 0)
        p = max(p, (int)output[nivel - 1].size());
    p = max(p, (int)output[nivel].size());

    if(nodo->izq) {
        int numeroHabitacion = nodo->izq->valor->getHabitacion();
        string izqdato = SP + to_string(numeroHabitacion) + SP;
        dibujarNodo(output, linkAbove, nodo->izq, nivel + 1, p - (int)izqdato.size(), 'L');
        p = max(p, (int)output[nivel + 1].size());
    }

    int space = p - (int)output[nivel].size();
    if(space > 0)
        output[nivel] += string(space, ' ');

    int numeroHabitacion = nodo->valor->getHabitacion();
    string nododato = SP + to_string(numeroHabitacion) + SP;
    output[nivel] += nododato;

    space = p + (int)SP.size() - (int)linkAbove[nivel].size();
    if(space > 0)
        linkAbove[nivel] += string(space, ' ');
    linkAbove[nivel] += linkChar;

    if(nodo->der)
        dibujarNodo(output, linkAbove, nodo->der, nivel + 1, output[nivel].size(), 'R');
}

void Arbol::dibujar(){
	if(esVacio()) {
        cout << "\nEl arbol esta vacio.\n\n";
        return;
    }

    int h = altura(raiz);
    vector<string> output(h), linkAbove(h);
    dibujarNodo(output, linkAbove, raiz, 0, 5, ' ');

    for(int i = 1; i < h; i++) {
        for(int j = 0; j < (int)linkAbove[i].size(); j++) {
            if(linkAbove[i][j] != ' ') {
                int size = output[i - 1].size();
                if(size < j + 1)
                    output[i - 1] += string(j + 1 - size, ' ');
                int jj = j;
                if(linkAbove[i][j] == 'L') {
                    while(output[i - 1][jj] == ' ')
                        jj++;
                    for(int k = j + 1; k < jj - 1; k++)
                        output[i - 1][k] = '_';
                } else if(linkAbove[i][j] == 'R') {
                    while(output[i - 1][jj] == ' ')
                        jj--;
                    for(int k = j - 1; k > jj + 1; k--)
                        output[i - 1][k] = '_';
                }
                linkAbove[i][j] = '|';
            }
        }
    }

    cout << '\n' << '\n';
    for(int i = 0; i < h; i++) {
        if(i)
            cout << linkAbove[i] << '\n';
        cout << output[i] << '\n';
    }
    cout << '\n' << '\n';
}

void Arbol::inordenRec(pnodoAbb nodo){
	if(!nodo){
		return;
	}
	inordenRec(nodo->izq);
	nodo->valor->mostrar();
	inordenRec(nodo->der);
}
void Arbol::mostrarApendicitis(){
	if(!raiz || !raiz->izq){
		cout << "No hay pacientes de apendicitis en el arbol.\n";
		return;
	}
	inordenRec(raiz->izq);
}
void Arbol::mostrarHernias(){
	if(!raiz || !raiz->der){
		cout << "No hay pacientes de hernias en el arbol.\n";
		return;
	}
	inordenRec(raiz->der);
}
void Arbol::mostrarInorden(){
	if(esVacio()){
		cout << "El arbol esta vacio.\n";
		return;
	}
	inordenRec(raiz->izq);
	inordenRec(raiz->der);
}
Paciente* Arbol::menor(pnodoAbb nodo){
	if(!nodo){
		return nullptr;
	}
	if(!nodo->izq){
		return nodo->valor;
	}
	return menor(nodo->izq);
	
}
Paciente* Arbol::mayor(pnodoAbb nodo){
	if(!nodo){
		return nullptr;
	}
	if(!nodo->der){
		return nodo->valor;
	}
	return mayor(nodo->der);
}

Paciente* Arbol::menorApendicitis(){
	if(!raiz){
		return nullptr;
	}
	return menor(raiz->izq);
}
Paciente* Arbol::mayorApendicitis(){
	if(!raiz){
		return nullptr;
	}
	return mayor(raiz->izq);
}

Paciente* Arbol::menorHernias(){
	if(!raiz){
		return nullptr;
	}
	return menor(raiz->der);
}

Paciente* Arbol::mayorHernias(){
	if(!raiz){
		return nullptr;
	}
	return mayor(raiz->der);
}

int Arbol::contarImpares(){
	if(!raiz){
        return 0;
	}
    return contarImparesRec(raiz); 
}

int Arbol::contarImparesRec(pnodoAbb nodo){
	 if(!nodo){
		 return 0;
	 }
	if (nodo->valor->getHabitacion() % 2 != 0){
		return 1 + contarImparesRec(nodo->izq) + contarImparesRec(nodo->der);
	}else{
		return contarImparesRec(nodo->izq) + contarImparesRec(nodo->der);
	}
}

void Arbol::mostrarHojas(){
	if(esVacio()){
		cout << "El arbol esta vacio.\n";
		return;
	}
	mostrarHojasRec(raiz->izq);
	mostrarHojasRec(raiz->der);
}
void Arbol::mostrarHojasRec(pnodoAbb nodo){
	if (!nodo){
		return;
	}
	if(!nodo->izq && !nodo->der){
		nodo->valor->mostrar();
		return;
	}
	mostrarHojasRec(nodo->izq);
	mostrarHojasRec(nodo->der);
}