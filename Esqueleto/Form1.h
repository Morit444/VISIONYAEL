#pragma once

#include "MainController.h"

namespace VisionArtificial {

    using namespace System;
    using namespace System::Windows::Forms;
    using namespace System::Data;

    public ref class Form1 : public Form
    {
    private:
        MainController^ controlador;

    public:
        Form1(MainController^ ctrl);

    private:
        void InitializeComponent();
        void CargarDatosIniciales();
        void OnDeteccionSeleccionada(Object^ sender, EventArgs^ e);
    };

}