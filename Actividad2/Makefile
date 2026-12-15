Actividad2: main.o ListaExterna.o ListaInterna.o Graficador.o
	g++ main.o ListaExterna.o ListaInterna.o Graficador.o -o Actividad2

main.o: main.cpp
	g++ -c main.cpp

ListaExterna.o: ListaExterna.cpp
	g++ -c ListaExterna.cpp

ListaInterna.o: ListaInterna.cpp
	g++ -c ListaInterna.cpp

Graficador.o: Graficador.cpp
	g++ -c Graficador.cpp

clean:
	rm -f *.o Actividad2