#include "ListaInterna.h"

ListaInterna::ListaInterna()
{
  raiz = nullptr;
}

ListaInterna::~ListaInterna()
{
  
 NodoInterno* aux = raiz;
 
  while (aux != nullptr)
  {
    NodoInterno* siguiente = aux->getAbajo();
    delete aux;
    aux = siguiente;
  }
  raiz = nullptr;
  
}

void ListaInterna::Insertar(Biblioteca* dato)
{
  if(raiz == nullptr)
  {
    raiz = new NodoInterno(dato);
    return;
  }
  
  NodoInterno* aux = raiz;
  while(aux->getAbajo() != nullptr)
  {
    aux = aux->getAbajo();
  }
  
  NodoInterno* aux2 = new NodoInterno(dato);
  aux->setAbajo(aux2);
  aux2->setArriba(aux);
}

NodoInterno* ListaInterna::Buscar(int id){
  NodoInterno* actual = raiz;

  while(actual != nullptr){
    if(actual->getDato()->getId() == id){
      return actual;
    }

    actual = actual->getAbajo();
  }

  return nullptr;
}

void ListaInterna::Eliminar(int id){
  NodoInterno* actual = Buscar(id);

  if(actual == nullptr){
    return;
  }

  if(actual->getArriba() != nullptr){
    actual->getArriba()->setAbajo(actual->getAbajo());
  }else{
    raiz = actual->getAbajo();
  }

  if(actual->getAbajo() != nullptr){
    actual->getAbajo()->setArriba(actual->getArriba());
  }

  delete actual->getDato();
  delete actual;
}
