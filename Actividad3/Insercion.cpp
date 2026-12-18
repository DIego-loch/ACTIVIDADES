#include <iostream>
#include <fstream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <algorithm>
#include <string>
#include "BST.h"

using namespace std;

// Funcion para medir tiempo en segundos
double medirTiempo(clock_t inicio) {
    return double(clock() - inicio) / CLOCKS_PER_SEC;
}

// Genera un CSV masivo (N peliculas). ordenado = true -> ordenadas, false -> aleatorias
void generarCSV(const string& ruta, int n, bool ordenado) {
    ofstream archivo(ruta);
    archivo << "codigo,nombre\n";

    vector<int> codigos(n);
    for (int i = 0; i < n; i++) codigos[i] = i + 1;

    if (!ordenado) {
        srand(42); // semilla fija para que sea reproducible
        random_shuffle(codigos.begin(), codigos.end());
    }

    for (int i = 0; i < n; i++) {
        int c = codigos[i];
        string codigo = "P" + string(6 - to_string(c).length(), '0') + to_string(c);
        archivo << codigo << ",Pelicula_" << c << "\n";
    }
    archivo.close();
}

int main() {
    int N = 3000; // 50,000 peliculas (puedes subirlo a 100000)

    cout << "============================================\n";
    cout << " PRUEBA DE RENDIMIENTO BST - Carga Masiva\n";
    cout << " Cantidad de datos: " << N << "\n";
    cout << "============================================\n\n";

    // 1. Generar archivos
    generarCSV("datos_ordenados.csv", N, true);
    generarCSV("datos_desordenados.csv", N, false);

    string idBuscar = "P0" + to_string(N / 2); // ID en la mitad del rango

    // ================= ORDENADOS =================
    {
        ArbolBinarioDeBusquedaPeliculas arbol;
        clock_t inicio = clock();
        arbol.cargarCSV("datos_ordenados.csv");
        double tiempoInsercion = medirTiempo(inicio);

        inicio = clock();
        NodoArbolPeliculas* encontrado = arbol.buscar(idBuscar); // CORREGIDO
        double tiempoBusqueda = medirTiempo(inicio);

        cout << "[ORDENADOS] Insercion: " << tiempoInsercion << " s\n";
        cout << "[ORDENADOS] Busqueda de " << idBuscar << ": " << tiempoBusqueda << " s (encontrado: " << (encontrado != nullptr ? "SI" : "NO") << ")\n\n";
    }

    // ================= DESORDENADOS =================
    {
        ArbolBinarioDeBusquedaPeliculas arbol;
        clock_t inicio = clock();
        arbol.cargarCSV("datos_desordenados.csv");
        double tiempoInsercion = medirTiempo(inicio);

        inicio = clock();
        NodoArbolPeliculas* encontrado = arbol.buscar(idBuscar); // CORREGIDO
        double tiempoBusqueda = medirTiempo(inicio);

        cout << "[DESORDENADOS] Insercion: " << tiempoInsercion << " s\n";
        cout << "[DESORDENADOS] Busqueda de " << idBuscar << ": " << tiempoBusqueda << " s (encontrado: " << (encontrado != nullptr ? "SI" : "NO") << ")\n\n";
    }

    return 0;
}