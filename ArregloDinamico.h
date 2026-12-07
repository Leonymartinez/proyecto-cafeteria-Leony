#pragma once
#include "Producto.h"
using namespace std;

// Arreglo dinamico de productos, implementado desde cero.
// Cuando se llena, reserva un bloque del doble de tamano y copia los datos.
class ArregloDinamico {
private:
    Producto* datos;
    int tamano;       // productos guardados
    int capacidad;    // espacios reservados

    void redimensionar() {
        int nuevaCapacidad = capacidad * 2;
        Producto* nuevo = new Producto[nuevaCapacidad];
        for (int i = 0; i < tamano; i++) {
            nuevo[i] = datos[i];
        }
        delete[] datos;
        datos = nuevo;
        capacidad = nuevaCapacidad;
    }

public:
    ArregloDinamico() : tamano(0), capacidad(4) {
        datos = new Producto[capacidad];
    }

    ~ArregloDinamico() {
        delete[] datos;
    }

    void agregar(const Producto& p) {
        if (tamano == capacidad) {
            redimensionar();
        }
        datos[tamano] = p;
        tamano++;
    }

    int getTamano() const { return tamano; }
    bool estaVacio() const { return tamano == 0; }

    // Devuelve una referencia para poder leer o intercambiar elementos al ordenar.
    Producto& obtener(int indice) { return datos[indice]; }
    const Producto& obtener(int indice) const { return datos[indice]; }

    bool existeCodigo(int codigo) const {
        for (int i = 0; i < tamano; i++) {
            if (datos[i].codigo == codigo) {
                return true;
            }
        }
        return false;
    }

    void mostrar() const {
        if (estaVacio()) {
            cout << "No hay productos registrados." << endl;
            return;
        }
        Producto::mostrarEncabezado();
        for (int i = 0; i < tamano; i++) {
            datos[i].mostrar();
        }
    }
};
