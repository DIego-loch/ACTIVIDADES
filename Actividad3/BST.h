#ifndef BST_H
#define BST_H

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <cctype>
#include "NodoPeliculas.h"
#include "Peliculas.h"

using namespace std;

template <typename T>
class ArregloDinamico {
private:
    T* datos;
    int capacidad;
    int cantidad;

public:
    ArregloDinamico() : datos(nullptr), capacidad(0), cantidad(0) {}

    ~ArregloDinamico() {
        delete[] datos;
    }

    ArregloDinamico(const ArregloDinamico& otro) : datos(nullptr), capacidad(0), cantidad(0) {
        copiar(otro);
    }

    ArregloDinamico& operator=(const ArregloDinamico& otro) {
        if (this != &otro) {
            delete[] datos;
            datos = nullptr;
            capacidad = 0;
            cantidad = 0;
            copiar(otro);
        }
        return *this;
    }

    void agregar(const T& valor) {
        if (cantidad == capacidad) {
            int nuevaCapacidad = capacidad == 0 ? 4 : capacidad * 2;
            T* nuevo = new T[nuevaCapacidad];
            for (int i = 0; i < cantidad; i++) {
                nuevo[i] = datos[i];
            }
            delete[] datos;
            datos = nuevo;
            capacidad = nuevaCapacidad;
        }
        datos[cantidad] = valor;
        cantidad++;
    }

    T& operator[](int posicion) {
        return datos[posicion];
    }

    const T& operator[](int posicion) const {
        return datos[posicion];
    }

    int size() const {
        return cantidad;
    }

    bool empty() const {
        return cantidad == 0;
    }

private:
    void copiar(const ArregloDinamico& otro) {
        cantidad = otro.cantidad;
        capacidad = otro.cantidad;
        datos = capacidad > 0 ? new T[capacidad] : nullptr;
        for (int i = 0; i < cantidad; i++) {
            datos[i] = otro.datos[i];
        }
    }
};

class ArbolBinarioDeBusquedaPeliculas {
private:
    NodoArbolPeliculas* raiz;

    NodoArbolPeliculas* insertarNodo(NodoArbolPeliculas* nodo, const Pelicula& pelicula);
    void generarDotAux(NodoArbolPeliculas* nodo, std::ofstream& archivo);
    void eliminarNodos(NodoArbolPeliculas* nodo);
    std::string quitarComillas(const std::string& campo);
    int numeroCodigo(const std::string& codigo) const;

    NodoArbolPeliculas* buscarAux(NodoArbolPeliculas* nodo, const std::string& codigo);

public:
    ArbolBinarioDeBusquedaPeliculas();
    bool estaVacio();
    void insertar(const Pelicula& pelicula);
    void cargarCSV(const std::string& ruta);
    void generarDot();
    NodoArbolPeliculas* buscar(const std::string& codigo);
    ~ArbolBinarioDeBusquedaPeliculas();
};

#endif // BST_H