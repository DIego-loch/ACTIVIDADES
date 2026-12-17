#ifndef NODOPELICULAS_H
#define NODOPELICULAS_H

#include "Peliculas.h"

// NodoArbolPeliculas es la caja que guarda cada pelicula dentro del arbol
// Cada nodo apunta a su hijo izquierdo cuando el codigo es menor y a su hijo derecho cuando es mayor
class NodoArbolPeliculas {
private:
    Pelicula pelicula;
    NodoArbolPeliculas* izq;
    NodoArbolPeliculas* der;

public:
    NodoArbolPeliculas(const Pelicula& pelicula)
        : pelicula(pelicula), izq(nullptr), der(nullptr) {}

    //Metodos get y set
    Pelicula getPelicula() const { return pelicula; }
    NodoArbolPeliculas* getIzq() const { return izq; }
    NodoArbolPeliculas* getDer() const { return der; }

    void setPelicula(const Pelicula& pelicula) { this->pelicula = pelicula; }
    void setIzq(NodoArbolPeliculas* izq) { this->izq = izq; }
    void setDer(NodoArbolPeliculas* der) { this->der = der; }

};

#endif // NODOPELICULAS_H
