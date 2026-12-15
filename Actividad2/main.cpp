#include "Biblioteca.h"
#include "ListaExterna.h"
#include "ListaInterna.h"
#include "Graficador.h"
#include <cstdio>
#include <string>
#include <iostream>

void Menu();
void Llenar_info(ListaExterna& lista);
void Eliminar_Libro(ListaExterna& lista);
void Graficar_Biblioteca(ListaExterna& lista);

int main()
{
  int opcion = 0; 
  ListaExterna externa;

  std::string azul = "\033[1;34m";
  std::string verde = "\033[1;32m";
  std::string rojo = "\033[1;31m";
  std::string reset = "\033[0m";
  
  do {
    
    printf("%s===========================================%s\n", azul.c_str(), reset.c_str());
    printf("%s        SISTEMA DE BIBLIOTECA - USAC     %s\n", azul.c_str(), reset.c_str());
    printf("%s===========================================%s\n", azul.c_str(), reset.c_str());
    printf("\n");
    Menu();
    
    printf("\n%sSeleccione una opcion:%s ", verde.c_str(), reset.c_str());
    scanf("%d", &opcion);
    std::cin.ignore();
    
    switch (opcion) {
      case 1:
        Llenar_info(externa);
        break;
      case 2:
        Eliminar_Libro(externa);
        break;
      case 3:
        Graficar_Biblioteca(externa);
        break;
      case 4:
        printf("%sSaliendo del sistema%s\n", rojo.c_str(), reset.c_str());
        break;
      default:
        printf("\n%sOpcion invalida. Intente de nuevo.%s\n", rojo.c_str(), reset.c_str());
    }

    if(opcion != 4)
    {
      printf("\n%sPresione enter para continuar porfavor...%s", verde.c_str(), reset.c_str());
      std::cin.get();
    }
    
  } while (opcion != 4);
  
  return 0; 
}

void Menu()
{
  printf(" 1. Añadir Libro\n");
  printf(" 2. Eliminar Libro\n");
  printf(" 3. Graficar Biblioteca\n");
  printf(" 4. Salir\n");
}

void Llenar_info(ListaExterna& lista)
{
  int id;
  std::string nombre, autor, editorial, categoria, estado;
  
  printf("\n--- NUEVO LIBRO ---\n");

  printf("ID del libro: ");
  scanf("%d", &id);
  std::cin.ignore();
  
  printf("Nombre del Libro: ");
  getline(std::cin, nombre);
  
  printf("Nombre del autor: ");
  getline(std::cin, autor);
  
  printf("Nombre Editorial: ");
  getline(std::cin, editorial);
  
  printf("Nombre Categorias: ");
  getline(std::cin, categoria);
  
  printf("Estado del libro: ");
  getline(std::cin, estado);

  Biblioteca* nuevaLibro = new Biblioteca(id, nombre, autor, editorial, categoria, estado);

  NodoExterno* existente = lista.buscarCategoria(categoria);

  if(existente != nullptr)
  {
    existente->getAbajo()->Insertar(nuevaLibro);
  }
  else
  {
    ListaInterna* nuevoInterna = new ListaInterna();
    nuevoInterna->Insertar(nuevaLibro);
    lista.InsertarCabecera(nuevoInterna, categoria);
  }

  printf("\nLibro registrado exitosamente.\n");
}

void Eliminar_Libro(ListaExterna& lista)
{
  int idBuscar;
  std::string categoria;

  printf("\n--- ELIMINAR LIBRO ---\n");
  printf("Ingrese la categoria del libro: ");
  getline(std::cin, categoria);

  NodoExterno* nodoCat = lista.buscarCategoria(categoria);
  if(nodoCat == nullptr)
  {
    printf("\nCategoria no encontrada.\n");
    return;
  }

  printf("Ingrese el ID del libro a eliminar: ");
  scanf("%d", &idBuscar);
  std::cin.ignore();

  nodoCat->getAbajo()->Eliminar(idBuscar);
  printf("\nProceso de eliminacion finalizado.\n");
}

void Graficar_Biblioteca(ListaExterna& lista)
{
  static int numeroGrafico = 0;   // biblioteca_1, biblioteca_2, ...

  printf("\n--- GRAFICAR BIBLIOTECA ---\n");

  if(lista.getRaiz() == nullptr)
  {
    printf("Biblioteca vacia, no hay datos para graficar.\n");
    return;
  }

  
  printf("DOCUMENTO CREADO BUSQUE UNO .dot");


  numeroGrafico++;
  std::string nombre = "biblioteca_" + std::to_string(numeroGrafico);

  if(Graficador::Graficar(lista, nombre))
  {
    printf("Grafico creado: %s.dot y %s.png\n", nombre.c_str(), nombre.c_str());
  }
  else
  {
    printf("No se pudo crear la imagen. Revise que Graphviz este instalado\n");
    printf("y que el comando dot funcione en la terminal.\n");
  }
}