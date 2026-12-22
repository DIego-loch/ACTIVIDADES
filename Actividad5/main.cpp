#include "ArbolB.h"
#include <iostream>
#include <chrono>
#include <iomanip>
#include <fstream>

void mostrarMenu() {
    std::cout << "\n========== M E N U ==========\n";
    std::cout << "1. Insertar producto\n";
    std::cout << "2. Cargar CSV\n";
    std::cout << "3. Ver productos\n";
    std::cout << "4. Generar reporte de productos\n";
    std::cout << "5. Buscar producto\n";
    std::cout << "6. Generar CSV de 500,000 productos (auxiliar)\n";
    std::cout << "7. Salir\n";
    std::cout << "Ingrese una opcion: ";
}

void generarCSV500k(const std::string& ruta) {
    std::ofstream archivo(ruta);
    if (!archivo.is_open()) {
        std::cout << "No se pudo crear el CSV.\n";
        return;
    }
    for (int i = 1; i <= 500000; i++) {
        archivo << i << ",Producto" << i << ",Categoria" << (i % 10) << "\n";
    }
    archivo.close();
    std::cout << "Archivo '" << ruta << "' generado con 500,000 productos.\n";
}

int main() {
    ArbolB arbol;
    int opcion;

    do {
        mostrarMenu();
        std::cin >> opcion;
        std::cin.ignore();

        switch (opcion) {
            case 1: {
                Producto p;
                std::cout << "Ingrese el codigo: ";
                std::cin >> p.codigo;
                std::cin.ignore();
                std::cout << "Ingrese el nombre: ";
                std::getline(std::cin, p.nombre);
                std::cout << "Ingrese la categoria: ";
                std::getline(std::cin, p.categoria);
                arbol.insertar(p);
                std::cout << "Producto insertado correctamente.\n";
                break;
            }
            case 2: {
                std::string ruta;
                std::cout << "Ingrese la ruta del archivo CSV: ";
                std::getline(std::cin, ruta);
                auto inicio = std::chrono::high_resolution_clock::now();
                arbol.cargarCSV(ruta);
                auto fin = std::chrono::high_resolution_clock::now();
                std::chrono::duration<double> dur = fin - inicio;
                std::cout << "Tiempo de carga: " << std::fixed << std::setprecision(6)
                          << dur.count() << " segundos\n";
                break;
            }
            case 3: {
                arbol.verProductos(30);
                break;
            }
            case 4: {
                arbol.generarReporte("reporte_productos.txt");
                break;
            }
            case 5: {
                int codigo;
                std::cout << "Ingrese el codigo a buscar: ";
                std::cin >> codigo;

                auto inicio = std::chrono::high_resolution_clock::now();
                Producto* encontrado = arbol.buscar(codigo);
                auto fin = std::chrono::high_resolution_clock::now();
                std::chrono::duration<double> dur = fin - inicio;

                std::cout << "Tiempo de busqueda: " << std::fixed << std::setprecision(8)
                          << dur.count() << " segundos\n";

                if (encontrado) {
                    std::cout << "Producto encontrado: Codigo: " << encontrado->codigo
                              << ", Nombre: " << encontrado->nombre
                              << ", Categoria: " << encontrado->categoria << "\n";
                } else {
                    std::cout << "Producto NO encontrado.\n";
                }
                break;
            }
            case 6: {
                std::string ruta;
                std::cout << "Ingrese la ruta donde desea crear el CSV: ";
                std::getline(std::cin, ruta);
                generarCSV500k(ruta);
                break;
            }
            case 7:
                std::cout << "Saliendo...\n";
                break;
            default:
                std::cout << "Opcion invalida.\n";
        }
    } while (opcion != 7);

    return 0;
}
