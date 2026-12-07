#pragma once
#include "Producto.h"
using namespace std;

struct NodoArbol {
    Producto dato;
    NodoArbol* izquierdo;
    NodoArbol* derecho;

    NodoArbol(const Producto& producto)
        : dato(producto), izquierdo(nullptr), derecho(nullptr) {}
};

// Arbol binario de busqueda ordenado por codigo de producto:
// los codigos menores van a la izquierda y los mayores a la derecha.
class ArbolBST {
private:
    NodoArbol* raiz;

    NodoArbol* insertar(NodoArbol* nodo, const Producto& producto) {
        if (nodo == nullptr) {
            return new NodoArbol(producto);
        }
        if (producto.codigo < nodo->dato.codigo) {
            nodo->izquierdo = insertar(nodo->izquierdo, producto);
        } else if (producto.codigo > nodo->dato.codigo) {
            nodo->derecho = insertar(nodo->derecho, producto);
        }
        return nodo;
    }

    Producto* buscar(NodoArbol* nodo, int codigo) {
        if (nodo == nullptr) {
            return nullptr;
        }
        if (codigo == nodo->dato.codigo) {
            return &nodo->dato;
        }
        if (codigo < nodo->dato.codigo) {
            return buscar(nodo->izquierdo, codigo);
        }
        return buscar(nodo->derecho, codigo);
    }

    // Izquierdo - raiz - derecho (muestra los codigos de menor a mayor)
    void inorden(const NodoArbol* nodo) const {
        if (nodo == nullptr) return;
        inorden(nodo->izquierdo);
        nodo->dato.mostrar();
        inorden(nodo->derecho);
    }

    // Raiz - izquierdo - derecho
    void preorden(const NodoArbol* nodo) const {
        if (nodo == nullptr) return;
        nodo->dato.mostrar();
        preorden(nodo->izquierdo);
        preorden(nodo->derecho);
    }

    // Izquierdo - derecho - raiz
    void postorden(const NodoArbol* nodo) const {
        if (nodo == nullptr) return;
        postorden(nodo->izquierdo);
        postorden(nodo->derecho);
        nodo->dato.mostrar();
    }

    void liberar(NodoArbol* nodo) {
        if (nodo == nullptr) return;
        liberar(nodo->izquierdo);
        liberar(nodo->derecho);
        delete nodo;
    }

public:
    ArbolBST() : raiz(nullptr) {}

    ~ArbolBST() { liberar(raiz); }

    bool estaVacio() const { return raiz == nullptr; }

    void insertar(const Producto& producto) { raiz = insertar(raiz, producto); }

    // Devuelve un puntero al producto o nullptr si no existe.
    Producto* buscar(int codigo) { return buscar(raiz, codigo); }

    void mostrarInorden() const {
        Producto::mostrarEncabezado();
        inorden(raiz);
    }

    void mostrarPreorden() const {
        Producto::mostrarEncabezado();
        preorden(raiz);
    }

    void mostrarPostorden() const {
        Producto::mostrarEncabezado();
        postorden(raiz);
    }
};
