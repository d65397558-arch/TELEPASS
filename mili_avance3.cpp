// Validacion de fechas: diasPorMes, esBisiesto, validarFecha, leerFecha 
// ----- Arreglo estatico (dias de cada mes en un año comun) -----
const int diasPorMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
// ----- Prototipos del Paquete C -----
bool esBisiesto(int anio);
bool validarFecha(int dia, int mes, int anio);
void leerFecha(int& dia, int& mes, int& anio);
void leerFechaValida(int& dia, int& mes, int& anio);   // opcional, ver nota
 
bool esBisiesto(int anio) {
    if (anio % 400 == 0) {
        return true;
    }
    if (anio % 100 == 0) {
        return false;
    }
    return anio % 4 == 0;
}
 
bool validarFecha(int dia, int mes, int anio) {
    if (mes < 1 || mes > 12) {
        return false;
    }
    if (dia < 1 || anio < 1) {
        return false;
    }
    int dias = diasPorMes[mes - 1];
    if (mes == 2 && esBisiesto(anio)) {
        dias = 29;
    }
    return dia <= dias;
}
 
// Lee la fecha como "24 11 2026" o "24/11/2026".
// Si el usuario escribe letras u otro formato, devuelve 0 0 0,
// que validarFecha() rechaza, y el programa vuelve a pedir la fecha.
void leerFecha(int& dia, int& mes, int& anio) {
    dia = mes = anio = 0;
    int d, m, a;
    if (!(cin >> d)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    if (cin.peek() == '/') { cin.ignore(); }
    if (!(cin >> m)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    if (cin.peek() == '/') { cin.ignore(); }
    if (!(cin >> a)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    dia = d; mes = m; anio = a;
}
 
// Pide la fecha hasta que sea valida. Sirve para recargas, compras y reportes.
void leerFechaValida(int& dia, int& mes, int& anio) {
    cout << "Fecha (DD/MM/AAAA): ";
    leerFecha(dia, mes, anio);
    while (!validarFecha(dia, mes, anio)) {
        cout << "Fecha invalida. Ingrese nuevamente (DD/MM/AAAA): ";
        leerFecha(dia, mes, anio);
    }
}
 
