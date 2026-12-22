#ifndef NODOB_H
#define NODOB_H

#include <vector>
#include <string>

const int ORDEN = 5; // Árbol B de orden 5 (máx 4 claves por nodo)

struct Producto {
    int codigo;
    std::string nombre;
    std::string categoria;
};

struct NodoB {
    std::vector<Producto> claves;
    std::vector<NodoB*> hijos;
    bool esHoja;

    NodoB(bool hoja = true) : esHoja(hoja) {
        claves.reserve(ORDEN - 1);
        hijos.reserve(ORDEN);
    }
};

#endif
