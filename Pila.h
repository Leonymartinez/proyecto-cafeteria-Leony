#pragma once
#include <iostream>
#include <string>
using namespace std;

struct NodoPila {
    string dato;
    NodoPila* siguiente;

    NodoPila(const string& texto) : dato(texto), siguiente(nullptr) {}
};

// Pila (LIFO) para el historial: la ultima operacion registrada se muestra primero.
class Pila {
private:
    NodoPila* tope;

public:
    Pila() : tope(nullptr) {}

    ~Pila() {
        while (!estaVacia()) {
            desapilar();
        }
    }

    bool estaVacia() const { return tope == nullptr; }

    void apilar(const string& operacion) {
        NodoPila* nuevo = new NodoPila(operacion);
        nuevo->siguiente = tope;
        tope = nuevo;
    }

    // Quita el elemento del tope. La pila no debe estar vacia.
    void desapilar() {
        NodoPila* temporal = tope;
        tope = tope->siguiente;
        delete temporal;
    }

    // Muestra desde el tope (lo mas reciente) hasta el fondo, sin modificar la pila.
    void mostrar() const {
        if (estaVacia()) {
            cout << "No hay operaciones registradas." << endl;
            return;
        }
        int numero = 1;
        NodoPila* actual = tope;
        while (actual != nullptr) {
            cout << numero << ". " << actual->dato << endl;
            actual = actual->siguiente;
            numero++;
        }
    }
};
