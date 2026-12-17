#include <iostream>
#include <string>
#include "BST.h"
#include "Peliculas.h"

int main() {
    ArbolBinarioDeBusquedaPeliculas arbol;
    int opcion;

    do {
        std::cout << std::endl;
        std::cout << "========== M E N U ===========" << std::endl;
        std::cout << "1. Insertar pelicula" << std::endl;
        std::cout << "2. Graficar arbol" << std::endl;
        std::cout << "3. Cargar CSV con peliculas" << std::endl;
        std::cout << "4. Buscar pelicula por codigo" << std::endl;
        std::cout << "0. Salir" << std::endl;
        std::cout << "Ingrese una opcion: ";
        std::cin >> opcion;
        std::cin.ignore();

        switch (opcion) {
        case 1: {
            std::string codigo, nombre;
            std::cout << "Ingrese el codigo de la pelicula: ";
            std::getline(std::cin, codigo);
            std::cout << "Ingrese el nombre de la pelicula: ";
            std::getline(std::cin, nombre);
            arbol.insertar(Pelicula(codigo, nombre));
            std::cout << "Pelicula insertada correctamente." << std::endl;
            break;
        }
        case 2:
            arbol.generarDot();
            std::cout << "Arbol graficado correctamente." << std::endl;
            break;
        case 3: {
            std::string ruta;
            std::cout << "Ingrese la ruta del archivo CSV: ";
            std::getline(std::cin, ruta);
            arbol.cargarCSV(ruta);
            break;
        }
        case 4: {
            std::string codigo;
            std::cout << "Ingrese el codigo a buscar: ";
            std::getline(std::cin, codigo);

            NodoArbolPeliculas* encontrado = arbol.buscar(codigo);
            if (encontrado != nullptr) {
                std::cout << "Pelicula ENCONTRADA:" << std::endl;
                std::cout << encontrado->getPelicula() << std::endl;
            } else {
                std::cout << "Pelicula NO encontrada." << std::endl;
            }
            break;
        }
        case 0:
            std::cout << "Saliendo del programa..." << std::endl;
            break;
        default:
            std::cout << "Opcion no valida." << std::endl;
            break;
        }
    } while (opcion != 0);

    return 0;
}