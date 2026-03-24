#include <iostream>   // Para mostrar texto en pantalla
#include <fstream>    // Para leer archivos
#include <sstream>    // Para separar el contenido del CSV
#include <string>     // Para usar strings

using namespace std;

int main() {
    // Abrimos el archivo registro.csv en modo lectura
    ifstream archivo("registro.csv");

    // Verificamos si el archivo se pudo abrir
    if (!archivo.is_open()) {
        cout << "Error: no se pudo abrir el archivo registro.csv" << endl;
        return 1;
    }

    string linea;

    // Variables para el análisis
    int totalRegistros = 0;   // Guarda cuántas líneas/registros hay
    int sumaPersonas = 0;     // Guarda la suma total de personas
    int maximo = -1;          // Guarda el valor más alto encontrado
    int minimo = 999999;      // Guarda el valor más bajo encontrado

    // Leer el archivo línea por línea
    while (getline(archivo, linea)) {
        // Si la línea está vacía, la ignoramos
        if (linea.empty()) {
            continue;
        }

        // Creamos un flujo para separar la línea por comas
        stringstream ss(linea);

        string fecha;
        string hora;
        string cantidadTexto;

        // Leemos los tres campos del CSV
        getline(ss, fecha, ',');
        getline(ss, hora, ',');
        getline(ss, cantidadTexto, ',');

        // Convertimos la cantidad de texto a número entero
        int cantidad = stoi(cantidadTexto);

        // Actualizamos variables del análisis
        sumaPersonas += cantidad;
        totalRegistros++;

        if (cantidad > maximo) {
            maximo = cantidad;
        }

        if (cantidad < minimo) {
            minimo = cantidad;
        }
    }

    // Cerramos el archivo
    archivo.close();

    // Verificamos si había datos
    if (totalRegistros == 0) {
        cout << "El archivo no contiene registros." << endl;
        return 0;
    }

    // Calculamos el promedio
    double promedio = (double)sumaPersonas / totalRegistros;

    // Mostramos resultados
    cout << "===== ANALISIS DEL SISTEMA =====" << endl;
    cout << "Total de registros: " << totalRegistros << endl;
    cout << "Promedio de personas: " << promedio << endl;
    cout << "Valor maximo detectado: " << maximo << endl;
    cout << "Valor minimo detectado: " << minimo << endl;

    return 0;
}