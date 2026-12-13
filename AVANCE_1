#include <iostream>
#include <vector>
#include <cstring>
#include <fstream>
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

const int MAX_USUARIOS = 100;
const char archivo[] = "usuarios.dat";

void cargarUsuarios(vector<Usuario>& usuarios);
void guardarUsuarios(const vector<Usuario>& usuarios);
void cargarArchivos(vector<Usuario>& usuarios, vector<Transaccion>& transacciones);
void guardarArchivos(const vector<Usuario>& usuarios, const vector<Transaccion>& transacciones);

void gestionarMenuPrincipal(vector<Usuario>& usuarios, vector<Transaccion>& transacciones, const double tarifas[2]);
void mostrarMenu();
int leerOpcion();

void gestionarModuloUsuarios(int opcion, vector<Usuario>& usuarios, const vector<Transaccion>& transacciones);
void gestionarModuloOperaciones(int opcion, vector<Usuario>& usuarios, vector<Transaccion>& transacciones, const double tarifas[2]);
void gestionarModuloReportes(int opcion, const vector<Transaccion>& transacciones);

void leerDatosUsuario(Usuario& usuario);
bool existeUsuario(const vector<Usuario>& usuarios, int codigo);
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

void cargarUsuarios(vector<Usuario>& usuarios) {
    usuarios.clear();

    ifstream f(archivo, ios::binary);

    if (!f) {
        return;
    }

    Usuario u;

    while (f.read((char*)&u, sizeof(Usuario))) {
        usuarios.push_back(u);
    }

    f.close();
}

void guardarUsuarios(const vector<Usuario>& usuarios) {
    ofstream f(archivo, ios::binary | ios::trunc);

    if (!f) {
        cout << "Error al guardar los usuarios." << endl;
        return;
    }

    for (int i = 0; i < usuarios.size(); i++) {
        f.write((char*)&usuarios[i], sizeof(Usuario));
    }

    f.close();

    cout << "Usuarios guardados correctamente." << endl;
}

void cargarArchivos(vector<Usuario>& usuarios, vector<Transaccion>& transacciones) {
    cargarUsuarios(usuarios);
    transacciones.clear();
}

void guardarArchivos(const vector<Usuario>& usuarios, const vector<Transaccion>& transacciones) {
    guardarUsuarios(usuarios);
}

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

void gestionarModuloUsuarios(int opcion, vector<Usuario>& usuarios, const vector<Transaccion>& transacciones) {
    switch (opcion) {
        case 1:
            registrarUsuario(usuarios);
            break;

        case 2:
            listarUsuarios(usuarios);
            break;

        default:
            cout << "\nDisponible en el Avance 2.\n";
    }
}

void gestionarModuloOperaciones(int opcion, vector<Usuario>& usuarios, vector<Transaccion>& transacciones, const double tarifas[2]) {
    cout << "\nDisponible en el Avance 2.\n";
}

void gestionarModuloReportes(int opcion, const vector<Transaccion>& transacciones) {
    cout << "\nDisponible en el Avance 2.\n";
}

void leerDatosUsuario(Usuario& usuario) {
    cout << "Ingrese codigo del usuario: ";
    cin >> usuario.codigo;

    cin.ignore();

    cout << "Ingrese nombre completo: ";
    cin.getline(usuario.nombre, 30);
}

bool existeUsuario(const vector<Usuario>& usuarios, int codigo) {
    for (int i = 0; i < usuarios.size(); i++) {
        if (usuarios[i].codigo == codigo) {
            return true;
        }
    }

    return false;
}

void registrarUsuario(vector<Usuario>& usuarios) {
    if (usuarios.size() >= MAX_USUARIOS) {
        cout << "Se alcanzo el limite de usuarios." << endl;
        return;
    }

    Usuario nuevo;

    leerDatosUsuario(nuevo);

    if (nuevo.codigo <= 0) {
        cout << "El codigo debe ser mayor que cero." << endl;
        return;
    }

    if (existeUsuario(usuarios, nuevo.codigo)) {
        cout << "El codigo ya se encuentra registrado." << endl;
        return;
    }

    int contar = 0;

    for (int i = 0; nuevo.nombre[i] != '\0'; i++) {
        if (nuevo.nombre[i] != ' ') {
            contar++;
        }
    }

    if (contar == 0) {
        cout << "El nombre no puede estar vacio." << endl;
        return;
    }

    nuevo.saldo = 0.0;

    usuarios.push_back(nuevo);

    cout << "\n====================================" << endl;
    cout << " USUARIO REGISTRADO CORRECTAMENTE" << endl;
    cout << "====================================" << endl;

    cout << "Codigo: " << nuevo.codigo << endl;
    cout << "Nombre: " << nuevo.nombre << endl;
    cout << "Saldo inicial: Bs " << nuevo.saldo << endl;
}

void listarUsuarios(const vector<Usuario>& usuarios) {
    if (usuarios.empty()) {
        cout << "\n====================================\n";
        cout << "   NO EXISTEN USUARIOS REGISTRADOS\n";
        cout << "====================================\n";
        return;
    }

    cout << "\n========================================================\n";
    cout << "              LISTADO DE USUARIOS TELEPASS\n";
    cout << "========================================================\n";

    cout << "\nCODIGO\t\tNOMBRE\t\t\tSALDO\n";
    cout << "--------------------------------------------------------\n";

    double totalSaldo = 0;

    for (int i = 0; i < usuarios.size(); i++) {
        cout << usuarios[i].codigo << "\t\t";
        cout << usuarios[i].nombre << "\t\t";
        cout << "Bs " << usuarios[i].saldo << endl;

        totalSaldo += usuarios[i].saldo;
    }

    cout << "--------------------------------------------------------\n";

    cout << "\nRESUMEN DE USUARIOS\n";
    cout << "Cantidad de usuarios registrados: " << usuarios.size() << endl;
    cout << "Saldo total de los usuarios: Bs " << totalSaldo << endl;

    cout << "\n========================================================\n";
}
