#include "Graficador.h"
#include <cstdlib>
#include <fstream>
#include <sstream>

// Escapa los caracteres que Graphviz no acepta dentro de etiquetas HTML
std::string Graficador::Escapar(const std::string& texto)
{
  std::string salida;
  for(char c : texto)
  {
    switch(c)
    {
      case '&': salida += "&amp;"; break;
      case '<': salida += "&lt;"; break;
      case '>': salida += "&gt;"; break;
      case '"': salida += "&quot;"; break;
      default: salida += c;
    }
  }
  return salida;
}

std::string Graficador::GenerarDOT(const ListaExterna& lista)
{
  std::ostringstream dot;
  dot << "digraph Biblioteca\n{\n";
  dot << "  graph [fontname=\"Helvetica\", labelloc=\"t\", fontsize=18,\n";
  dot << "         label=\"Sistema de Biblioteca - Lista de listas\\n\\n\",\n";
  dot << "         nodesep=0.45, ranksep=0.35];\n";
  dot << "  node [fontname=\"Helvetica\", fontsize=10];\n";
  dot << "  edge [arrowsize=0.6, color=\"#334155\"];\n\n";

  NodoExterno* raiz = lista.getRaiz();
  if(raiz == nullptr)
  {
    dot << "  vacia [shape=box, style=\"rounded,dashed\", label=\"Biblioteca vacia\"];\n";
    dot << "}\n";
    return dot.str();
  }

  dot << "  raiz [shape=plaintext, fontcolor=\"#64748B\", label=\"raiz\"];\n";
  int totalCategorias = 0;
  NodoExterno* aux = raiz;
  do
  {
    int libros = 0;
    if(aux->getAbajo() != nullptr)
    {
      for(NodoInterno* n = aux->getAbajo()->getRaiz(); n != nullptr; n = n->getAbajo())
      {
        libros++;
      }
    }

    dot << "  cat" << totalCategorias
        << " [shape=box, style=\"filled,rounded\", fillcolor=\"#FDE6D2\", color=\"#C2410C\","
        << " penwidth=1.4, label=<<B>" << Escapar(aux->getCategoria()) << "</B><BR/>"
        << "<FONT POINT-SIZE=\"9\">" << libros << (libros == 1 ? " libro" : " libros")
        << "</FONT>>];\n";

    totalCategorias++;
    aux = aux->getDerecha();
  } while(aux != raiz);

  dot << "\n  { rank=same; raiz;";
  for(int i = 0; i < totalCategorias; i++)
  {
    dot << " cat" << i << ";";
  }
  dot << " }\n";
  dot << "  raiz -> cat0;\n";
  for(int i = 0; i + 1 < totalCategorias; i++)
  {
    dot << "  cat" << i << " -> cat" << (i + 1) << " [dir=both];\n";
  }

  if(totalCategorias > 1)
  {
    dot << "  cat" << (totalCategorias - 1) << ":n -> cat0:n [dir=both, style=dashed,"
        << " color=\"#C2410C\", constraint=false];\n";
  }
  else
  {
    dot << "  cat0:n -> cat0:n [dir=both, style=dashed, color=\"#C2410C\"];\n";
  }

  int i = 0;
  aux = raiz;
  do
  {
    dot << "\n  // Libros de la categoria " << aux->getCategoria() << "\n";
    std::string anterior = "cat" + std::to_string(i);
    int j = 0;

    NodoInterno* nodo = (aux->getAbajo() != nullptr) ? aux->getAbajo()->getRaiz() : nullptr;
    while(nodo != nullptr)
    {
      Biblioteca* libro = nodo->getDato();
      std::string id = "lib" + std::to_string(i) + "_" + std::to_string(j);

      dot << "  " << id << " [shape=plain, label=<\n";
      dot << "    <TABLE BORDER=\"0\" CELLBORDER=\"1\" CELLSPACING=\"0\" CELLPADDING=\"4\">\n";
      dot << "      <TR><TD BGCOLOR=\"#DCEBFA\"><B>ID " << libro->getId() << ": "
          << Escapar(libro->getNombreLibro()) << "</B></TD></TR>\n";
      dot << "      <TR><TD ALIGN=\"LEFT\">Autor: " << Escapar(libro->getAutor()) << "</TD></TR>\n";
      dot << "      <TR><TD ALIGN=\"LEFT\">Editorial: " << Escapar(libro->getEditorial()) << "</TD></TR>\n";
      dot << "      <TR><TD ALIGN=\"LEFT\">Estado: " << Escapar(libro->getEstado()) << "</TD></TR>\n";
      dot << "    </TABLE>>];\n";

      if(j == 0)
      {
        dot << "  " << anterior << " -> " << id << ";\n";
      }
      else
      {
        dot << "  " << anterior << " -> " << id << " [dir=both];\n";
      }

      anterior = id;
      nodo = nodo->getAbajo();
      j++;
    }

    i++;
    aux = aux->getDerecha();
  } while(aux != raiz);

  dot << "}\n";
  return dot.str();
}

bool Graficador::Graficar(const ListaExterna& lista, const std::string& nombreArchivo)
{
  std::string archivoDot = nombreArchivo + ".dot";
  std::string archivoPng = nombreArchivo + ".png";

  std::ofstream archivo(archivoDot);
  if(!archivo.is_open())
  {
    return false;
  }
  archivo << GenerarDOT(lista);
  archivo.close();

  std::string comando = "dot -Tpng \"" + archivoDot + "\" -o \"" + archivoPng + "\"";
  if(std::system(comando.c_str()) != 0)
  {
    return false;
  }

#ifdef _WIN32
  std::string abrir = "start \"\" \"" + archivoPng + "\"";
  std::system(abrir.c_str());
#endif

  return true;
}