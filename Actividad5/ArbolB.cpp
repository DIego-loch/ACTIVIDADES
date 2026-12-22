#include "ArbolB.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <functional>

ArbolB::ArbolB() {
    raiz = new NodoB(true);
}

ArbolB::~ArbolB() {
    destruir(raiz);
}

void ArbolB::destruir(NodoB* nodo) {
    if (!nodo) return;
    if (!nodo->esHoja) {
        for (NodoB* hijo : nodo->hijos)
            destruir(hijo);
    }
    delete nodo;
}

void ArbolB::dividirHijo(NodoB* padre, int i) {
    NodoB* y = padre->hijos[i];
    NodoB* z = new NodoB(y->esHoja);

    int mitad = (ORDEN - 1) / 2; // 2 para orden 5
    Producto claveMedia = y->claves[mitad];

    for (int j = mitad + 1; j < (int)y->claves.size(); j++)
        z->claves.push_back(y->claves[j]);

    if (!y->esHoja) {
        for (int j = mitad + 1; j <= (int)y->claves.size(); j++)
            z->hijos.push_back(y->hijos[j]);
    }

    y->claves.resize(mitad);
    if (!y->esHoja) y->hijos.resize(mitad + 1);

    padre->claves.insert(padre->claves.begin() + i, claveMedia);
    padre->hijos.insert(padre->hijos.begin() + i + 1, z);
}

void ArbolB::insertarNoLleno(NodoB* nodo, Producto prod) {
    int i = (int)nodo->claves.size() - 1;

    if (nodo->esHoja) {
        nodo->claves.push_back(prod);
        while (i >= 0 && nodo->claves[i].codigo > prod.codigo) {
            nodo->claves[i + 1] = nodo->claves[i];
            i--;
        }
        nodo->claves[i + 1] = prod;
    } else {
        while (i >= 0 && nodo->claves[i].codigo > prod.codigo)
            i--;
        i++;

        if ((int)nodo->hijos[i]->claves.size() == ORDEN - 1) {
            dividirHijo(nodo, i);
            if (nodo->claves[i].codigo < prod.codigo)
                i++;
        }
        insertarNoLleno(nodo->hijos[i], prod);
    }
}

void ArbolB::insertar(Producto prod) {
    if ((int)raiz->claves.size() == ORDEN - 1) {
        NodoB* nuevaRaiz = new NodoB(false);
        nuevaRaiz->hijos.push_back(raiz);
        dividirHijo(nuevaRaiz, 0);
        raiz = nuevaRaiz;
    }
    insertarNoLleno(raiz, prod);
}

Producto* ArbolB::buscar(NodoB* nodo, int codigo) {
    int i = 0;
    while (i < (int)nodo->claves.size() && codigo > nodo->claves[i].codigo)
        i++;

    if (i < (int)nodo->claves.size() && nodo->claves[i].codigo == codigo)
        return &nodo->claves[i];

    if (nodo->esHoja)
        return nullptr;

    return buscar(nodo->hijos[i], codigo);
}

Producto* ArbolB::buscar(int codigo) {
    return buscar(raiz, codigo);
}

bool ArbolB::cargarCSV(const std::string& ruta) {
    std::ifstream archivo(ruta);
    if (!archivo.is_open()) {
        std::cout << "Error: No se pudo abrir el archivo '" << ruta << "'.\n";
        return false;
    }

    std::string linea;
    int contador = 0;

    while (std::getline(archivo, linea)) {
        if (linea.empty()) continue;
        std::stringstream ss(linea);
        std::string codStr, nombre, categoria;

        if (std::getline(ss, codStr, ',') &&
            std::getline(ss, nombre, ',') &&
            std::getline(ss, categoria, ',')) {
            try {
                Producto p;
                p.codigo = std::stoi(codStr);
                p.nombre = nombre;
                p.categoria = categoria;
                insertar(p);
                contador++;
            } catch (...) {
                continue;
            }
        }
    }
    archivo.close();
    std::cout << "Se cargaron " << contador << " productos desde '" << ruta << "'.\n";
    return true;
}

void ArbolB::recorridoInOrden(NodoB* nodo, std::ofstream& out, int limite, int& cont) {
    if (!nodo || cont >= limite) return;

    for (int i = 0; i < (int)nodo->claves.size(); i++) {
        if (!nodo->esHoja)
            recorridoInOrden(nodo->hijos[i], out, limite, cont);

        if (cont < limite) {
            out << "Codigo: " << nodo->claves[i].codigo
                << ", Nombre: " << nodo->claves[i].nombre
                << ", Categoria: " << nodo->claves[i].categoria << "\n";
            cont++;
        }
    }
    if (!nodo->esHoja)
        recorridoInOrden(nodo->hijos[nodo->claves.size()], out, limite, cont);
}

void ArbolB::verProductos(int limite) {
    int cont = 0;
    std::ofstream dummy; // no usado
    std::cout << "\n--- Mostrando productos (InOrden) ---\n";
    // Recorrido directo a consola
    std::function<void(NodoB*)> inOrdenConsola = [&](NodoB* nodo) {
        if (!nodo || cont >= limite) return;
        for (int i = 0; i < (int)nodo->claves.size(); i++) {
            if (!nodo->esHoja) inOrdenConsola(nodo->hijos[i]);
            if (cont < limite) {
                std::cout << "Codigo: " << nodo->claves[i].codigo
                          << ", Nombre: " << nodo->claves[i].nombre
                          << ", Categoria: " << nodo->claves[i].categoria << "\n";
                cont++;
            }
        }
        if (!nodo->esHoja) inOrdenConsola(nodo->hijos[nodo->claves.size()]);
    };
    inOrdenConsola(raiz);
    if (cont == 0) std::cout << "El arbol esta vacio.\n";
}

void ArbolB::generarReporte(const std::string& rutaArchivo) {
    std::ofstream out(rutaArchivo);
    if (!out.is_open()) {
        std::cout << "No se pudo crear el reporte.\n";
        return;
    }
    int cont = 0;
    out << "=== REPORTE DE PRODUCTOS (ARBOL B ORDEN 5) ===\n";
    recorridoInOrden(raiz, out, 500000, cont);
    out.close();
    std::cout << "Reporte generado en '" << rutaArchivo << "' con " << cont << " registros.\n";
}

void ArbolB::mostrarEstructura() {
    std::function<void(NodoB*, int)> imprimir = [&](NodoB* nodo, int nivel) {
        if (!nodo) return;
        for (int i = (int)nodo->claves.size(); i > 0; i--) {
            if (!nodo->esHoja) imprimir(nodo->hijos[i], nivel + 1);
            std::cout << "Nivel " << nivel << " | Codigo: " << nodo->claves[i-1].codigo
                      << " | " << nodo->claves[i-1].nombre << "\n";
        }
        if (!nodo->esHoja) imprimir(nodo->hijos[0], nivel + 1);
    };
    imprimir(raiz, 0);
}
