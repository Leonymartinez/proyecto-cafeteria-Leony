#pragma once
#include "ArregloDinamico.h"
using namespace std;

// Criterios de ordenamiento
const int POR_CODIGO = 1;
const int POR_NOMBRE = 2;
const int POR_PRECIO = 3;

// Indica si el producto 'a' debe ir despues del producto 'b' segun el criterio.
bool debeIrDespues(const Producto& a, const Producto& b, int criterio) {
    if (criterio == POR_CODIGO) {
        return a.codigo > b.codigo;
    }
    if (criterio == POR_NOMBRE) {
        return aMinusculas(a.nombre) > aMinusculas(b.nombre);
    }
    return a.precio > b.precio;
}

// Ordenamiento por insercion (Insertion Sort):
// toma cada producto y lo coloca en su lugar dentro de la parte ya ordenada.
void ordenarProductos(ArregloDinamico& arreglo, int criterio) {
    for (int i = 1; i < arreglo.getTamano(); i++) {
        Producto actual = arreglo.obtener(i);
        int j = i - 1;
        while (j >= 0 && debeIrDespues(arreglo.obtener(j), actual, criterio)) {
            arreglo.obtener(j + 1) = arreglo.obtener(j);
            j--;
        }
        arreglo.obtener(j + 1) = actual;
    }
}

// Busqueda secuencial por nombre: revisa uno por uno. Devuelve el indice o -1.
int buscarPorNombre(const ArregloDinamico& arreglo, const string& nombre) {
    string buscado = aMinusculas(nombre);
    for (int i = 0; i < arreglo.getTamano(); i++) {
        if (aMinusculas(arreglo.obtener(i).nombre) == buscado) {
            return i;
        }
    }
    return -1;
}

// Busqueda binaria por codigo: el arreglo DEBE estar ordenado por codigo.
// Devuelve el indice o -1.
int buscarPorCodigoBinaria(const ArregloDinamico& arreglo, int codigo) {
    int inicio = 0;
    int fin = arreglo.getTamano() - 1;
    while (inicio <= fin) {
        int medio = (inicio + fin) / 2;
        if (arreglo.obtener(medio).codigo == codigo) {
            return medio;
        }
        if (arreglo.obtener(medio).codigo < codigo) {
            inicio = medio + 1;
        } else {
            fin = medio - 1;
        }
    }
    return -1;
}
