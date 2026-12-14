
bool tieneTransacciones(const vector<Transaccion>& transacciones, int codigoUsuario) {

    for (int i = 0; i < (int)transacciones.size(); i++) {

        if (transacciones[i].codigoUsuario == codigoUsuario) {
            return true;
        }
    }

    return false;
}

void eliminarUsuario(vector<Usuario>& usuarios, const vector<Transaccion>& transacciones) {

    int codigoUsuario;

    leerCodigoUsuario(codigoUsuario);

    if (codigoUsuario <= 0) {
        cout << "Codigo invalido." << endl;
        return;
    }

    int posicion = buscarUsuario(usuarios, codigoUsuario);

    if (posicion == -1) {
        cout << "El usuario no se encuentra registrado." << endl;
        return;
    }

    if (tieneTransacciones(transacciones, codigoUsuario)) {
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

void leerDatosRecarga(int& codigoUsuario, double& monto) {

    cout << "Ingrese codigo del usuario: ";

    if (!(cin >> codigoUsuario)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        codigoUsuario = 0;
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

    if (monto > 0) {
        return true;
    }

    return false;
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

Transaccion crearTransaccion(int codigoTransaccion, int codigoUsuario,
                             char tipoOperacion, char tipoViaje,
                             int cantidadBoletos, double tarifaAplicada,
                             double monto, int dia, int mes, int anio) {

    Transaccion nueva;

    nueva.codigoTransaccion = codigoTransaccion;
    nueva.codigoUsuario = codigoUsuario;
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

void registrarTransaccion(vector<Transaccion>& transacciones,
                          const Transaccion& transaccion) {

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

    int codigoUsuario = 0;
    double monto = 0;

    leerDatosRecarga(codigoUsuario, monto);

    if (codigoUsuario <= 0) {
        cout << "El codigo debe ser mayor que cero." << endl;
        return;
    }

    if (!validarRecarga(monto)) {
        cout << "El monto debe ser mayor que cero." << endl;
        return;
    }

    int posicion = buscarUsuario(usuarios, codigoUsuario);

    if (posicion == -1) {
        cout << "El usuario no se encuentra registrado." << endl;
        return;
    }

    int dia = 0, mes = 0, anio = 0;

    leerFecha(dia, mes, anio);

    if (!validarFecha(dia, mes, anio)) {
        cout << "La fecha ingresada no es valida." << endl;
        return;
    }

    int codigoTransaccion = generarCodigoTransaccion(transacciones);

    Transaccion nueva = crearTransaccion(
        codigoTransaccion,
        codigoUsuario,
        'R',
        '-',
        0,
        0.0,
        monto,
        dia,
        mes,
        anio
    );

    actualizarSaldo(usuarios[posicion], monto, 'R');

    registrarTransaccion(transacciones, nueva);

    cout << "\n====================================" << endl;
    cout << "       RECARGA REALIZADA" << endl;
    cout << "====================================" << endl;

    cout << "Codigo de usuario: " << codigoUsuario << endl;
    cout << "Codigo de transaccion: " << nueva.codigoTransaccion << endl;
    cout << "Monto recargado: Bs " << monto << endl;
    cout << "Nuevo saldo: Bs " << usuarios[posicion].saldo << endl;
}
