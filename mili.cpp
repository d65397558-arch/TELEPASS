// Busqueda recursiva, modificacion de usuarios, compra de boletos
// y actualizarSaldo()
// ----- Prototipos del Paquete A -----
void consultarUsuario(const vector<Usuario>& usuarios);
void leerCodigoUsuario(int& codigoUsuario);
int buscarUsuario(const vector<Usuario>& usuarios, int codigo);
int buscarUsuarioRecursivo(const vector<Usuario>& usuarios, int codigo, int posicion);
void mostrarUsuario(const Usuario& usuario);
void modificarUsuario(vector<Usuario>& usuarios);
void leerNuevosDatos(Usuario& usuario);
void comprarBoletos(vector<Usuario>& usuarios, vector<Transaccion>& transacciones, const double tarifas[2]);
void leerDatosCompra(int& codigoUsuario, int& cantidadBoletos, char& tipoViaje);
bool validarCompra(const Usuario& usuario, int cantidadBoletos, char tipoViaje, const double tarifas[2]);
double calcularCostoCompra(int cantidadBoletos, char tipoViaje, const double tarifas[2]);
void actualizarSaldo(Usuario& usuario, double monto, char tipoOperacion);

// ----- Prototipos de funciones de OTRAS personas que se usan aqui -----
void leerFecha(int& dia, int& mes, int& anio);                 // Paquete C
bool validarFecha(int dia, int mes, int anio);                 // Paquete C
int generarCodigoTransaccion(const vector<Transaccion>& transacciones);   // Paquete B
Transaccion crearTransaccion(int codigoTransaccion, int codigoUsuario, char tipoOperacion,
                             char tipoViaje, int cantidadBoletos, double tarifaAplicada,
                             double monto, int dia, int mes, int anio);   // Paquete B
void registrarTransaccion(vector<Transaccion>& transacciones, const Transaccion& transaccion); // Paquete B

// ===================== 1. BUSQUEDA =====================
void leerCodigoUsuario(int& codigoUsuario) {
    cout << "Ingrese el codigo del usuario: ";
    while (!(cin >> codigoUsuario)) {
        if (cin.eof()) { codigoUsuario = -1; return; }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ingrese un numero valido: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int buscarUsuarioRecursivo(const vector<Usuario>& usuarios, int codigo, int posicion) {
    if (posicion >= (int)usuarios.size()) {
        return -1;                       // caso base: no se encontro
    }
    if (usuarios[posicion].codigo == codigo) {
        return posicion;                 // caso base: encontrado
    }
    return buscarUsuarioRecursivo(usuarios, codigo, posicion + 1);
}

int buscarUsuario(const vector<Usuario>& usuarios, int codigo) {
    return buscarUsuarioRecursivo(usuarios, codigo, 0);
}

void mostrarUsuario(const Usuario& usuario) {
    cout << "Codigo: " << usuario.codigo
         << " | Nombre: " << usuario.nombre
         << " | Saldo: Bs " << fixed << setprecision(2) << usuario.saldo << "\n";
}

void consultarUsuario(const vector<Usuario>& usuarios) {
    int codigo;
    leerCodigoUsuario(codigo);
    int pos = buscarUsuario(usuarios, codigo);
    if (pos == -1) {
        cout << "\nEl usuario no se encuentra registrado.\n";
    } else {
        cout << "\nUsuario encontrado:\n";
        mostrarUsuario(usuarios[pos]);
    }
}

// ===================== 2. MODIFICACION =====================
void leerNuevosDatos(Usuario& usuario) {
    // Solo se permite cambiar el nombre: el codigo es unico y el saldo
    // solo cambia con recargas y compras.
    bool valido = false;
    while (!valido) {
        cout << "Nuevo nombre (max. 29 caracteres): ";
        cin.getline(usuario.nombre, 30);
        if (cin.eof()) { return; }
        if (cin.fail()) {                 // el nombre era mas largo que el limite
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
    int codigo;
    leerCodigoUsuario(codigo);
    int pos = buscarUsuario(usuarios, codigo);
    if (pos == -1) {
        cout << "\nEl usuario no se encuentra registrado.\n";
        return;
    }
    cout << "\nDatos actuales:\n";
    mostrarUsuario(usuarios[pos]);
    Usuario copia = usuarios[pos];        // se trabaja sobre una copia
    leerNuevosDatos(copia);
    usuarios[pos] = copia;
    cout << "\nUsuario modificado correctamente:\n";
    mostrarUsuario(usuarios[pos]);
}

// ===================== 3. COMPRA DE BOLETOS =====================
void leerDatosCompra(int& codigoUsuario, int& cantidadBoletos, char& tipoViaje) {
    leerCodigoUsuario(codigoUsuario);
    cout << "Cantidad de boletos: ";
    while (!(cin >> cantidadBoletos) || cantidadBoletos <= 0) {
        if (cin.eof()) { cantidadBoletos = 0; return; }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Ingrese una cantidad mayor a 0: ";
    }
    cout << "Tipo de viaje (I = inicial Bs 3, T = transbordo Bs 2): ";
    cin >> tipoViaje;
    tipoViaje = toupper(tipoViaje);
    while (tipoViaje != 'I' && tipoViaje != 'T') {
        if (cin.eof()) { return; }
        cout << "Tipo invalido. Ingrese I o T: ";
        cin >> tipoViaje;
        tipoViaje = toupper(tipoViaje);
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

double calcularCostoCompra(int cantidadBoletos, char tipoViaje, const double tarifas[2]) {
    double tarifa = (tipoViaje == 'I') ? tarifas[0] : tarifas[1];
    return cantidadBoletos * tarifa;
}

bool validarCompra(const Usuario& usuario, int cantidadBoletos, char tipoViaje, const double tarifas[2]) {
    if (cantidadBoletos <= 0) {
        return false;
    }
    if (tipoViaje != 'I' && tipoViaje != 'T') {
        return false;
    }
    return usuario.saldo >= calcularCostoCompra(cantidadBoletos, tipoViaje, tarifas);
}

void actualizarSaldo(Usuario& usuario, double monto, char tipoOperacion) {
    if (tipoOperacion == 'R') {
        usuario.saldo += monto;           // recarga: aumenta
    } else if (tipoOperacion == 'C') {
        usuario.saldo -= monto;           // compra: descuenta
    }
}

void comprarBoletos(vector<Usuario>& usuarios, vector<Transaccion>& transacciones, const double tarifas[2]) {
    int codigo, cantidad;
    char tipo;
    leerDatosCompra(codigo, cantidad, tipo);

    int pos = buscarUsuario(usuarios, codigo);
    if (pos == -1) {
        cout << "\nEl usuario no se encuentra registrado.\n";
        return;
    }

    int dia, mes, anio;
    cout << "Fecha de la operacion (dia mes anio): ";
    leerFecha(dia, mes, anio);
    while (!validarFecha(dia, mes, anio)) {
        cout << "Fecha invalida. Ingrese nuevamente (dia mes anio): ";
        leerFecha(dia, mes, anio);
    }

    if (!validarCompra(usuarios[pos], cantidad, tipo, tarifas)) {
        cout << "\nCompra rechazada: saldo insuficiente. Saldo actual: Bs "
             << fixed << setprecision(2) << usuarios[pos].saldo << "\n";
        return;
    }

    double costo = calcularCostoCompra(cantidad, tipo, tarifas);
    double tarifa = (tipo == 'I') ? tarifas[0] : tarifas[1];
    actualizarSaldo(usuarios[pos], costo, 'C');

    int codTrans = generarCodigoTransaccion(transacciones);
    Transaccion t = crearTransaccion(codTrans, codigo, 'C', tipo, cantidad, tarifa, costo, dia, mes, anio);
    registrarTransaccion(transacciones, t);

    cout << "\nCompra realizada. Costo total: Bs " << fixed << setprecision(2) << costo
         << " | Nuevo saldo: Bs " << usuarios[pos].saldo << "\n";
}
