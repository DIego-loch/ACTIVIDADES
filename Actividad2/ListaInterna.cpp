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

  if(raiz == nullptr){
    return;
  }

  do{
    if(actual->getDato()->getId() == id){
        return actual;
    }

    actual = actual->getAbajo();
  }while(actual != raiz);

  return nullptr;
}

void ListaInterna::Eliminar(int id){

}
