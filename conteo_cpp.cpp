#include <iostream>
#include <fstream>
#include <ctime>
#include <cstdlib>

using namespace std;

// Genera un número aleatorio de personas entre 0 y 5
int generarPersonas() {
    return rand() % 6;
}

// Guarda los datos en un archivo CSV
void guardarCSV(int personas) {
    ofstream archivo("registro.csv", ios::app);

    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo CSV" << endl;
        return;
    }

    time_t ahora = time(0);

    // Versión correcta para Visual Studio
    tm t;
    localtime_s(&t, &ahora);

    char fecha[11];
    char hora[9];

    strftime(fecha, sizeof(fecha), "%Y-%m-%d", &t);
    strftime(hora, sizeof(hora), "%H:%M:%S", &t);

    archivo << fecha << "," << hora << "," << personas << endl;

    archivo.close();
}

// Programa principal
int main() {
    srand(time(0));

    int personas = generarPersonas();

    cout << "Personas detectadas: " << personas << endl;

    guardarCSV(personas);

    cout << "Datos guardados en CSV correctamente." << endl;

    return 0;
}