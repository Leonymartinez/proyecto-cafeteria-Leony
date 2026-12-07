#pragma once
#include "Pedido.h"
using namespace std;

struct NodoLista {
    Pedido dato;
    NodoLista* siguiente;

    NodoLista(const Pedido& pedido) : dato(pedido), siguiente(nullptr) {}
};

// Lista enlazada simple con los pedidos ya atendidos (entregados o cancelados).
class ListaEnlazada {
private:
    NodoLista* cabeza;
    int cantidad;

public:
    ListaEnlazada() : cabeza(nullptr), cantidad(0) {}

    ~ListaEnlazada() {
        while (cabeza != nullptr) {
            NodoLista* temporal = cabeza;
            cabeza = cabeza->siguiente;
            delete temporal;
        }
    }

    bool estaVacia() const { return cabeza == nullptr; }

    // Agrega el pedido al final de la lista.
    void agregar(const Pedido& pedido) {
        NodoLista* nuevo = new NodoLista(pedido);
        if (cabeza == nullptr) {
            cabeza = nuevo;
        } else {
            NodoLista* actual = cabeza;
            while (actual->siguiente != nullptr) {
                actual = actual->siguiente;
            }
            actual->siguiente = nuevo;
        }
        cantidad++;
    }

    // Devuelve un puntero al pedido o nullptr si no existe.
    Pedido* buscar(int numero) {
        NodoLista* actual = cabeza;
        while (actual != nullptr) {
            if (actual->dato.numero == numero) {
                return &actual->dato;
            }
            actual = actual->siguiente;
        }
        return nullptr;
    }

    // Elimina un pedido cambiando los enlaces de los nodos vecinos.
    bool eliminar(int numero) {
        NodoLista* actual = cabeza;
        NodoLista* anterior = nullptr;
        while (actual != nullptr && actual->dato.numero != numero) {
            anterior = actual;
            actual = actual->siguiente;
        }
        if (actual == nullptr) {
            return false;
        }
        if (anterior == nullptr) {
            cabeza = actual->siguiente;          // se elimina el primero
        } else {
            anterior->siguiente = actual->siguiente;
        }
        delete actual;
        cantidad--;
        return true;
    }

    void mostrar() const {
        if (estaVacia()) {
            cout << "No hay pedidos procesados." << endl;
            return;
        }
        Pedido::mostrarEncabezado();
        NodoLista* actual = cabeza;
        while (actual != nullptr) {
            actual->dato.mostrar();
            actual = actual->siguiente;
        }
    }
};
