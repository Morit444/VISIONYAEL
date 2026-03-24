#include "DataManager.h"

DataManager::DataManager()
{
}

DataTable^ DataManager::cargarDetecciones()
{
    return gcnew DataTable();
}

DataTable^ DataManager::cargarRegistros()
{
    return gcnew DataTable();
}

DataTable^ DataManager::obtenerRegistrosPorDeteccion(String^ id)
{
    return gcnew DataTable();
}