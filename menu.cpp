#include <iostream>
#include <vector>
#include <limits>
using namespace std;

struct Usuario {
    int codigo;
    char nombre[30];
    double saldo;
};

struct Transaccion {
    int codigoTransaccion;
    int codigoUsuario;
    char tipoOperacion;
    char tipoViaje;
    int cantidadBoletos;
    double tarifaAplicada;
    double monto;
    int dia;
    int mes;
    int anio;
};

// ===== Prototipos =====
void cargarArchivos(vector<Usuario>& usuarios, vector<Transaccion>& transacciones);
void guardarArchivos(const vector<Usuario>& usuarios, const vector<Transaccion>& transacciones);
void gestionarMenuPrincipal(vector<Usuario>& usuarios, vector<Transaccion>& transacciones, const double tarifas[2]);
void mostrarMenu();
int leerOpcion();
void gestionarModuloUsuarios(int opcion, vector<Usuario>& usuarios, const vector<Transaccion>& transacciones);
void gestionarModuloOperaciones(int opcion, vector<Usuario>& usuarios, vector<Transaccion>& transacciones, const double tarifas[2]);
void gestionarModuloReportes(int opcion, const vector<Transaccion>& transacciones);
void registrarUsuario(vector<Usuario>& usuarios);
void listarUsuarios(const vector<Usuario>& usuarios);

int main() {
    vector<Usuario> usuarios;
    vector<Transaccion> transacciones;
    const double tarifas[2] = {3.00, 2.00};

    cargarArchivos(usuarios, transacciones);
    gestionarMenuPrincipal(usuarios, transacciones, tarifas);
    guardarArchivos(usuarios, transacciones);
    return 0;
}

// ===== Menu principal =====
void gestionarMenuPrincipal(vector<Usuario>& usuarios, vector<Transaccion>& transacciones, const double tarifas[2]) {
    int opcion;
    do {
        mostrarMenu();
        opcion = leerOpcion();

        if (opcion >= 1 && opcion <= 5) {
            gestionarModuloUsuarios(opcion, usuarios, transacciones);
        } else if (opcion >= 6 && opcion <= 8) {
            gestionarModuloOperaciones(opcion, usuarios, transacciones, tarifas);
        } else if (opcion == 9 || opcion == 10) {
            gestionarModuloReportes(opcion, transacciones);
        } else if (opcion == 0) {
            cout << "\nSaliendo de TELEPASS...\n";
        } else {
            cout << "\nOpcion no valida. Intente de nuevo.\n";
        }
    } while (opcion != 0);
}

void mostrarMenu() {
    cout << "\n========== TELEPASS ==========\n"
         << " 1. Registrar usuario\n"
         << " 2. Listar usuarios\n"
         << " 3. Buscar usuario\n"
         << " 4. Modificar usuario\n"
         << " 5. Eliminar usuario\n"
         << " 6. Recargar saldo\n"
         << " 7. Comprar boletos\n"
         << " 8. Consultar historial\n"
         << " 9. Calcular total de ventas\n"
         << "10. Reportar ventas por fecha\n"
         << " 0. Salir\n"
         << "==============================\n";
}

int leerOpcion() {
    int opcion;
    cout << "Seleccione una opcion: ";
    while (!(cin >> opcion)) {
        if (cin.eof()) {
            return 0;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ingrese un numero: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return opcion;
}

// ===== Modulos =====
void gestionarModuloUsuarios(int opcion, vector<Usuario>& usuarios, const vector<Transaccion>& transacciones) {
    switch (opcion) {
        case 1: registrarUsuario(usuarios); break;
        case 2: listarUsuarios(usuarios); break;
        default: cout << "\nDisponible en el Avance 2.\n";
    }
}

void gestionarModuloOperaciones(int opcion, vector<Usuario>& usuarios, vector<Transaccion>& transacciones, const double tarifas[2]) {
    cout << "\nDisponible en el Avance 2.\n";
}

void gestionarModuloReportes(int opcion, const vector<Transaccion>& transacciones) {
    cout << "\nDisponible en el Avance 2.\n";
}

// ===== TEMPORAL: reemplazar con el codigo de las companeras =====
void registrarUsuario(vector<Usuario>& usuarios) {
    cout << "\n[Pendiente] Registrar usuario\n";
}

void listarUsuarios(const vector<Usuario>& usuarios) {
    cout << "\n[Pendiente] Listar usuarios\n";
}

// ===== Avance 3: archivos binarios =====
void cargarArchivos(vector<Usuario>& usuarios, vector<Transaccion>& transacciones) {}

void guardarArchivos(const vector<Usuario>& usuarios, const vector<Transaccion>& transacciones) {}
