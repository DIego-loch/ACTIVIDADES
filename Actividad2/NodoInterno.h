#pragma once
#include "Biblioteca.h"

class NodoInterno
{
  private:
  Biblioteca* Dato;
  NodoInterno* abajo;
  NodoInterno* arriba;
  
  public:
  NodoInterno(Biblioteca* dato):Dato(dato), abajo(nullptr), arriba(nullptr){}
  
  //Metodos getters y setters
  
  Biblioteca* getDato() const
  {
    return Dato;
  }
  
  void setDato(Biblioteca* Nuevo)
  {
    Dato = Nuevo;
  }
  
 NodoInterno* getAbajo() const
  {
    return abajo;
  }
  
  void setAbajo(NodoInterno* Nuevo)
  {
    abajo = Nuevo;
  }
  
   NodoInterno* getArriba() const
  {
    return arriba;
  }
  
  void setArriba(NodoInterno* Nuevo)
  {
    arriba = Nuevo;
  }
  
  
};