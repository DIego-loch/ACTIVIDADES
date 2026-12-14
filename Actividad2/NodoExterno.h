#pragma once
#include "ListaInterna.h"

class NodoExterno
{
  private:
  ListaInterna* abajo;
  NodoExterno* arriba;
  NodoExterno* izquierda;
  NodoExterno* derecha;
  
  public:
  NodoExterno(ListaInterna* dato):abajo(dato), arriba(nullptr), izquierda(nullptr), derecha(nullptr){}
 
 
  //Metodos getters y setters
  
 ListaInterna* getAbajo() const
  {
    return abajo;
  }
  
  void setAbajo(ListaInterna* Nuevo)
  {
    abajo = Nuevo;
  }
  
   NodoExterno* getArriba() const
  {
    return arriba;
  }
  
  void setArriba(NodoExterno* Nuevo)
  {
    arriba = Nuevo;
  }
  
   NodoExterno* getDerecha() const
  {
    return derecha;
  }
  
  void setDerecha(NodoExterno* Nuevo)
  {
    derecha = Nuevo;
  }
  
   NodoExterno* getIzquierda() const
  {
    return izquierda;
  }
  
  void setIzquierda(NodoExterno* Nuevo)
  {
    izquierda = Nuevo;
  }
  
};