#include "BST.h"
#include <iostream>
#include <cstdlib>
#include <cctype>

ArbolBinarioDeBusquedaPeliculas::ArbolBinarioDeBusquedaPeliculas() {
    raiz = nullptr;
}

bool ArbolBinarioDeBusquedaPeliculas::estaVacio() {
    return raiz == nullptr;
}

void ArbolBinarioDeBusquedaPeliculas::insertar(const Pelicula& pelicula) {
    if (estaVacio()) {
        raiz = new NodoArbolPeliculas(pelicula);
    } else {
        raiz = insertarNodo(raiz, pelicula);
    }
}

NodoArbolPeliculas* ArbolBinarioDeBusquedaPeliculas::insertarNodo(NodoArbolPeliculas* nodo, const Pelicula& pelicula) {
    if (nodo == nullptr) {
        return new NodoArbolPeliculas(pelicula);
    }

    if (numeroCodigo(pelicula.getCodigo()) == numeroCodigo(nodo->getPelicula().getCodigo())) {
        return nodo;
    }
    else if (numeroCodigo(pelicula.getCodigo()) < numeroCodigo(nodo->getPelicula().getCodigo())) {
        nodo->setIzq(insertarNodo(nodo->getIzq(), pelicula));
    }
    else {
        nodo->setDer(insertarNodo(nodo->getDer(), pelicula));
    }

    return nodo;
}

int ArbolBinarioDeBusquedaPeliculas::numeroCodigo(const std::string& codigo) const {
    std::string digitos;
    for (char c : codigo) {
        if (std::isdigit(c)) {
            digitos += c;
        }
    }
    return digitos.empty() ? 0 : std::atoi(digitos.c_str());
}

std::string ArbolBinarioDeBusquedaPeliculas::quitarComillas(const std::string& campo) {
    std::string resultado = campo;
    if (resultado.size() >= 2 && resultado.front() == '"' && resultado.back() == '"') {
        resultado = resultado.substr(1, resultado.size() - 2);
    }
    return resultado;
}

void ArbolBinarioDeBusquedaPeliculas::cargarCSV(const std::string& ruta) {
    std::ifstream archivo(ruta);
    if (!archivo.is_open()) {
        std::cout << "No se pudo abrir el archivo '" << ruta << "'." << std::endl;
        return;
    }

    std::string linea;
    bool encabezado = true;
    int insertados = 0;

    while (getline(archivo, linea)) {
        if (linea.empty()) {
            continue;
        }

        if (encabezado) {
            encabezado = false;
            continue;
        }

        size_t inicio = 0;
        ArregloDinamico<std::string> campos;
        for (size_t i = 0; i <= linea.size(); ++i) {
            if (i == linea.size() || linea[i] == ',') {
                campos.agregar(quitarComillas(linea.substr(inicio, i - inicio)));
                inicio = i + 1;
            }
        }

        if (campos.size() >= 2) {
            std::string codigo = campos[0];
            std::string nombre = campos[1];
            insertar(Pelicula(codigo, nombre));
            insertados++;
        }
    }

    archivo.close();
    std::cout << "Se cargaron " << insertados << " peliculas desde '" << ruta << "'." << std::endl;
}

void ArbolBinarioDeBusquedaPeliculas::generarDotAux(NodoArbolPeliculas* nodo, std::ofstream& archivo) {
    if (nodo != nullptr) {
        std::string nombreNodo = "\"" + nodo->getPelicula().getNombre() + "\\n(" + nodo->getPelicula().getCodigo() + ")\"";

        // Declarar el nodo explicitamente con su etiqueta
        archivo << nombreNodo << " [label=" << nombreNodo << "];\n";

        if (nodo->getIzq() != nullptr) {
            std::string nombreIzq = "\"" + nodo->getIzq()->getPelicula().getNombre() + "\\n(" + nodo->getIzq()->getPelicula().getCodigo() + ")\"";
            archivo << nombreNodo << " -> " << nombreIzq << ";\n";
        }
        if (nodo->getDer() != nullptr) {
            std::string nombreDer = "\"" + nodo->getDer()->getPelicula().getNombre() + "\\n(" + nodo->getDer()->getPelicula().getCodigo() + ")\"";
            archivo << nombreNodo << " -> " << nombreDer << ";\n";
        }

        generarDotAux(nodo->getIzq(), archivo);
        generarDotAux(nodo->getDer(), archivo);
    }
}

void ArbolBinarioDeBusquedaPeliculas::generarDot() {
    if (raiz == nullptr) {
        std::cout << "El arbol esta vacio. Cargue peliculas (opcion 3) antes de graficar." << std::endl;
        return;
    }

    // Borrar archivos anteriores para evitar bloqueos al sobrescribir en VS Code
    system("rm -f arbol_peliculas.dot arbol_peliculas.png");

    std::ofstream archivo("arbol_peliculas.dot");
    archivo << "digraph ArbolBinarioDeBusquedaPeliculas {\n";
    archivo << "bgcolor=lightblue;\n";
    archivo << "Node [shape=square, style=filled, fillcolor=beige, color=black, penwidth=2];\n";
    archivo << "edge [splines=polyline, arrowhead=curve];\n";

    generarDotAux(raiz, archivo);
    archivo << "}\n";
    archivo.close();

    int resultado = system("dot -Tpng arbol_peliculas.dot -o arbol_peliculas.png");
    if (resultado != 0) {
        std::cout << "Error al generar el PNG. Verifica que Graphviz (dot) este instalado." << std::endl;
    } else {
        std::cout << "Archivo arbol_peliculas.png generado correctamente." << std::endl;
        #ifdef _WIN32
            system("start arbol_peliculas.png");
        #else
            system("xdg-open arbol_peliculas.png > /dev/null 2>&1 &");
        #endif
    }
}

// ================== BUSQUEDA ==================
NodoArbolPeliculas* ArbolBinarioDeBusquedaPeliculas::buscar(const std::string& codigo) {
    return buscarAux(raiz, codigo);
}

NodoArbolPeliculas* ArbolBinarioDeBusquedaPeliculas::buscarAux(NodoArbolPeliculas* nodo, const std::string& codigo) {
    if (nodo == nullptr) {
        return nullptr;
    }

    int buscado = numeroCodigo(codigo);
    int actual = numeroCodigo(nodo->getPelicula().getCodigo());

    if (buscado == actual) {
        return nodo;
    }
    else if (buscado < actual) {
        return buscarAux(nodo->getIzq(), codigo);
    }
    else {
        return buscarAux(nodo->getDer(), codigo);
    }
}
// ==============================================

ArbolBinarioDeBusquedaPeliculas::~ArbolBinarioDeBusquedaPeliculas() {
    eliminarNodos(raiz);
}

void ArbolBinarioDeBusquedaPeliculas::eliminarNodos(NodoArbolPeliculas* nodo) {
    if (nodo != nullptr) {
        eliminarNodos(nodo->getIzq());
        eliminarNodos(nodo->getDer());
        delete nodo;
    }
}