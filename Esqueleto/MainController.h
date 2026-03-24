#pragma once

#include "DataManager.h"

using namespace System;
using namespace System::Data;

public ref class MainController
{
private:
    DataManager^ dataManager;

public:
    MainController();

    DataTable^ cargarDetecciones();
    DataTable^ cargarRegistros();
    DataTable^ obtenerRegistrosPorDeteccion(String^ id);
};