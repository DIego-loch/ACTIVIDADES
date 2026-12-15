#pragma once
#include "ListaExterna.h"
#include <string>

// Genera el reporte de la biblioteca con Graphviz:
// crea un archivo .dot y lo convierte en imagen .png
class Graficador
{
  public:
  static bool Graficar(const ListaExterna& lista, const std::string& nombreArchivo);

  private:
  static std::string GenerarDOT(const ListaExterna& lista);
  static std::string Escapar(const std::string& texto);
};