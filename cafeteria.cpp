

#include <iostream>
#include <string>
#include "ArregloDinamico.h"
#include "ArbolBST.h"
#include "Cola.h"
#include "ListaEnlazada.h"
#include "Pila.h"
#include "Algoritmos.h"
#include "Utilidades.h"
using namespace std;

// se agrupa todas las estructuras del sistema 
struct Sistema {
    ArregloDinamico productos;
    ArbolBST arbol;
    Cola pendientes;
    ListaEnlazada procesados;
    Pila historial;
    int siguientePedido = 101;
};

//  Funciones de apoyo 

void titulo(const string& texto) {
    cout << "\n=== " << texto << " ===" << endl;
}

// Guarda el producto en el arreglo y en el arbol, y lo anota en el historial.
void registrarProducto(Sistema& s, const Producto& p) {
    s.productos.agregar(p);
    s.arbol.insertar(p);
    s.historial.apilar("Producto #" + to_string(p.codigo) + " agregado");
}

// Busca un pedido primero en la cola de pendientes y luego en la lista de procesados.
Pedido* buscarPedido(Sistema& s, int numero) {
    Pedido* pedido = s.pendientes.buscar(numero);
    if (pedido == nullptr) {
        pedido = s.procesados.buscar(numero);
    }
    return pedido;
}

// Gestion de productos 

void agregarProducto(Sistema& s) {
    titulo("Agregar producto");
    int codigo = leerEntero("Codigo: ", 1, 99999);
    if (s.productos.existeCodigo(codigo)) {
        cout << "Ya existe un producto con ese codigo." << endl;
        return;
    }
    string nombre = leerTexto("Nombre: ");
    string categoria = leerTexto("Categoria: ");
    int precio = leerEntero("Precio en colones: ", 1, 1000000);
    int disponible = leerEntero("Disponible? (1 = Si, 2 = No): ", 1, 2);

    registrarProducto(s, Producto(codigo, nombre, categoria, precio, disponible == 1));
    cout << "Producto registrado correctamente." << endl;
}

void cargarProductosEjemplo(Sistema& s) {
    Producto ejemplos[] = {
        Producto(30, "Latte",           "Bebida",    2000, true),
        Producto(10, "Cafe americano",  "Bebida",    1500, true),
        Producto(50, "Sandwich",        "Comida",    2500, true),
        Producto(20, "Cappuccino",      "Bebida",    1800, true),
        Producto(40, "Te",              "Bebida",    1200, true),
        Producto(70, "Reposteria",      "Postre",    1500, false),
        Producto(60, "Refresco",        "Bebida",    1000, true),
        Producto(80, "Batido",          "Bebida",    2200, true)
    };
    int agregados = 0;
    for (int i = 0; i < 8; i++) {
        if (!s.productos.existeCodigo(ejemplos[i].codigo)) {
            registrarProducto(s, ejemplos[i]);
            agregados++;
        }
    }
    cout << agregados << " productos de ejemplo cargados." << endl;
}

void consultarProducto(Sistema& s) {
    titulo("Consultar producto");
    int codigo = leerEntero("Codigo del producto: ", 1, 99999);
    Producto* producto = s.arbol.buscar(codigo);
    if (producto == nullptr) {
        cout << "No existe un producto con ese codigo." << endl;
        return;
    }
    Producto::mostrarEncabezado();
    producto->mostrar();
}

void ordenarYMostrar(Sistema& s) {
    titulo("Ordenar productos");
    if (s.productos.estaVacio()) {
        cout << "No hay productos registrados." << endl;
        return;
    }
    cout << "1. Por codigo\n2. Por nombre\n3. Por precio" << endl;
    int criterio = leerEntero("Criterio: ", 1, 3);
    ordenarProductos(s.productos, criterio);
    s.productos.mostrar();
}

void buscarProducto(Sistema& s) {
    titulo("Buscar producto");
    if (s.productos.estaVacio()) {
        cout << "No hay productos registrados." << endl;
        return;
    }
    cout << "1. Busqueda secuencial (por nombre)\n2. Busqueda binaria (por codigo)" << endl;
    int opcion = leerEntero("Opcion: ", 1, 2);

    int posicion;
    if (opcion == 1) {
        string nombre = leerTexto("Nombre del producto: ");
        posicion = buscarPorNombre(s.productos, nombre);
    }
    else {
        int codigo = leerEntero("Codigo del producto: ", 1, 99999);
        ordenarProductos(s.productos, POR_CODIGO);   // la busqueda binaria exige orden
        posicion = buscarPorCodigoBinaria(s.productos, codigo);
    }

    if (posicion == -1) {
        cout << "Producto no encontrado." << endl;
    }
    else {
        cout << "Encontrado en la posicion " << posicion << " del arreglo:" << endl;
        Producto::mostrarEncabezado();
        s.productos.obtener(posicion).mostrar();
    }
}

void menuProductos(Sistema& s) {
    int opcion;
    do {
        titulo("Gestion de productos");
        cout << "1. Agregar producto\n"
            << "2. Mostrar productos\n"
            << "3. Consultar producto por codigo\n"
            << "4. Ordenar y mostrar productos\n"
            << "5. Buscar producto\n"
            << "6. Cargar productos de ejemplo\n"
            << "0. Volver" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 0, 6);

        switch (opcion) {
        case 1: agregarProducto(s); break;
        case 2: titulo("Productos"); s.productos.mostrar(); break;
        case 3: consultarProducto(s); break;
        case 4: ordenarYMostrar(s); break;
        case 5: buscarProducto(s); break;
        case 6: cargarProductosEjemplo(s); break;
        }
    } while (opcion != 0);
}

// ---------- Pedidos ----------

void registrarPedido(Sistema& s) {
    titulo("Registrar pedido");
    if (s.productos.estaVacio()) {
        cout << "Primero debe registrar productos en el menu." << endl;
        return;
    }
    s.productos.mostrar();

    string cliente = leerTexto("\nNombre del cliente: ");
    int codigo = leerEntero("Codigo del producto: ", 1, 99999);
    Producto* producto = s.arbol.buscar(codigo);
    if (producto == nullptr) {
        cout << "No existe un producto con ese codigo." << endl;
        return;
    }
    if (!producto->disponible) {
        cout << "El producto no esta disponible." << endl;
        return;
    }
    int cantidad = leerEntero("Cantidad: ", 1, 100);

    Pedido pedido(s.siguientePedido, cliente, producto->nombre, cantidad, producto->precio);
    s.siguientePedido++;
    s.pendientes.encolar(pedido);
    s.historial.apilar("Pedido #" + to_string(pedido.numero) + " registrado");

    cout << "\nPedido registrado y enviado a la cola:" << endl;
    cout << cantidad << " x " << producto->nombre << " a " << colones(producto->precio)
        << " = " << colones(pedido.total) << endl;
    cout << "Numero de pedido: #" << pedido.numero << endl;
}

void verPendientes(Sistema& s) {
    titulo("Pedidos pendientes");
    s.pendientes.mostrar();
    if (!s.pendientes.estaVacia()) {
        cout << "\nSiguiente por atender: pedido #" << s.pendientes.verFrente().numero
            << " (" << s.pendientes.verFrente().cliente << ")" << endl;
    }
}

void procesarPedido(Sistema& s) {
    titulo("Procesar pedido");
    if (s.pendientes.estaVacia()) {
        cout << "No hay pedidos pendientes por atender." << endl;
        return;
    }
    Pedido pedido = s.pendientes.verFrente();
    cout << "Atendiendo el siguiente pedido de la cola:" << endl;
    Pedido::mostrarEncabezado();
    pedido.mostrar();

    pedido = s.pendientes.desencolar();
    pedido.estado = "Entregado";
    s.procesados.agregar(pedido);
    s.historial.apilar("Pedido #" + to_string(pedido.numero) + " entregado");

    cout << "\nEl pedido #" << pedido.numero << " fue entregado y retirado de la cola." << endl;
    if (s.pendientes.estaVacia()) {
        cout << "Ya no quedan pedidos pendientes." << endl;
    }
    else {
        cout << "Pedidos pendientes: " << s.pendientes.getCantidad()
            << ". Siguiente: #" << s.pendientes.verFrente().numero << endl;
    }
}

void cancelarPedido(Sistema& s) {
    titulo("Cancelar pedido pendiente");
    if (s.pendientes.estaVacia()) {
        cout << "No hay pedidos pendientes." << endl;
        return;
    }
    s.pendientes.mostrar();
    int numero = leerEntero("\nNumero de pedido a cancelar: ", 1, 999999);

    Pedido pedido;
    if (s.pendientes.retirar(numero, pedido)) {
        pedido.estado = "Cancelado";
        s.procesados.agregar(pedido);
        s.historial.apilar("Pedido #" + to_string(numero) + " cancelado");
        cout << "Pedido #" << numero << " cancelado." << endl;
    }
    else {
        cout << "No hay un pedido pendiente con ese numero." << endl;
    }
}

void eliminarPedidoProcesado(Sistema& s) {
    titulo("Eliminar pedido procesado");
    if (s.procesados.estaVacia()) {
        cout << "No hay pedidos procesados." << endl;
        return;
    }
    s.procesados.mostrar();
    int numero = leerEntero("\nNumero de pedido a eliminar: ", 1, 999999);

    if (s.procesados.eliminar(numero)) {
        s.historial.apilar("Pedido #" + to_string(numero) + " eliminado de procesados");
        cout << "Pedido #" << numero << " eliminado." << endl;
    }
    else {
        cout << "No hay un pedido procesado con ese numero." << endl;
    }
}

void menuConsultas(Sistema& s) {
    int opcion;
    do {
        titulo("Consultar pedidos");
        cout << "1. Mostrar todos los pedidos\n"
            << "2. Buscar pedido por numero\n"
            << "3. Consultar estado de un pedido\n"
            << "4. Mostrar pedidos procesados\n"
            << "5. Mostrar pedidos pendientes\n"
            << "0. Volver" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 0, 5);

        switch (opcion) {
        case 1:
            titulo("Pendientes");
            s.pendientes.mostrar();
            titulo("Procesados");
            s.procesados.mostrar();
            break;
        case 2:
        case 3: {
            int numero = leerEntero("Numero de pedido: ", 1, 999999);
            Pedido* pedido = buscarPedido(s, numero);
            if (pedido == nullptr) {
                cout << "No existe un pedido con ese numero." << endl;
            }
            else if (opcion == 2) {
                Pedido::mostrarEncabezado();
                pedido->mostrar();
            }
            else {
                cout << "El pedido #" << numero << " esta: " << pedido->estado << endl;
            }
            break;
        }
        case 4: titulo("Procesados"); s.procesados.mostrar(); break;
        case 5: titulo("Pendientes"); s.pendientes.mostrar(); break;
        }
    } while (opcion != 0);
}

// ---------- Historial y arbol ----------

void verHistorial(Sistema& s) {
    titulo("Historial de operaciones (la mas reciente primero)");
    s.historial.mostrar();
}

void menuArbol(Sistema& s) {
    int opcion;
    do {
        titulo("Arbol de productos");
        cout << "1. Recorrido inorden (por codigo, de menor a mayor)\n"
            << "2. Recorrido preorden\n"
            << "3. Recorrido postorden\n"
            << "4. Buscar producto en el arbol\n"
            << "0. Volver" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 0, 4);

        if (opcion >= 1 && opcion <= 3 && s.arbol.estaVacio()) {
            cout << "El arbol esta vacio." << endl;
            continue;
        }
        switch (opcion) {
        case 1: s.arbol.mostrarInorden(); break;
        case 2: s.arbol.mostrarPreorden(); break;
        case 3: s.arbol.mostrarPostorden(); break;
        case 4: consultarProducto(s); break;
        }
    } while (opcion != 0);
}

// ---------- Programa principal ----------

int main() {
    Sistema sistema;
    int opcion;

    do {
        cout << "\n-------------------------------------" << endl;
        cout << "     SISTEMA DE GESTION DE CAFETERIA" << endl;
        cout << "-------------------------------------" << endl;
        cout << "1. Gestion de productos\n"
            << "2. Registrar pedido\n"
            << "3. Ver pedidos pendientes\n"
            << "4. Procesar pedido\n"
            << "5. Consultar pedidos\n"
            << "6. Cancelar pedido pendiente\n"
            << "7. Eliminar pedido procesado\n"
            << "8. Historial de operaciones\n"
            << "9. Arbol de productos\n"
            << "0. Salir" << endl;
        opcion = leerEntero("Seleccione una opcion: ", 0, 9);

        switch (opcion) {
        case 1: menuProductos(sistema); break;
        case 2: registrarPedido(sistema); break;
        case 3: verPendientes(sistema); break;
        case 4: procesarPedido(sistema); break;
        case 5: menuConsultas(sistema); break;
        case 6: cancelarPedido(sistema); break;
        case 7: eliminarPedidoProcesado(sistema); break;
        case 8: verHistorial(sistema); break;
        case 9: menuArbol(sistema); break;
        case 0: cout << "Hasta pronto." << endl; break;
        }
    } while (opcion != 0);

    return 0;
}
