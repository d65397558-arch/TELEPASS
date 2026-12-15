// TELEPASS - Servidor local para conectar HTML/CSS con el programa principal en C++.
// No modifica la logica del programa original: incluye sus funciones y las reutiliza.
// Compilacion en Windows con MinGW/MSYS2: g++ servidor/telepass_web.cpp -o TELEPASS_Web.exe -lws2_32

#ifdef _WIN32
    #define NOMINMAX
    #include <winsock2.h>
#else
    #include <sys/types.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    typedef int SOCKET;
    #define closesocket close
    #define INVALID_SOCKET (-1)
#endif

#include <iostream>
#include <vector>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <limits>
#include <cctype>
#include <map>
#include <sstream>
#include <string>
#include <cstdlib>

using namespace std;

// Se renombra el main original para evitar dos funciones main().
// Este include supone que telepass_web.cpp esta dentro de la carpeta servidor
// y TELEPASS_Final_Avance1_2_3.cpp esta en la carpeta principal del proyecto.
#define main telepass_consola
#include "../TELEPASS_Final_Avance1_2_3.cpp"
#undef main

static vector<Usuario> usuarios;
static vector<Transaccion> transacciones;
static const double tarifas[2] = {3.00, 2.00};

static const char* TITULOS[11] = {
    "Salir",
    "Registrar usuario",
    "Listar usuarios",
    "Buscar usuario",
    "Modificar usuario",
    "Eliminar usuario",
    "Recargar saldo",
    "Comprar boletos",
    "Consultar historial",
    "Calcular total de ventas",
    "Reportar ventas por fecha"
};

// Convierte caracteres especiales para mostrarlos de forma segura en HTML.
static string esc(const string& texto) {
    string resultado;
    for (size_t i = 0; i < texto.size(); i++) {
        if (texto[i] == '&') resultado += "&amp;";
        else if (texto[i] == '<') resultado += "&lt;";
        else if (texto[i] == '>') resultado += "&gt;";
        else resultado += texto[i];
    }
    return resultado;
}

// Decodifica los datos enviados por los formularios HTML.
static string decodificar(const string& texto) {
    string resultado;
    for (size_t i = 0; i < texto.size(); i++) {
        if (texto[i] == '+') {
            resultado += ' ';
        } else if (texto[i] == '%' && i + 2 < texto.size()) {
            char hexadecimal[3];
            hexadecimal[0] = texto[i + 1];
            hexadecimal[1] = texto[i + 2];
            hexadecimal[2] = '\0';
            char* fin = 0;
            long valor = strtol(hexadecimal, &fin, 16);
            if (fin != hexadecimal && *fin == '\0') {
                resultado += static_cast<char>(valor);
                i += 2;
            } else {
                resultado += texto[i];
            }
        } else {
            resultado += texto[i];
        }
    }

    // Evita saltos de linea dentro de los datos de un formulario.
    for (size_t i = 0; i < resultado.size(); i++) {
        if (resultado[i] == '\n' || resultado[i] == '\r') {
            resultado[i] = ' ';
        }
    }
    return resultado;
}

// Separa los campos enviados por el formulario: codigo=...&nombre=...
static map<string, string> leerCampos(const string& cuerpo) {
    map<string, string> campos;
    size_t posicion = 0;

    while (posicion < cuerpo.size()) {
        size_t fin = cuerpo.find('&', posicion);
        if (fin == string::npos) fin = cuerpo.size();

        string par = cuerpo.substr(posicion, fin - posicion);
        size_t igual = par.find('=');
        if (igual != string::npos) {
            string nombre = decodificar(par.substr(0, igual));
            string valor = decodificar(par.substr(igual + 1));
            campos[nombre] = valor;
        }
        posicion = fin + 1;
    }
    return campos;
}

// Prepara los datos en el mismo orden en que los solicita el programa original.
static string entradaPara(int opcion, const map<string, string>& campos) {
    map<string, string>::const_iterator it;
    string codigo, nombre, monto, cantidad, tipo, dia, mes, anio;

    it = campos.find("codigo"); if (it != campos.end()) codigo = it->second;
    it = campos.find("nombre"); if (it != campos.end()) nombre = it->second;
    it = campos.find("monto"); if (it != campos.end()) monto = it->second;
    it = campos.find("cantidad"); if (it != campos.end()) cantidad = it->second;
    it = campos.find("tipo"); if (it != campos.end()) tipo = it->second;
    it = campos.find("dia"); if (it != campos.end()) dia = it->second;
    it = campos.find("mes"); if (it != campos.end()) mes = it->second;
    it = campos.find("anio"); if (it != campos.end()) anio = it->second;

    // leerFecha() del programa principal espera DD/MM/AAAA.
    string fecha = dia + "/" + mes + "/" + anio + "\n";

    switch (opcion) {
        case 1: // Registrar usuario
        case 4: // Modificar usuario
            return codigo + "\n" + nombre + "\n";

        case 3: // Buscar usuario
        case 5: // Eliminar usuario
        case 8: // Consultar historial
            return codigo + "\n";

        case 6: // Recargar saldo
            return codigo + "\n" + monto + "\n" + fecha;

        case 7: // Comprar boletos
            return codigo + "\n" + cantidad + "\n" + tipo + "\n" + fecha;

        case 10: // Reportar ventas por fecha
            return fecha;

        default:
            return "";
    }
}

// Ejecuta los modulos originales, redirigiendo temporalmente cin y cout.
static string ejecutar(int opcion, const string& entrada) {
    istringstream entradaSimulada(entrada);
    ostringstream salidaCapturada;

    streambuf* entradaAnterior = cin.rdbuf(entradaSimulada.rdbuf());
    streambuf* salidaAnterior = cout.rdbuf(salidaCapturada.rdbuf());

    if (opcion == 0) {
        guardarArchivos(usuarios, transacciones);
    } else if (opcion >= 1 && opcion <= 5) {
        gestionarModuloUsuarios(opcion, usuarios, transacciones);
    } else if (opcion >= 6 && opcion <= 8) {
        gestionarModuloOperaciones(opcion, usuarios, transacciones, tarifas);
    } else if (opcion == 9 || opcion == 10) {
        gestionarModuloReportes(opcion, transacciones);
    }

    cout.flush();
    cin.rdbuf(entradaAnterior);
    cout.rdbuf(salidaAnterior);

    return salidaCapturada.str();
}

// Lee index.html o styles.css desde la carpeta web.
static string leerArchivoWeb(const string& nombre) {
    const char* rutas[] = {"web/", "../web/", "../../web/"};

    for (int i = 0; i < 3; i++) {
        ifstream archivo((string(rutas[i]) + nombre).c_str(), ios::binary);
        if (archivo) {
            ostringstream contenido;
            contenido << archivo.rdbuf();
            return contenido.str();
        }
    }
    return "";
}

// Inserta el resultado en el marcador del HTML.
static string pagina(const string& resultado) {
    string html = leerArchivoWeb("index.html");
    if (html.empty()) {
        return "No se encontro web/index.html. Verifique la carpeta web.";
    }

    const string marcador = "<!--RESULTADO-->";
    size_t posicion = html.find(marcador);

    if (posicion != string::npos) {
        html.replace(posicion, marcador.size(), resultado);
    } else if (!resultado.empty()) {
        // Alternativa si el marcador no esta: inserta el resultado antes de </main>.
        posicion = html.find("</main>");
        if (posicion != string::npos) {
            html.insert(posicion, resultado);
        }
    }
    return html;
}

// Envia una respuesta HTTP completa.
static void responder(SOCKET cliente, const string& tipo, const string& cuerpo,
                      const string& estado = "200 OK") {
    ostringstream respuesta;
    respuesta << "HTTP/1.1 " << estado << "\r\n"
              << "Content-Type: " << tipo << "; charset=utf-8\r\n"
              << "Content-Length: " << cuerpo.size() << "\r\n"
              << "Connection: close\r\n\r\n";

    string datos = respuesta.str() + cuerpo;
    size_t enviados = 0;

    while (enviados < datos.size()) {
        int cantidad = send(cliente, datos.c_str() + enviados,
                            static_cast<int>(datos.size() - enviados), 0);
        if (cantidad <= 0) break;
        enviados += static_cast<size_t>(cantidad);
    }
}

// Lee encabezados y cuerpo de una solicitud HTTP.
static bool leerPeticion(SOCKET cliente, string& cabecera, string& cuerpo) {
    string datos;
    char buffer[2048];
    size_t finCabecera = string::npos;

    while ((finCabecera = datos.find("\r\n\r\n")) == string::npos) {
        int recibidos = recv(cliente, buffer, sizeof(buffer), 0);
        if (recibidos <= 0) return false;
        datos.append(buffer, static_cast<size_t>(recibidos));
        if (datos.size() > 65536) return false;
    }

    cabecera = datos.substr(0, finCabecera);
    cuerpo = datos.substr(finCabecera + 4);

    string minuscula = cabecera;
    for (size_t i = 0; i < minuscula.size(); i++) {
        minuscula[i] = static_cast<char>(tolower(static_cast<unsigned char>(minuscula[i])));
    }

    size_t posicionLargo = minuscula.find("content-length:");
    size_t largo = 0;
    if (posicionLargo != string::npos) {
        largo = static_cast<size_t>(atoi(minuscula.c_str() + posicionLargo + 15));
    }

    // Limite razonable para formularios de este proyecto.
    if (largo > 65536) return false;

    while (cuerpo.size() < largo) {
        int recibidos = recv(cliente, buffer, sizeof(buffer), 0);
        if (recibidos <= 0) return false;
        cuerpo.append(buffer, static_cast<size_t>(recibidos));
    }

    if (cuerpo.size() > largo) cuerpo.resize(largo);
    return true;
}

int main() {
#ifdef _WIN32
    WSADATA datosWinsock;
    if (WSAStartup(MAKEWORD(2, 2), &datosWinsock) != 0) {
        cout << "No se pudo iniciar Winsock." << endl;
        return 1;
    }
#endif

    // Recupera los archivos binarios al iniciar, usando la funcion original.
    cargarArchivos(usuarios, transacciones);

    SOCKET servidor = socket(AF_INET, SOCK_STREAM, 0);
    if (servidor == INVALID_SOCKET) {
        cout << "No se pudo crear el servidor." << endl;
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    int reutilizar = 1;
#ifdef _WIN32
    setsockopt(servidor, SOL_SOCKET, SO_REUSEADDR,
               reinterpret_cast<const char*>(&reutilizar), sizeof(reutilizar));
#else
    setsockopt(servidor, SOL_SOCKET, SO_REUSEADDR, &reutilizar, sizeof(reutilizar));
#endif

    sockaddr_in direccion;
    memset(&direccion, 0, sizeof(direccion));
    direccion.sin_family = AF_INET;
    direccion.sin_addr.s_addr = inet_addr("127.0.0.1");
    direccion.sin_port = htons(8080);

    if (bind(servidor, reinterpret_cast<sockaddr*>(&direccion), sizeof(direccion)) != 0) {
        cout << "No se pudo utilizar el puerto 8080. Cierre otras copias de TELEPASS." << endl;
        closesocket(servidor);
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    if (listen(servidor, 5) != 0) {
        cout << "No se pudo iniciar la escucha del servidor." << endl;
        closesocket(servidor);
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    cout << "TELEPASS listo. Abra http://localhost:8080 en el navegador." << endl;
    cout << "Para guardar los datos y cerrar, utilice la opcion 0. Salir." << endl;

    bool seguir = true;
    while (seguir) {
        SOCKET cliente = accept(servidor, 0, 0);
        if (cliente == INVALID_SOCKET) continue;

        string cabecera, cuerpo;
        if (leerPeticion(cliente, cabecera, cuerpo)) {
            istringstream primeraLinea(cabecera);
            string metodo, ruta;
            primeraLinea >> metodo >> ruta;

            if (metodo == "GET" && ruta == "/") {
                string html = pagina("");
                responder(cliente, "text/html", html);

            } else if (metodo == "GET" && ruta == "/styles.css") {
                string css = leerArchivoWeb("styles.css");
                if (css.empty()) {
                    responder(cliente, "text/plain", "No se encontro web/styles.css", "404 Not Found");
                } else {
                    responder(cliente, "text/css", css);
                }

            } else if (metodo == "POST" && ruta.compare(0, 11, "/operacion/") == 0) {
                int opcion = atoi(ruta.c_str() + 11);
                if (opcion < 0 || opcion > 10) {
                    responder(cliente, "text/plain", "Operacion no valida", "400 Bad Request");
                } else {
                    map<string, string> campos = leerCampos(cuerpo);
                    string salida = ejecutar(opcion, entradaPara(opcion, campos));
                    string contenido = "<pre>" + esc(salida) + "</pre>";

                    if (opcion == 0) {
                        contenido += "<p>Los datos fueron guardados. Puede cerrar esta ventana.</p>";
                    }

                    string resultado = "<section id=\"resultado\"><h2>Resultado: ";
                    resultado += TITULOS[opcion];
                    resultado += "</h2>" + contenido + "</section>";

                    responder(cliente, "text/html", pagina(resultado));

                    // La opcion 0 guarda ambos archivos y finaliza el servidor.
                    if (opcion == 0) seguir = false;
                }

            } else {
                responder(cliente, "text/plain", "Recurso no encontrado", "404 Not Found");
            }
        }

        closesocket(cliente);
    }

    closesocket(servidor);
#ifdef _WIN32
    WSACleanup();
#endif
    cout << "TELEPASS se cerro correctamente." << endl;
    return 0;
}
