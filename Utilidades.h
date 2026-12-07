#pragma once
#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
using namespace std;

// ---------- Lectura de datos con validacion ----------

// Pide un entero y repite la pregunta hasta que este entre minimo y maximo.
int leerEntero(const string& mensaje, int minimo, int maximo) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor && valor >= minimo && valor <= maximo) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valor;
        }
        if (cin.eof()) {
            exit(0);   // no hay mas entrada: se evita un ciclo infinito
        }
        cout << "Entrada invalida. Ingrese un numero entre "
             << minimo << " y " << maximo << "." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Pide un texto y no permite dejarlo vacio.
string leerTexto(const string& mensaje) {
    string texto;
    while (true) {
        cout << mensaje;
        getline(cin, texto);
        if (cin.eof()) {
            exit(0);
        }
        if (!texto.empty()) {
            return texto;
        }
        cout << "El texto no puede estar vacio." << endl;
    }
}

// ---------- Utilidades de texto ----------

// Devuelve una copia del texto en minusculas (para comparar sin importar mayusculas).
string aMinusculas(string texto) {
    for (int i = 0; i < (int)texto.length(); i++) {
        texto[i] = tolower(texto[i]);
    }
    return texto;
}

// Da formato a un monto en colones, por ejemplo "C1800".
string colones(int monto) {
    return "C" + to_string(monto);
}
