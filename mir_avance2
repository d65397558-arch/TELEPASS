bool esBisiesto(int anio){
    if (anio % 400 == 0){
        return true;
    } else if (anio % 100 == 0){
        return false;
    } else if (anio % 4 == 0){
        return true;
    }

    return false;
}

bool validarFecha(int dia, int mes, int anio){

    if (anio <= 0 || mes < 1 || mes > 12 || dia < 1){
        return false;
    }
    int diasMes;

    if (mes == 2){
        if (esBisiesto(anio)){
            diasMes = 29;
        } else {
            diasMes = 28;
        }
    } else if (mes == 4 || mes == 6 || mes == 9 || mes == 11) {
        diasMes = 30;
    } else {
        diasMes = 31;
    }

    if (dia > diasMes){
        return false;
    }

    return true;
}

void leerFecha(int &dia, int &mes, int &anio){

    do {
        cout << "Ingrese el dia: ";
        cin >> dia;

        cout << "Ingrese el mes: ";
        cin >> mes;

        cout << "Ingrese el anio: ";
        cin >> anio;

        if (!cin){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "\nEntrada incorrecta. Intente nuevamente.\n";
            continue;
        }

        if (!validarFecha(dia, mes, anio)){
            cout << "\nFecha no valida. Intente nuevamente.\n";
        }

    } while (!validarFecha(dia, mes, anio));
}

void consultarHistorial(const vector<Transaccion>& transacciones){

    if (transacciones.empty()){
        cout << "\nNo existen transacciones registradas.\n";
        return;
    }

    cout << "\n========== HISTORIAL DE TRANSACCIONES ==========\n";

    for (int i = 0; i < transacciones.size(); i++) {

        cout << "\nCodigo de transaccion: " << transacciones[i].codigoTransaccion;
        cout << "\nCodigo de usuario: " << transacciones[i].codigoUsuario;

        if (transacciones[i].tipoOperacion == 'R') {
            cout << "\nOperacion: RECARGA";
        }
        else if (transacciones[i].tipoOperacion == 'V') {
            cout << "\nOperacion: VENTA DE BOLETOS";
        }

        cout << "\nTipo de viaje: " << transacciones[i].tipoViaje;
        cout << "\nCantidad de boletos: " << transacciones[i].cantidadBoletos;
        cout << "\nTarifa aplicada: Bs " << transacciones[i].tarifaAplicada;
        cout << "\nMonto: Bs " << transacciones[i].monto;
        cout << "\nFecha: " << transacciones[i].dia << "/" << transacciones[i].mes << "/" << transacciones[i].anio;
        cout << "\n---------------------------------------------\n";
    }
}

double calcularTotalVentas(const vector<Transaccion>& transacciones){
    double total = 0;

    for (int i = 0; i < transacciones.size(); i++){
        if (transacciones[i].tipoOperacion == 'V'){
            total += transacciones[i].monto;
        }
    }

    return total;
}

void reporteVentasPorFecha(const vector<Transaccion>& transacciones){
    int dia, mes, anio;
    double total = 0;
    int cantidad = 0;

    cout << "\n========== REPORTE DE VENTAS ==========\n";

    leerFecha(dia, mes, anio);

    cout << "\nVentas correspondientes al " << dia << "/" << mes << "/" << anio << endl;

    for (int i = 0; i < transacciones.size(); i++){
        if (transacciones[i].tipoOperacion == 'V' && transacciones[i].dia == dia && transacciones[i].mes == mes && transacciones[i].anio == anio) {

            cout << "\nCodigo de transaccion: " << transacciones[i].codigoTransaccion;
            cout << "\nCodigo de usuario: " << transacciones[i].codigoUsuario;
            cout << "\nCantidad de boletos: " << transacciones[i].cantidadBoletos;
            cout << "\nMonto: Bs " << transacciones[i].monto;
            cout << "\n-----------------------------------\n";

            total += transacciones[i].monto;
            cantidad++;
        }
    }

    if (cantidad == 0){
        cout << "\nNo existen ventas registradas en esta fecha.\n";
    } else {
        cout << "\nCantidad de ventas: " << cantidad;
        cout << "\nTotal de ventas: Bs " << total << endl;
    }
}
