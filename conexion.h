#ifndef CONEXION_H
#define CONEXION_H

#include <string>
using namespace std;

int obtenerSiguienteIdDeteccion();
int obtenerSiguienteIdRegistro();

void guardarDeteccion(int id, string fecha, string hora, int total);
void guardarRegistro(int id_reg, int id_det, string descripcion);
void leerDetecciones();
void obtenerRegistrosPorDeteccion(int id_det);

#endif