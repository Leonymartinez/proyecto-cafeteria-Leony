#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "Utilidades.h"
using namespace std;

// Producto del menu de la cafeteria.
struct Producto {
    int codigo;
    string nombre;
    string categoria;
    int precio;          // en colones
    bool disponible;

    Producto() : codigo(0), precio(0), disponible(true) {}

    Producto(int codigo, string nombre, string categoria, int precio, bool disponible)
        : codigo(codigo), nombre(nombre), categoria(categoria),
          precio(precio), disponible(disponible) {}

    static void mostrarEncabezado() {
        cout << left << setw(8) << "Codigo"
             << setw(22) << "Nombre"
             << setw(15) << "Categoria"
             << setw(10) << "Precio"
             << "Estado" << endl;
        cout << string(62, '-') << endl;
    }

    void mostrar() const {
        cout << left << setw(8) << codigo
             << setw(22) << nombre
             << setw(15) << categoria
             << setw(10) << colones(precio)
             << (disponible ? "Disponible" : "Agotado") << endl;
    }
};
