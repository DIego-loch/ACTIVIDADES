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
  void InsertarCabecera(ListaInterna* Lista);
  void EliminarCabecera(int id);
  
};