#pragma once
#include <string>

class Biblioteca
{
  private:
  int ID;
  std::string NombreLibro;
  std::string Autor; 
  std::string Editorial;
  std::string Categoria;
  std::string Estado;

  public:
  Biblioteca(const int& id, const std::string& nom, const std::string& autor,const std::string& edito, 
              const std::string& cat, const std::string& estado)
  : ID(id), NombreLibro(nom), Autor(autor), Editorial(edito),
    Categoria(cat), Estado(estado) {}

  // Getters y Setters

  //Metodos del atributo id
  int getId() const
  {
    return ID;
  }
  void setId(const int& NuevoId)
  {
    ID = NuevoId;
  }
  
  //Metodos del atributo nombrelibro

  const std::string& getNombreLibro() const
  {
    return NombreLibro;
  }

  void setNombreLibro(const std::string& Nuevonombre)
  {
    NombreLibro = Nuevonombre;
  }
  
  
  //Metodos del atributo autor
  const std::string& getAutor() const
  {
    return Autor;
  }

  void setAutor(const std::string& Nuevoautor)
  {
    Autor = Nuevoautor;
  }

  //Metodos de la editorial
  const std::string& getEditorial() const
  {
    return Editorial;
  }

  void setEditorial(const std::string& Nuevoedit)
  {
    Editorial = Nuevoedit;
  }

  //Metodos de la categoria
  const std::string& getCategoria() const
  {
    return Categoria;
  }

  void setCategoria(const std::string& Nuevocat)
  {
    Categoria = Nuevocat;
  }
  
  //Metodos de Estado
  const std::string& getEstado() const
  {
    return Estado;
  }

  void setEstado(const std::string& Nuevoestado)
  {
    Estado = Nuevoestado;
  }
};