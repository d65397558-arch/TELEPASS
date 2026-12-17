#include <iostream>
#include <vector>
#include <cstring>
#include <fstream>
#include <limits>
#include <iomanip>
#include <cctype>
#include <cstdio>

using namespace std;

const int TAM_CI = 21; // 20 caracteres y el terminador nulo

struct Usuario {
    char ci[TAM_CI];
    char nombre[30];
    double saldo;
};

struct Transaccion {
    int codigoTransaccion;
    char ciUsuario[TAM_CI];
    char tipoOperacion;
    char tipoViaje;
    int cantidadBoletos;
    double tarifaAplicada;
    double monto;
    int dia;
    int mes;
    int anio;
};

const char ERROR_CI[] =
    "CI invalido. Ingrese de 5 a 10 digitos, sin contar el complemento.\n"
    "El numero no puede contener solo ceros. Ejemplo: 1234567 o 1234567 - 1A.";
const int MAX_USUARIOS = 100;
const int MAX_TRANSACCIONES = 1000;
const char ARCHIVO_USUARIOS[] = "usuarios.dat";
const char ARCHIVO_TRANSACCIONES[] = "transacciones.dat";
// Identifica los archivos del nuevo formato con CI.
const char FORMATO_CI[] = "TPCIv1";
bool archivosCompatibles = true;
const int diasPorMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

// Prototipos de archivos
bool verificarFormatoCI(ifstream& archivo);
void cargarArchivos(vector<Usuario>& usuarios, vector<Transaccion>& transacciones);
void guardarArchivos(const vector<Usuario>& usuarios, const vector<Transaccion>& transacciones);

// Prototipos del menu
void gestionarMenuPrincipal(vector<Usuario>& usuarios, vector<Transaccion>& transacciones, const double tarifas[2]);
void mostrarMenu();
int leerOpcion();
void gestionarModuloUsuarios(int opcion, vector<Usuario>& usuarios, const vector<Transaccion>& transacciones);
void gestionarModuloOperaciones(int opcion, vector<Usuario>& usuarios, vector<Transaccion>& transacciones, const double tarifas[2]);
void gestionarModuloReportes(int opcion, const vector<Transaccion>& transacciones);

// Prototipos de usuarios
void leerDatosUsuario(Usuario& usuario);
bool existeUsuario(const vector<Usuario>& usuarios, const char ci[]);
void registrarUsuario(vector<Usuario>& usuarios);
void listarUsuarios(const vector<Usuario>& usuarios);
bool validarCI(const char ci[]);
void leerCIUsuario(char ciUsuario[]);
int buscarUsuario(const vector<Usuario>& usuarios, const char ci[]);
int buscarUsuarioRecursivo(const vector<Usuario>& usuarios, const char ci[], int posicion);
void mostrarUsuario(const Usuario& usuario);
void consultarUsuario(const vector<Usuario>& usuarios);
void leerNuevosDatos(Usuario& usuario);
void modificarUsuario(vector<Usuario>& usuarios);
bool tieneTransacciones(const vector<Transaccion>& transacciones, const char ciUsuario[]);
void eliminarUsuario(vector<Usuario>& usuarios, const vector<Transaccion>& transacciones);

// Prototipos de operaciones
void leerDatosRecarga(char ciUsuario[], double& monto);
bool validarRecarga(double monto);
void actualizarSaldo(Usuario& usuario, double monto, char tipoOperacion);
int generarCodigoTransaccion(const vector<Transaccion>& transacciones);
Transaccion crearTransaccion(int codigoTransaccion, const char ciUsuario[], char tipoOperacion,
                             char tipoViaje, int cantidadBoletos, double tarifaAplicada,
                             double monto, int dia, int mes, int anio);
void registrarTransaccion(vector<Transaccion>& transacciones, const Transaccion& transaccion);
void recargarSaldo(vector<Usuario>& usuarios, vector<Transaccion>& transacciones);
void leerDatosCompra(char ciUsuario[], int& cantidadBoletos, char& tipoViaje);
bool validarCompra(const Usuario& usuario, int cantidadBoletos, char tipoViaje, const double tarifas[2]);
double calcularCostoCompra(int cantidadBoletos, char tipoViaje, const double tarifas[2]);
void comprarBoletos(vector<Usuario>& usuarios, vector<Transaccion>& transacciones, const double tarifas[2]);

// Prototipos de fechas e informes
void leerFecha(int& dia, int& mes, int& anio);
bool validarFecha(int dia, int mes, int anio);
bool esBisiesto(int anio);
void consultarHistorial(const vector<Transaccion>& transacciones);
void mostrarHistorial(const vector<Transaccion>& transacciones, const char ciUsuario[]);
double calcularTotalVentas(const vector<Transaccion>& transacciones);
void mostrarTotalVentas(double total);
void reportarVentasFecha(const vector<Transaccion>& transacciones);
double calcularVentasFecha(const vector<Transaccion>& transacciones, int dia, int mes, int anio, int& cantidadBoletos);
void mostrarReporteFecha(int dia, int mes, int anio, double total, int cantidadBoletos);

int main() {
    vector<Usuario> usuarios;
    vector<Transaccion> transacciones;
    const double tarifas[2] = {3.00, 2.00};

    cargarArchivos(usuarios, transacciones);
    if (!archivosCompatibles) return 1;
    gestionarMenuPrincipal(usuarios, transacciones, tarifas);
    guardarArchivos(usuarios, transacciones);

    return 0;
}

// ================= ARCHIVOS BINARIOS =================
// Un archivo vacio es compatible. Si contiene datos, debe tener
// la marca del formato nuevo antes de los registros binarios.
bool verificarFormatoCI(ifstream& archivo) {
    if (!archivo) return true;
    if (archivo.peek() == EOF) return true;
    char marca[sizeof(FORMATO_CI)];
    return archivo.read(marca, sizeof(marca)) &&
           memcmp(marca, FORMATO_CI, sizeof(marca)) == 0;
}

void cargarArchivos(vector<Usuario>& usuarios, vector<Transaccion>& transacciones) {
    usuarios.clear();
    transacciones.clear();

    ifstream archivoUsuarios(ARCHIVO_USUARIOS, ios::binary);
    ifstream archivoTransacciones(ARCHIVO_TRANSACCIONES, ios::binary);

    if (!verificarFormatoCI(archivoUsuarios) ||
        !verificarFormatoCI(archivoTransacciones)) {
        archivosCompatibles = false;
        cout << "\nLos archivos binarios pertenecen a otro formato o estan danados." << endl;
        cout << "Conserve una copia de los archivos .dat anteriores fuera de la carpeta del programa." << endl;
        cout << "No se sobrescribiran los archivos existentes." << endl;
        return;
    }
    archivosCompatibles = true;

    if (archivoUsuarios) {
        Usuario usuario;
        while (usuarios.size() < MAX_USUARIOS &&
               archivoUsuarios.read((char*)&usuario, sizeof(Usuario))) {
            usuarios.push_back(usuario);
        }
        archivoUsuarios.close();
    } else if (!archivoUsuarios.is_open()) {
        cout << "No existe el archivo de usuarios o no se pudo abrir." << endl;
    }

    if (archivoTransacciones) {
        Transaccion transaccion;
        while (transacciones.size() < MAX_TRANSACCIONES &&
               archivoTransacciones.read((char*)&transaccion, sizeof(Transaccion))) {
            transacciones.push_back(transaccion);
        }
        archivoTransacciones.close();
    } else if (!archivoTransacciones.is_open()) {
        cout << "No existe el archivo de transacciones o no se pudo abrir." << endl;
    }

    cout << "\nDatos recuperados desde los archivos binarios." << endl;
    cout << "Usuarios recuperados: " << usuarios.size() << endl;
    cout << "Transacciones recuperadas: " << transacciones.size() << endl;
}

void guardarArchivos(const vector<Usuario>& usuarios, const vector<Transaccion>& transacciones) {
    if (!archivosCompatibles) {
        cout << "No se guardaron los datos para proteger los archivos anteriores." << endl;
        return;
    }
    if (usuarios.size() > MAX_USUARIOS) {
        cout << "Se supero el limite de usuarios. No se guardaron los archivos." << endl;
        return;
    }

    if (transacciones.size() > MAX_TRANSACCIONES) {
        cout << "Se supero el limite de transacciones. No se guardaron los archivos." << endl;
        return;
    }

    bool usuariosGuardados = true;
    bool transaccionesGuardadas = true;

    ofstream archivoUsuarios(ARCHIVO_USUARIOS, ios::binary | ios::trunc);
    if (!archivoUsuarios) {
        cout << "Error al abrir el archivo de usuarios." << endl;
        usuariosGuardados = false;
    } else {
        archivoUsuarios.write(FORMATO_CI, sizeof(FORMATO_CI));
        if (!archivoUsuarios) usuariosGuardados = false;
        for (int i = 0; i < (int)usuarios.size() && usuariosGuardados; i++) {
            archivoUsuarios.write((const char*)&usuarios[i], sizeof(Usuario));
            if (!archivoUsuarios) {
                usuariosGuardados = false;
                break;
            }
        }
        archivoUsuarios.close();
        if (!archivoUsuarios) usuariosGuardados = false;
    }

    ofstream archivoTransacciones(ARCHIVO_TRANSACCIONES, ios::binary | ios::trunc);
    if (!archivoTransacciones) {
        cout << "Error al abrir el archivo de transacciones." << endl;
        transaccionesGuardadas = false;
    } else {
        archivoTransacciones.write(FORMATO_CI, sizeof(FORMATO_CI));
        if (!archivoTransacciones) transaccionesGuardadas = false;
        for (int i = 0; i < (int)transacciones.size() && transaccionesGuardadas; i++) {
            archivoTransacciones.write((const char*)&transacciones[i], sizeof(Transaccion));
            if (!archivoTransacciones) {
                transaccionesGuardadas = false;
                break;
            }
        }
        archivoTransacciones.close();
        if (!archivoTransacciones) transaccionesGuardadas = false;
    }

    if (usuariosGuardados) {
        cout << "Usuarios guardados correctamente en usuarios.dat." << endl;
    } else {
        cout << "Ocurrio un error al guardar los usuarios." << endl;
    }

    if (transaccionesGuardadas) {
        cout << "Transacciones guardadas correctamente en transacciones.dat." << endl;
    } else {
        cout << "Ocurrio un error al guardar las transacciones." << endl;
    }
}

// ================= MENU PRINCIPAL =================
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
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ingrese un numero: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return opcion;
}

void gestionarModuloUsuarios(int opcion, vector<Usuario>& usuarios, const vector<Transaccion>& transacciones) {
    switch (opcion) {
        case 1: registrarUsuario(usuarios); break;
        case 2: listarUsuarios(usuarios); break;
        case 3: consultarUsuario(usuarios); break;
        case 4: modificarUsuario(usuarios); break;
        case 5: eliminarUsuario(usuarios, transacciones); break;
    }
}

void gestionarModuloOperaciones(int opcion, vector<Usuario>& usuarios, vector<Transaccion>& transacciones, const double tarifas[2]) {
    switch (opcion) {
        case 6: recargarSaldo(usuarios, transacciones); break;
        case 7: comprarBoletos(usuarios, transacciones, tarifas); break;
        case 8: consultarHistorial(transacciones); break;
    }
}

void gestionarModuloReportes(int opcion, const vector<Transaccion>& transacciones) {
    switch (opcion) {
        case 9: mostrarTotalVentas(calcularTotalVentas(transacciones)); break;
        case 10: reportarVentasFecha(transacciones); break;
    }
}

// ================= REGISTRO Y LISTADO DE USUARIOS =================
void leerDatosUsuario(Usuario& usuario) {
    leerCIUsuario(usuario.ci);
    if (usuario.ci[0] == '\0') {
        usuario.nombre[0] = '\0';
        return;
    }

    cout << "Ingrese nombre completo: ";
    cin.getline(usuario.nombre, 30);
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        usuario.nombre[0] = '\0';
    }
}

bool existeUsuario(const vector<Usuario>& usuarios, const char ci[]) {
    for (int i = 0; i < (int)usuarios.size(); i++) {
        if (strcmp(usuarios[i].ci, ci) == 0) return true;
    }
    return false;
}

void registrarUsuario(vector<Usuario>& usuarios) {
    if (usuarios.size() >= MAX_USUARIOS) {
        cout << "Se alcanzo el limite de usuarios." << endl;
        return;
    }

    Usuario nuevo = {};
    leerDatosUsuario(nuevo);

    if (nuevo.ci[0] == '\0') {
        cout << ERROR_CI << endl;
        return;
    }

    if (existeUsuario(usuarios, nuevo.ci)) {
        cout << "El CI ya se encuentra registrado." << endl;
        return;
    }

    int contar = 0;
    for (int i = 0; nuevo.nombre[i] != '\0'; i++) {
        if (nuevo.nombre[i] != ' ') contar++;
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
    cout << "CI: " << nuevo.ci << endl;
    cout << "Nombre: " << nuevo.nombre << endl;
    cout << "Saldo inicial: Bs " << fixed << setprecision(2) << nuevo.saldo << endl;
}

void listarUsuarios(const vector<Usuario>& usuarios) {
    if (usuarios.empty()) {
        cout << "\n====================================\n";
        cout << "   NO EXISTEN USUARIOS REGISTRADOS\n";
        cout << "====================================\n";
        return;
    }

    // Reservamos espacio para el CI completo y para nombres de hasta 29 caracteres.
    const int anchoCI = 22;
    const int anchoNombre = 31;
    const int anchoSaldo = 15;
    ios::fmtflags formatoAnterior = cout.flags();
    streamsize precisionAnterior = cout.precision();

    cout << "\n====================================================================\n";
    cout << "                    LISTADO DE USUARIOS TELEPASS\n";
    cout << "====================================================================\n";
    cout << left << setw(anchoCI) << "CI"
         << setw(anchoNombre) << "NOMBRE"
         << right << setw(anchoSaldo) << "SALDO (Bs)" << '\n';
    cout << "--------------------------------------------------------------------\n";

    double totalSaldo = 0;
    for (int i = 0; i < (int)usuarios.size(); i++) {
        cout << left << setw(anchoCI) << usuarios[i].ci
             << setw(anchoNombre) << usuarios[i].nombre
             << right << fixed << setprecision(2)
             << setw(anchoSaldo) << usuarios[i].saldo << '\n';
        totalSaldo += usuarios[i].saldo;
    }

    cout << "--------------------------------------------------------------------\n";
    cout << "Cantidad de usuarios registrados: " << usuarios.size() << endl;
    cout << "Saldo total de los usuarios: Bs " << fixed << setprecision(2) << totalSaldo << endl;
    cout << "====================================================================\n";
    cout.flags(formatoAnterior);
    cout.precision(precisionAnterior);
}

// ================= BUSQUEDA Y MODIFICACION =================
// Regla de TELEPASS: contar solo los digitos anteriores al guion.
bool validarCI(const char ci[]) {
    int i = 0;
    bool hayDigitoNoCero = false;
    while (ci[i] >= '0' && ci[i] <= '9') {
        if (ci[i] != '0') hayDigitoNoCero = true;
        i++;
    }
    if (i < 5 || i > 10 || !hayDigitoNoCero) return false;

    // Un CI sin complemento tambien es valido.
    if (ci[i] == '\0') return true;
    if (ci[i] != '-') return false;
    i++;

    // Si existe guion, tiene que existir un complemento.
    if (ci[i] == '\0') return false;

    for (; ci[i] != '\0'; i++) {
        bool numero = ci[i] >= '0' && ci[i] <= '9';
        bool letra = ci[i] >= 'A' && ci[i] <= 'Z';
        if (!numero && !letra) return false;
    }
    return true;
}

// Acepta espacios alrededor del guion y guarda el CI en mayusculas.
// Ejemplo: "1234567 - 1a" se guarda como "1234567-1A".
void leerCIUsuario(char ciUsuario[]) {
    char entrada[100];
    ciUsuario[0] = '\0';
    cout << "Ingrese el CI completo (con complemento si corresponde): ";
    if (!cin.getline(entrada, sizeof(entrada))) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    int i = 0, j = 0;
    while (entrada[i] == ' ') i++;
    while (entrada[i] != '\0') {
        if (entrada[i] == ' ') {
            while (entrada[i] == ' ') i++;
            if (entrada[i] == '\0') break;
            // Evita unir digitos o letras separados por espacios.
            if (entrada[i] != '-' && (j == 0 || ciUsuario[j - 1] != '-')) {
                ciUsuario[0] = '\0';
                return;
            }
        }
        if (j >= TAM_CI - 1) {
            ciUsuario[0] = '\0';
            return;
        }
        ciUsuario[j++] = (char)toupper((unsigned char)entrada[i++]);
    }
    ciUsuario[j] = '\0';
    if (!validarCI(ciUsuario)) ciUsuario[0] = '\0';
}

int buscarUsuarioRecursivo(const vector<Usuario>& usuarios, const char ci[], int posicion) {
    if (posicion >= (int)usuarios.size()) return -1;
    if (strcmp(usuarios[posicion].ci, ci) == 0) return posicion;
    return buscarUsuarioRecursivo(usuarios, ci, posicion + 1);
}

int buscarUsuario(const vector<Usuario>& usuarios, const char ci[]) {
    return buscarUsuarioRecursivo(usuarios, ci, 0);
}

void mostrarUsuario(const Usuario& usuario) {
    cout << "CI: " << usuario.ci
         << " | Nombre: " << usuario.nombre
         << " | Saldo: Bs " << fixed << setprecision(2) << usuario.saldo << "\n";
}

void consultarUsuario(const vector<Usuario>& usuarios) {
    char ci[TAM_CI];
    leerCIUsuario(ci);
    if (ci[0] == '\0') {
        cout << ERROR_CI << endl;
        return;
    }
    int pos = buscarUsuario(usuarios, ci);
    if (pos == -1) {
        cout << "\nEl usuario no se encuentra registrado.\n";
    } else {
        cout << "\nUsuario encontrado:\n";
        mostrarUsuario(usuarios[pos]);
    }
}

void leerNuevosDatos(Usuario& usuario) {
    bool valido = false;
    while (!valido) {
        cout << "Nuevo nombre (max. 29 caracteres): ";
        cin.getline(usuario.nombre, 30);
        if (cin.eof()) return;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "El nombre es demasiado largo.\n";
        } else if (usuario.nombre[0] == '\0') {
            cout << "El nombre no puede estar vacio.\n";
        } else {
            valido = true;
        }
    }
}

void modificarUsuario(vector<Usuario>& usuarios) {
    char ci[TAM_CI];
    leerCIUsuario(ci);
    if (ci[0] == '\0') {
        cout << ERROR_CI << endl;
        return;
    }
    int pos = buscarUsuario(usuarios, ci);
    if (pos == -1) {
        cout << "\nEl usuario no se encuentra registrado.\n";
        return;
    }
    cout << "\nDatos actuales:\n";
    mostrarUsuario(usuarios[pos]);
    Usuario copia = usuarios[pos];
    leerNuevosDatos(copia);
    usuarios[pos] = copia;
    cout << "\nUsuario modificado correctamente:\n";
    mostrarUsuario(usuarios[pos]);
}

// ================= ELIMINACION =================
bool tieneTransacciones(const vector<Transaccion>& transacciones, const char ciUsuario[]) {
    for (int i = 0; i < (int)transacciones.size(); i++) {
        if (strcmp(transacciones[i].ciUsuario, ciUsuario) == 0) return true;
    }
    return false;
}

void eliminarUsuario(vector<Usuario>& usuarios, const vector<Transaccion>& transacciones) {
    char ciUsuario[TAM_CI];
    leerCIUsuario(ciUsuario);

    if (ciUsuario[0] == '\0') {
        cout << ERROR_CI << endl;
        return;
    }

    int posicion = buscarUsuario(usuarios, ciUsuario);
    if (posicion == -1) {
        cout << "El usuario no se encuentra registrado." << endl;
        return;
    }

    if (tieneTransacciones(transacciones, ciUsuario)) {
        cout << "No se puede eliminar el usuario." << endl;
        cout << "Tiene transacciones registradas." << endl;
        return;
    }

    for (int i = posicion; i < (int)usuarios.size() - 1; i++) {
        usuarios[i] = usuarios[i + 1];
    }
    usuarios.pop_back();
    cout << "\nUsuario eliminado correctamente." << endl;
}

// ================= TRANSACCIONES Y RECARGAS =================
void leerDatosRecarga(char ciUsuario[], double& monto) {
    leerCIUsuario(ciUsuario);
    if (ciUsuario[0] == '\0') {
        monto = 0;
        return;
    }

    cout << "Ingrese monto de recarga (Bs): ";
    if (!(cin >> monto)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        monto = 0;
    }
}

bool validarRecarga(double monto) {
    return monto > 0;
}

void actualizarSaldo(Usuario& usuario, double monto, char tipoOperacion) {
    if (tipoOperacion == 'R') {
        usuario.saldo += monto;
    } else if (tipoOperacion == 'C') {
        usuario.saldo -= monto;
    }
}

int generarCodigoTransaccion(const vector<Transaccion>& transacciones) {
    int mayorCodigo = 0;
    for (int i = 0; i < (int)transacciones.size(); i++) {
        if (transacciones[i].codigoTransaccion > mayorCodigo) {
            mayorCodigo = transacciones[i].codigoTransaccion;
        }
    }
    return mayorCodigo + 1;
}

Transaccion crearTransaccion(int codigoTransaccion, const char ciUsuario[],
                             char tipoOperacion, char tipoViaje,
                             int cantidadBoletos, double tarifaAplicada,
                             double monto, int dia, int mes, int anio) {
    Transaccion nueva = {};
    nueva.codigoTransaccion = codigoTransaccion;
    strcpy(nueva.ciUsuario, ciUsuario);
    nueva.tipoOperacion = tipoOperacion;
    nueva.tipoViaje = tipoViaje;
    nueva.cantidadBoletos = cantidadBoletos;
    nueva.tarifaAplicada = tarifaAplicada;
    nueva.monto = monto;
    nueva.dia = dia;
    nueva.mes = mes;
    nueva.anio = anio;
    return nueva;
}

void registrarTransaccion(vector<Transaccion>& transacciones, const Transaccion& transaccion) {
    if (transacciones.size() >= MAX_TRANSACCIONES) {
        cout << "Se alcanzo el limite de transacciones." << endl;
        return;
    }
    transacciones.push_back(transaccion);
}

void recargarSaldo(vector<Usuario>& usuarios, vector<Transaccion>& transacciones) {
    if (transacciones.size() >= MAX_TRANSACCIONES) {
        cout << "Se alcanzo el limite de transacciones." << endl;
        return;
    }

    char ciUsuario[TAM_CI] = "";
    double monto = 0;
    leerDatosRecarga(ciUsuario, monto);

    if (ciUsuario[0] == '\0') {
        cout << ERROR_CI << endl;
        return;
    }
    if (!validarRecarga(monto)) {
        cout << "El monto debe numeros y mayor que cero." << endl;
        return;
    }

    int posicion = buscarUsuario(usuarios, ciUsuario);
    if (posicion == -1) {
        cout << "El usuario no se encuentra registrado." << endl;
        return;
    }

    int dia = 0, mes = 0, anio = 0;
    leerFecha(dia, mes, anio);
    if (!validarFecha(dia, mes, anio)) {
        cout << "Fecha no valida. La recarga fue cancelada." << endl;
        return;
    }

    int codigoTransaccion = generarCodigoTransaccion(transacciones);
    Transaccion nueva = crearTransaccion(codigoTransaccion, ciUsuario, 'R', '-', 0, 0.0,
                                          monto, dia, mes, anio);

    actualizarSaldo(usuarios[posicion], monto, 'R');
    registrarTransaccion(transacciones, nueva);

    cout << "\n====================================" << endl;
    cout << "       RECARGA REALIZADA" << endl;
    cout << "====================================" << endl;
    cout << "CI del usuario: " << ciUsuario << endl;
    cout << "Codigo de transaccion: " << nueva.codigoTransaccion << endl;
    cout << "Monto recargado: Bs " << fixed << setprecision(2) << monto << endl;
    cout << "Nuevo saldo: Bs " << fixed << setprecision(2) << usuarios[posicion].saldo << endl;
}

// ================= COMPRA DE BOLETOS =================
void leerDatosCompra(char ciUsuario[], int& cantidadBoletos, char& tipoViaje) {
    leerCIUsuario(ciUsuario);
    if (ciUsuario[0] == '\0') {
        cantidadBoletos = 0;
        tipoViaje = '-';
        return;
    }

    cout << "Cantidad de boletos: ";
    while (!(cin >> cantidadBoletos) || cantidadBoletos <= 0) {
        if (cin.eof()) {
            cantidadBoletos = 0;
            tipoViaje = '-';
            return;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ingrese una cantidad mayor a 0: ";
    }

    cout << "Tipo de viaje (I = inicial Bs 3, T = transbordo Bs 2): ";
    cin >> tipoViaje;
    tipoViaje = (char)toupper((unsigned char)tipoViaje);
    while (tipoViaje != 'I' && tipoViaje != 'T') {
        if (cin.eof()) return;
        cout << "Tipo invalido. Ingrese I o T: ";
        cin >> tipoViaje;
        tipoViaje = (char)toupper((unsigned char)tipoViaje);
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

double calcularCostoCompra(int cantidadBoletos, char tipoViaje, const double tarifas[2]) {
    double tarifa = (tipoViaje == 'I') ? tarifas[0] : tarifas[1];
    return cantidadBoletos * tarifa;
}

bool validarCompra(const Usuario& usuario, int cantidadBoletos, char tipoViaje, const double tarifas[2]) {
    if (cantidadBoletos <= 0) return false;
    if (tipoViaje != 'I' && tipoViaje != 'T') return false;
    return usuario.saldo >= calcularCostoCompra(cantidadBoletos, tipoViaje, tarifas);
}

void comprarBoletos(vector<Usuario>& usuarios, vector<Transaccion>& transacciones, const double tarifas[2]) {
    if (transacciones.size() >= MAX_TRANSACCIONES) {
        cout << "Se alcanzo el limite de transacciones." << endl;
        return;
    }

    char ci[TAM_CI] = "";
    int cantidad = 0;
    char tipo = '-';
    leerDatosCompra(ci, cantidad, tipo);

    if (ci[0] == '\0') {
        cout << ERROR_CI << endl;
        return;
    }
    if (cantidad <= 0) {
        cout << "Datos de compra invalidos." << endl;
        return;
    }

    int pos = buscarUsuario(usuarios, ci);
    if (pos == -1) {
        cout << "El usuario no se encuentra registrado." << endl;
        return;
    }

    int dia = 0, mes = 0, anio = 0;
    leerFecha(dia, mes, anio);
    if (!validarFecha(dia, mes, anio)) {
        cout << "Fecha no valida. La compra fue cancelada." << endl;
        return;
    }

    if (!validarCompra(usuarios[pos], cantidad, tipo, tarifas)) {
        cout << "\nCompra rechazada: saldo insuficiente. Saldo actual: Bs "
             << fixed << setprecision(2) << usuarios[pos].saldo << "\n";
        return;
    }

    double costo = calcularCostoCompra(cantidad, tipo, tarifas);
    double tarifa = (tipo == 'I') ? tarifas[0] : tarifas[1];

    int codTrans = generarCodigoTransaccion(transacciones);
    Transaccion t = crearTransaccion(codTrans, ci, 'C', tipo, cantidad, tarifa,
                                     costo, dia, mes, anio);

    actualizarSaldo(usuarios[pos], costo, 'C');
    registrarTransaccion(transacciones, t);

    cout << "\nCompra realizada. Costo total: Bs " << fixed << setprecision(2) << costo
         << " | Nuevo saldo: Bs " << usuarios[pos].saldo << "\n";
}

// ================= VALIDACION DE FECHAS =================
bool esBisiesto(int anio) {
    if (anio % 400 == 0) return true;
    if (anio % 100 == 0) return false;
    if (anio % 4 == 0) return true;
    return false;
}

bool validarFecha(int dia, int mes, int anio) {
    if (anio <= 0 || mes < 1 || mes > 12 || dia < 1) return false;

    int diasMes = diasPorMes[mes - 1];
    if (mes == 2 && esBisiesto(anio)) diasMes = 29;

    return dia <= diasMes;
}

void leerFecha(int& dia, int& mes, int& anio) {
    dia = 0;
    mes = 0;
    anio = 0;

    int diaIngresado, mesIngresado, anioIngresado;
    cout << "Ingrese la fecha (DD/MM/AAAA): ";

    if (!(cin >> diaIngresado)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (cin.peek() == '/') cin.ignore();

    if (!(cin >> mesIngresado)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    if (cin.peek() == '/') cin.ignore();

    if (!(cin >> anioIngresado)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    dia = diaIngresado;
    mes = mesIngresado;
    anio = anioIngresado;
}

// ================= HISTORIAL =================
void consultarHistorial(const vector<Transaccion>& transacciones) {
    char ciUsuario[TAM_CI];
    leerCIUsuario(ciUsuario);
    if (ciUsuario[0] == '\0') {
        cout << ERROR_CI << endl;
        return;
    }
    mostrarHistorial(transacciones, ciUsuario);
}

void mostrarHistorial(const vector<Transaccion>& transacciones, const char ciUsuario[]) {
    bool encontrado = false;
    cout << "\n========== HISTORIAL DEL USUARIO " << ciUsuario << " ==========\n";

    for (int i = 0; i < (int)transacciones.size(); i++) {
        if (strcmp(transacciones[i].ciUsuario, ciUsuario) == 0) {
            encontrado = true;
            cout << "\nCodigo de transaccion: " << transacciones[i].codigoTransaccion;
            cout << "\nCI del usuario: " << transacciones[i].ciUsuario;

            if (transacciones[i].tipoOperacion == 'R') {
                cout << "\nOperacion: RECARGA";
            } else if (transacciones[i].tipoOperacion == 'C') {
                cout << "\nOperacion: COMPRA DE BOLETOS";
            }

            cout << "\nTipo de viaje: " << transacciones[i].tipoViaje;
            cout << "\nCantidad de boletos: " << transacciones[i].cantidadBoletos;
            cout << "\nTarifa aplicada: Bs " << fixed << setprecision(2) << transacciones[i].tarifaAplicada;
            cout << "\nMonto: Bs " << fixed << setprecision(2) << transacciones[i].monto;
            cout << "\nFecha: " << transacciones[i].dia << "/" << transacciones[i].mes << "/" << transacciones[i].anio;
            cout << "\n---------------------------------------------\n";
        }
    }

    if (!encontrado) {
        cout << "No existen transacciones para este usuario.\n";
    }
}

// ================= REPORTES =================
double calcularTotalVentas(const vector<Transaccion>& transacciones) {
    double total = 0;
    for (int i = 0; i < (int)transacciones.size(); i++) {
        if (transacciones[i].tipoOperacion == 'C') {
            total += transacciones[i].monto;
        }
    }
    return total;
}

void mostrarTotalVentas(double total) {
    cout << "\n========== TOTAL DE VENTAS ==========\n";
    cout << "Total vendido en boletos: Bs " << fixed << setprecision(2) << total << endl;
}

double calcularVentasFecha(const vector<Transaccion>& transacciones, int dia, int mes, int anio, int& cantidadBoletos) {
    double total = 0;
    cantidadBoletos = 0;

    for (int i = 0; i < (int)transacciones.size(); i++) {
        if (transacciones[i].tipoOperacion == 'C' &&
            transacciones[i].dia == dia &&
            transacciones[i].mes == mes &&
            transacciones[i].anio == anio) {
            total += transacciones[i].monto;
            cantidadBoletos += transacciones[i].cantidadBoletos;
        }
    }
    return total;
}

void mostrarReporteFecha(int dia, int mes, int anio, double total, int cantidadBoletos) {
    cout << "\n========== REPORTE DE VENTAS ==========\n";
    cout << "Fecha consultada: " << dia << "/" << mes << "/" << anio << endl;
    cout << "Cantidad de boletos vendidos: " << cantidadBoletos << endl;
    cout << "Monto total de ventas: Bs " << fixed << setprecision(2) << total << endl;
}

void reportarVentasFecha(const vector<Transaccion>& transacciones) {
    int dia, mes, anio;
    int cantidadBoletos = 0;

    cout << "\nIngrese la fecha que desea consultar.\n";
    leerFecha(dia, mes, anio);
    if (!validarFecha(dia, mes, anio)) {
        cout << "Fecha no valida. No se puede generar el reporte." << endl;
        return;
    }

    double total = calcularVentasFecha(transacciones, dia, mes, anio, cantidadBoletos);
    mostrarReporteFecha(dia, mes, anio, total, cantidadBoletos);
}
