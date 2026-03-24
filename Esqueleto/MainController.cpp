#include "MainController.h"

MainController::MainController()
{
    dataManager = gcnew DataManager();
}

DataTable^ MainController::cargarDetecciones()
{
    return dataManager->cargarDetecciones();
}

DataTable^ MainController::cargarRegistros()
{
    return dataManager->cargarRegistros();
}

DataTable^ MainController::obtenerRegistrosPorDeteccion(String^ id)
{
    return dataManager->obtenerRegistrosPorDeteccion(id);
}