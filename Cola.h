#pragma once
#include "Pedido.h"
using namespace std;

struct NodoCola {
    Pedido dato;
    NodoCola* siguiente;

    NodoCola(const Pedido& pedido) : dato(pedido), siguiente(nullptr) {}
};

// Cola (FIFO) de pedidos pendientes: el primero en llegar es el primero en atenderse.
class Cola {
private:
    NodoCola* frente;   // proximo pedido a atender
    NodoCola* fin;      // ultimo pedido que llego
    int cantidad;

public:
    Cola() : frente(nullptr), fin(nullptr), cantidad(0) {}

    ~Cola() {
        while (!estaVacia()) {
            desencolar();
        }
    }

    bool estaVacia() const { return frente == nullptr; }
    int getCantidad() const { return cantidad; }

    // Agrega un pedido al final de la cola.
    void encolar(const Pedido& pedido) {
        NodoCola* nuevo = new NodoCola(pedido);
        if (estaVacia()) {
            frente = nuevo;
        } else {
            fin->siguiente = nuevo;
        }
        fin = nuevo;
        cantidad++;
    }

    // Retira y devuelve el pedido del frente. La cola no debe estar vacia.
    Pedido desencolar() {
        NodoCola* temporal = frente;
        Pedido pedido = temporal->dato;
        frente = frente->siguiente;
        if (frente == nullptr) {
            fin = nullptr;
        }
        delete temporal;
        cantidad--;
        return pedido;
    }

    // Devuelve el siguiente pedido por atender, sin retirarlo. La cola no debe estar vacia.
    Pedido& verFrente() { return frente->dato; }

    // Busca un pedido por numero. Devuelve nullptr si no esta.
    Pedido* buscar(int numero) {
        NodoCola* actual = frente;
        while (actual != nullptr) {
            if (actual->dato.numero == numero) {
                return &actual->dato;
            }
            actual = actual->siguiente;
        }
        return nullptr;
    }

    // Saca de la cola un pedido que esta en cualquier posicion (para cancelarlo).
    bool retirar(int numero, Pedido& retirado) {
        NodoCola* actual = frente;
        NodoCola* anterior = nullptr;
        while (actual != nullptr && actual->dato.numero != numero) {
            anterior = actual;
            actual = actual->siguiente;
        }
        if (actual == nullptr) {
            return false;
        }
        retirado = actual->dato;
        if (anterior == nullptr) {
            frente = actual->siguiente;
        } else {
            anterior->siguiente = actual->siguiente;
        }
        if (actual == fin) {
            fin = anterior;
        }
        delete actual;
        cantidad--;
        return true;
    }

    void mostrar() const {
        if (estaVacia()) {
            cout << "No hay pedidos pendientes." << endl;
            return;
        }
        Pedido::mostrarEncabezado();
        NodoCola* actual = frente;
        while (actual != nullptr) {
            actual->dato.mostrar();
            actual = actual->siguiente;
        }
    }
};
