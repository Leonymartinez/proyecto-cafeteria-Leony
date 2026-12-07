#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include "Utilidades.h"
using namespace std;

// Pedido de un cliente (un producto con su cantidad).
struct Pedido {
    int numero;
    string cliente;
    string producto;
    int cantidad;
    int precioUnitario;
    int total;
    string estado;       // Pendiente, Entregado o Cancelado

    Pedido() : numero(0), cantidad(0), precioUnitario(0), total(0), estado("Pendiente") {}

    // El total se calcula automaticamente: cantidad x precio unitario.
    Pedido(int numero, string cliente, string producto, int cantidad, int precioUnitario)
        : numero(numero), cliente(cliente), producto(producto), cantidad(cantidad),
          precioUnitario(precioUnitario), total(cantidad * precioUnitario),
          estado("Pendiente") {}

    static void mostrarEncabezado() {
        cout << left << setw(9) << "Pedido"
             << setw(16) << "Cliente"
             << setw(20) << "Producto"
             << setw(7) << "Cant."
             << setw(10) << "P. Unit."
             << setw(10) << "Total"
             << "Estado" << endl;
        cout << string(82, '-') << endl;
    }

    void mostrar() const {
        cout << left << setw(9) << ("#" + to_string(numero))
             << setw(16) << cliente
             << setw(20) << producto
             << setw(7) << cantidad
             << setw(10) << colones(precioUnitario)
             << setw(10) << colones(total)
             << estado << endl;
    }
};
