#ifndef PELICULAS_H
#define PELICULAS_H

#include <iostream>
#include <string>

// Pelicula guarda la informacion basica de cada pelicula: su codigo y su nombre
class Pelicula {
private:
    std::string codigo;
    std::string nombre;

public:
    Pelicula() : codigo(""), nombre("") {}

    Pelicula(const std::string& codigo, const std::string& nombre)
        : codigo(codigo), nombre(nombre) {}

    //Metodos get
    std::string getCodigo() const { return codigo; }
    std::string getNombre() const { return nombre; }

    friend std::ostream& operator<<(std::ostream& os, const Pelicula& pelicula);
};

// permite imprimir una pelicula de forma legible
inline std::ostream& operator<<(std::ostream& os, const Pelicula& pelicula) {
    os << "Codigo: " << pelicula.codigo << ", Nombre: " << pelicula.nombre;
    return os;
}

#endif // PELICULAS_H
