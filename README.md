# Sistema de Gestión de Pedidos de una Cafetería


## Descripción

Este proyecto consiste en una aplicación de consola desarrollada en C++ utilizando Visual Studio. Su objetivo es gestionar las operaciones básicas de una cafetería, como el registro y consulta de productos, la administración de pedidos pendientes y procesados, y el historial de operaciones.

El proyecto fue desarrollado para aplicar los conocimientos del curso de **Organización de Archivos y Estructuras de Datos**, mediante la implementación manual de diferentes estructuras de datos y algoritmos.

## Funcionalidades principales

- Registrar y consultar productos.
- Ordenar productos por código, nombre y precio.
- Buscar productos mediante búsqueda secuencial y binaria.
- Registrar pedidos de clientes.
- Consultar los pedidos pendientes.
- Procesar y cancelar pedidos.
- Consultar los pedidos procesados.
- Mantener un historial de operaciones.
- Organizar los productos mediante un árbol binario de búsqueda.
- Validar los datos ingresados por el usuario.

## Estructuras de datos implementadas

Las estructuras se desarrollaron mediante clases propias, sin utilizar las clases equivalentes de la biblioteca estándar de C++.

| Estructura | Uso dentro del sistema |
|---|---|
| Arreglo dinámico | Almacenar y administrar los productos. |
| Cola | Mantener los pedidos pendientes en orden de llegada. |
| Lista enlazada | Conservar los pedidos procesados. |
| Pila | Registrar el historial de operaciones. |
| Árbol binario de búsqueda | Organizar y buscar productos por código. |

## Algoritmos utilizados

- **Ordenamiento por inserción:** permite organizar los productos por diferentes criterios.
- **Búsqueda secuencial:** permite localizar productos mediante su nombre.
- **Búsqueda binaria:** permite localizar productos por código cuando el arreglo está ordenado.

## Organización de los archivos

| Archivo | Descripción |
|---|---|
| `cafeteria.cpp` | Contiene el programa principal y las funciones que integran el sistema. |
| `Producto.h` | Define la información de los productos. |
| `Pedido.h` | Define la información de los pedidos. |
| `ArregloDinamico.h` | Implementa el arreglo dinámico. |
| `Cola.h` | Implementa la cola de pedidos. |
| `ListaEnlazada.h` | Implementa la lista enlazada. |
| `Pila.h` | Implementa la pila de operaciones. |
| `ArbolBST.h` | Implementa el árbol binario de búsqueda. |
| `Algoritmos.h` | Contiene los algoritmos de ordenamiento y búsqueda. |
| `Utilidades.h` | Contiene funciones auxiliares y validaciones de entrada. |

## Tecnologías utilizadas

- Lenguaje de programación: C++.
- Entorno de desarrollo: Microsoft Visual Studio.
- Control de versiones: Git.
- Repositorio: GitHub.

## Ejecución del proyecto

1. Descargar o clonar este repositorio.
2. Abrir el archivo `ProyectoCafeteriaLeony.sln` con Visual Studio.
3. Esperar a que el proyecto cargue correctamente.
4. Compilar la solución.
5. Ejecutar la aplicación desde Visual Studio.

## Almacenamiento de información

El sistema administra la información en memoria durante su ejecución. No utiliza una base de datos ni almacenamiento permanente en archivos, por lo que los registros se pierden al cerrar la aplicación.

## Propósito académico

Este proyecto permite poner en práctica los conceptos de estructuras de datos, algoritmos, programación orientada a objetos, administración de memoria dinámica y organización del código en C++.

**Autor:** Leony Hidalgo Martinez

**Curso:** ISB-08 Organización de Archivos y Estructuras de Datos

**Institución:** Universidad Internacional San Isidro Labrador (UISIL)
