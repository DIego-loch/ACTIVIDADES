#ifndef ARBOLB_H
#define ARBOLB_H

#include "NodoB.h"
#include <string>
#include <fstream>

class ArbolB {
private:
    NodoB* raiz;

    void dividirHijo(NodoB* padre, int i);
    void insertarNoLleno(NodoB* nodo, Producto prod);
    Producto* buscar(NodoB* nodo, int codigo);
    void destruir(NodoB* nodo);
    void recorridoInOrden(NodoB* nodo, std::ofstream& out, int limite, int& cont);

public:
    ArbolB();
    ~ArbolB();

    void insertar(Producto prod);
    Producto* buscar(int codigo);
    bool cargarCSV(const std::string& ruta);
    void verProductos(int limite = 30);
    void generarReporte(const std::string& rutaArchivo);
    void mostrarEstructura();
};

#endif
