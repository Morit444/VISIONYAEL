#include "conexion.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

// Obtener siguiente ID para detecciones.csv
int obtenerSiguienteIdDeteccion() {
    ifstream archivo("detecciones.csv");
    string linea;
    int ultimoId = 0;

    if (archivo.is_open()) {
        getline(archivo, linea); // Saltar encabezado

        while (getline(archivo, linea)) {
            stringstream ss(linea);
            string campo;

            if (getline(ss, campo, ',')) {
                try {
                    ultimoId = stoi(campo);
                }
                catch (...) {
                }
            }
        }

        archivo.close();
    }

    return ultimoId + 1;
}

// Obtener siguiente ID para registro.csv
int obtenerSiguienteIdRegistro() {
    ifstream archivo("registro.csv");
    string linea;
    int ultimoId = 0;

    if (archivo.is_open()) {
        getline(archivo, linea); // Saltar encabezado

        while (getline(archivo, linea)) {
            stringstream ss(linea);
            string campo;

            if (getline(ss, campo, ',')) {
                try {
                    ultimoId = stoi(campo);
                }
                catch (...) {
                }
            }
        }

        archivo.close();
    }

    return ultimoId + 1;
}

// Guardar detección
void guardarDeteccion(int id, string fecha, string hora, int total) {
    ofstream archivo("detecciones.csv", ios::app);
    if (archivo.is_open()) {
        archivo << id << "," << fecha << "," << hora << "," << total << endl;
        archivo.close();
    }
}

// Guardar registro
void guardarRegistro(int id_reg, int id_det, string descripcion) {
    ofstream archivo("registro.csv", ios::app);
    if (archivo.is_open()) {
        archivo << id_reg << "," << id_det << "," << descripcion << endl;
        archivo.close();
    }
}

// Leer detecciones
void leerDetecciones() {
    ifstream archivo("detecciones.csv");
    string linea;

    if (archivo.is_open()) {
        while (getline(archivo, linea)) {
            cout << linea << endl;
        }
        archivo.close();
    }
}

// Obtener registros por detección
void obtenerRegistrosPorDeteccion(int id_det) {
    ifstream archivo("registro.csv");
    string linea;

    if (archivo.is_open()) {
        while (getline(archivo, linea)) {
            stringstream ss(linea);
            string idRegistro, idDeteccion, descripcion;

            getline(ss, idRegistro, ',');
            getline(ss, idDeteccion, ',');
            getline(ss, descripcion);

            if (idDeteccion == to_string(id_det)) {
                cout << linea << endl;
            }
        }
        archivo.close();
    }
}