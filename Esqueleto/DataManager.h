#pragma once

using namespace System;
using namespace System::Data;

public ref class DataManager
{
public:
    DataManager();

    DataTable^ cargarDetecciones();
    DataTable^ cargarRegistros();
    DataTable^ obtenerRegistrosPorDeteccion(String^ id);
};