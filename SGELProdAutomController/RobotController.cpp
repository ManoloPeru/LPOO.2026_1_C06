#include "RobotController.h"

namespace SGELProdAutomController {
    RobotController::RobotController() {
		// Inicializar el repositorio en memoria
        repositorio = gcnew List<UnidadRobotica^>();
		//Inicializamos con algunas unidades de prueba para facilitar las pruebas iniciales, esto se puede eliminar o modificar según sea necesario
		this->RegistrarUnidad(gcnew UnidadRobotica("SRV-001", "Robot de Soldadura", "Paralelo", EstadoOperativo::Operativo, "Sección de Soldadura"));
		this->RegistrarUnidad(gcnew UnidadRobotica("SRV-002", "Robot de Pintura", "Paralelo", EstadoOperativo::EnMantenimiento, "Sección de Pintura"));
		this->RegistrarUnidad(gcnew UnidadRobotica("SRV-003", "Robot de Ensamblaje", "Redundante", EstadoOperativo::Falla, "Sección de Ensamblaje"));
    }

	// Implementación de los métodos CRUD y auxiliares:
	// ----------------------------------------------------------
	// RegistrarUnidad valida que el robot no sea nulo y que el Serial ID no esté duplicado antes de agregarlo al repositorio
    String^ RobotController::RegistrarUnidad(UnidadRobotica^ robot) {
		// Validar que el robot no sea nulo
        if (robot == nullptr) {
            return "Robot nulo.";
        }
		// Validar que el Serial ID no esté vacío
        if (ExisteUnidad(robot->getSerialId())) {
            return "Ya existe un robot con el Serial ID: " + robot->getSerialId();
        }
		// Agregar el robot al repositorio
        repositorio->Add(robot);
        return "";
    }

	// ConsultarUnidad recorre el repositorio para encontrar un robot con el Serial ID dado, ignorando mayúsculas/minúsculas
    UnidadRobotica^ RobotController::ConsultarUnidad(String^ serialId) {
		// Validar que el Serial ID no esté vacío
        if (String::IsNullOrEmpty(serialId)) {
            Console::WriteLine("Error: Serial ID no puede ser vacío.");
            return nullptr;
        }
		// Buscar el robot en el repositorio
        for each (UnidadRobotica ^ robot in repositorio) {
			// Comparar Serial ID ignorando mayúsculas/minúsculas
            if (robot->getSerialId()->Equals(serialId, StringComparison::OrdinalIgnoreCase)) {
				// Robot encontrado
                return robot;
            }
        }
		
        Console::WriteLine("Robot no encontrado con Serial ID: {0}", serialId);
		// Robot no encontrado
        return nullptr;
    }

	// ListarUnidades devuelve la lista completa de robots registrados en el repositorio
    List<UnidadRobotica^>^ RobotController::ListarUnidades() {
		return repositorio; // Devuelve la referencia a la lista completa de robots
    }

	// ModificarUnidad busca el robot por Serial ID y actualiza sus propiedades si se encuentra, permitiendo mantener valores actuales si no se proporcionan nuevos
    String^ RobotController::ModificarUnidad(String^ serialId, String^ nuevoAlias, String^ nuevoTipo, EstadoOperativo nuevoEstado, String^ nuevaUbicacion) {
		// Buscar el robot por Serial ID
        UnidadRobotica^ robot = ConsultarUnidad(serialId);
		// Validar que el robot exista
        if (robot == nullptr) {
            return "Robot no encontrado.";
        }
		// Actualizar las propiedades del robot solo si se proporcionan nuevos valores, de lo contrario mantener los actuales
        if (!String::IsNullOrEmpty(nuevoAlias)) {
            robot->setAlias(nuevoAlias);
        }
        if (!String::IsNullOrEmpty(nuevoTipo)) {
            robot->setTipo(nuevoTipo);
        }
        // El estado operativo se actualiza siempre, ya que es un valor enum y no puede ser nulo
        robot->setEstado(nuevoEstado);
		// La ubicación se actualiza solo si se proporciona un nuevo valor, de lo contrario se mantiene la ubicación actual
        if (!String::IsNullOrEmpty(nuevaUbicacion)) {
            robot->setUbicacion(nuevaUbicacion);
        }

		return "";    // Modificación exitosa
    }

	// EliminarUnidad busca el robot por Serial ID y lo elimina del repositorio si se encuentra, devolviendo true si la eliminación fue exitosa o false si no se encuentra el robot
    String^ RobotController::EliminarUnidad(String^ serialId) {
		// Buscar el robot por Serial ID
        for (int i = 0; i < repositorio->Count; i++) {
			// Comparar Serial ID ignorando mayúsculas/minúsculas
            if (repositorio[i]->getSerialId()->Equals(serialId, StringComparison::OrdinalIgnoreCase)) {
				// Robot encontrado, eliminarlo del repositorio
                repositorio->RemoveAt(i);
				// Devolvemos vacio para indicar que la eliminación fue exitosa
                return "";    // Eliminación exitosa
            }
        }
		// Robot no encontrado, devolvemos mensaje de error
        return "Robot no encontrado para eliminar: {0}", serialId;
    }

	// ContarUnidades devuelve el número total de robots registrados en el repositorio
    int RobotController::ContarUnidades() {
		// El número total de robots registrados es igual a la cantidad de elementos en el repositorio
        return repositorio->Count;
    }

	// ExisteUnidad utiliza el método ConsultarUnidad para verificar si un robot con el Serial ID dado existe en el repositorio, devolviendo true si se encuentra o false si no se encuentra
    bool RobotController::ExisteUnidad(String^ serialId) {
		// Utilizar el método ConsultarUnidad para verificar si el robot existe
        return ConsultarUnidad(serialId) != nullptr;
    }



    List<UnidadRobotica^>^ RobotController::ConsultarIdTipo(String^ serialId, String^ tipoRobot) {
        List<UnidadRobotica^>^ listaFiltrada = gcnew List<UnidadRobotica^>();
        // Validar que el Serial ID no esté vacío
        if (String::IsNullOrEmpty(serialId) && String::IsNullOrEmpty(tipoRobot)) {
            Console::WriteLine("Error: Serial ID o Tipo rabot no pueden ser vacíos.");
            return listaFiltrada;
        }
        // Buscar el robot en el repositorio
        for each (UnidadRobotica ^ robot in repositorio) {
            // Comparar Serial ID ignorando mayúsculas/minúsculas
            if (robot->getSerialId()->Equals(serialId, StringComparison::OrdinalIgnoreCase)) {
                // Robot encontrado
                listaFiltrada->Add(robot);
            }
            else if (robot->getTipo()->Equals(tipoRobot, StringComparison::OrdinalIgnoreCase)) {
                // Robot encontrado
                listaFiltrada->Add(robot);
            }
        }
		// retorna la lista filtrada de robots que coinciden con el Serial ID o el Tipo de robot, si no se encuentra ningún robot coincidente, la lista estará vacía
        return listaFiltrada;
    }
}