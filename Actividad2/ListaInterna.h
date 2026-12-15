#pragma once
#include "Biblioteca.h"
#include "NodoInterno.h"
class ListaInterna
{
  private:
  NodoInterno* raiz; 
  
  public:
  ListaInterna();
  ~ListaInterna();
  
  void Insertar(Biblioteca* dato);
  NodoInterno* Buscar(int id);
  void Eliminar(int id);

  // Para recorrer los libros desde afuera
  NodoInterno* getRaiz() const
  {
    return raiz;
  }
};