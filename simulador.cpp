#include <iostream>   // Para imprimir en pantalla
#include <fstream>    // Para trabajar con archivos (CSV)
#include <ctime>      // Para obtener fecha y hora actual
#include <cstdlib>    // Para generar números aleatorios

using namespace std;

int main() {

    // 🔹 Abrimos el archivo CSV en modo "append"
    // Esto significa que NO borra lo que ya existe, solo agrega nuevas líneas
    ofstream archivo("registro.csv", ios::app);

    // 🔹 Verificamos si el archivo se abrió correctamente
    if (!archivo.is_open()) {
        cout << "Error al abrir el archivo" << endl;
        return 1; // Termina el programa si hay error
    }

    // 🔹 Inicializamos la semilla para números aleatorios
    // Esto hace que los valores cambien cada vez que ejecutas el programa
    srand(time(0));

    // 🔹 Bucle para generar múltiples registros (simulación)
    // Aquí puedes cambiar el 10 por más si quieres más datos
    for (int i = 0; i < 10; i++) {

        // 🔹 Generamos un número aleatorio entre 0 y 5
        int personas = rand() % 6;

        // 🔹 Obtenemos la fecha y hora actual del sistema
        time_t ahora = time(0);
        tm tiempo;

        // 🔹 Convertimos el tiempo a formato local (Visual Studio)
        localtime_s(&tiempo, &ahora);

        // 🔹 Creamos variables tipo texto para guardar fecha y hora
        char fecha[11]; // formato YYYY-MM-DD
        char hora[9];   // formato HH:MM:SS

        // 🔹 Convertimos el tiempo a texto con formato
        strftime(fecha, sizeof(fecha), "%Y-%m-%d", &tiempo);
        strftime(hora, sizeof(hora), "%H:%M:%S", &tiempo);

        // 🔹 Guardamos los datos en el archivo CSV
        // Formato: fecha,hora,personas
        archivo << fecha << "," << hora << "," << personas << endl;

        // 🔹 Mostramos en consola lo que se está generando
        cout << "Registro generado: "
            << fecha << " "
            << hora << " -> "
            << personas << endl;
    }

    // 🔹 Cerramos el archivo
    archivo.close();

    // 🔹 Mensaje final
    cout << "\nSimulación completada correctamente." << endl;

    return 0;
}