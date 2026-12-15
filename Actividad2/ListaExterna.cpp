#include "ListaExterna.h"
#include "ListaInterna.h"
#include "NodoExterno.h"


ListaExterna::ListaExterna()
{
  raiz = nullptr;
}


ListaExterna::~ListaExterna()
{
  if(raiz == nullptr) return;

  NodoExterno* aux = raiz;
  NodoExterno* siguiente;

  do
  {
    siguiente = aux->getDerecha();
    delete aux;
    aux = siguiente;
  } while(aux != raiz);

  raiz = nullptr;
}


void ListaExterna::InsertarCabecera(ListaInterna* lista, std::string nombre)
{
  NodoExterno* aux = new NodoExterno(lista, nombre);
  
  if(raiz == nullptr)
  {
    raiz = aux;
    raiz->setDerecha(raiz);
    raiz->setIzquierda(raiz);
    return;
  }
  
  NodoExterno* ultimo = raiz->getIzquierda();
  aux->setIzquierda(ultimo);
  aux->setDerecha(raiz);
  ultimo->setDerecha(aux);
  raiz->setIzquierda(aux);
  
}

NodoExterno* ListaExterna::buscarCategoria(const std::string& categoria)
{
  if(raiz == nullptr) return nullptr;

  NodoExterno* aux = raiz;
  do
  {
    if(aux->getCategoria() == categoria)
      return aux;
    aux = aux->getDerecha();
  } while(aux != raiz);

  return nullptr;
}