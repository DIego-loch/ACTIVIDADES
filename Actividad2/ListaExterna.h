#pragma once
#include "ListaInterna.h"
#include "NodoExterno.h"
#include "NodoInterno.h"

class ListaExterna
{
  
  private: 
  NodoExterno* raiz;
  
  public:
  ListaExterna();
  ~ListaExterna();
  void InsertarCabecera(ListaInterna* Lista, const std::string nombre);
  void EliminarCabecera(int id);
  NodoExterno* buscarCategoria(const std::string& categoria);

  NodoExterno* getRaiz() const
  {
    return raiz;
  }
};