// TELEPASS - Servidor local para conectar HTML/CSS con el programa principal en C++.
// No modifica la logica del programa original: incluye sus funciones y las reutiliza.
// Compilacion en Windows con MinGW/MSYS2: g++ servidor/inicio_web.cpp -o ABRIR_TELEPASS.exe -static -lws2_32 -lshell32

#ifdef _WIN32
    #define NOMINMAX
    #include <winsock2.h>
    #include <windows.h>
    #include <shellapi.h>
    #include <direct.h>
#else
    #include <sys/types.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
    #include <sys/select.h>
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
// y telepass.cpp esta en la carpeta principal del proyecto.
#define main telepass_consola
#include "../telepass.cpp"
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

// Separa los campos enviados por el formulario: ci=...&nombre=...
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
    string ci, nombre, monto, cantidad, tipo, dia, mes, anio;

    it = campos.find("ci"); if (it != campos.end()) ci = it->second;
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
            return ci + "\n" + nombre + "\n";

        case 3: // Buscar usuario
        case 5: // Eliminar usuario
        case 8: // Consultar historial
            return ci + "\n";

        case 6: // Recargar saldo
            return ci + "\n" + monto + "\n" + fecha;

        case 7: // Comprar boletos
            return ci + "\n" + cantidad + "\n" + tipo + "\n" + fecha;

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
              << "Cache-Control: no-store\r\n" << "Connection: close\r\n\r\n";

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

// Este servidor se compila dentro de la subcarpeta servidor.
// Los datos se leen y guardan junto a telepass.cpp, incluso al iniciar desde otro directorio.
static bool carpetaProyecto() {
#ifdef _WIN32
    wchar_t ruta[32768];
    DWORD n = GetModuleFileNameW(NULL, ruta, 32768);
    if (!n || n >= 32768) return false;
    wstring exe(ruta);
    wstring base = exe.substr(0, exe.find_last_of(L"\\/"));
    if (_wchdir(base.c_str()) != 0) return false;
    if (!ifstream("telepass.cpp").good() && _wchdir(L"..") != 0) return false;
    if (!_wgetcwd(ruta, 32768)) return false;
    char texto[32768];
    if (WideCharToMultiByte(CP_OEMCP,0,ruta,-1,texto,sizeof(texto),NULL,NULL))
        cout << "Carpeta de datos: " << texto << endl;
#else
    char ruta[4096];
#ifdef __APPLE__
    uint32_t largoRuta = sizeof(ruta);
    if (_NSGetExecutablePath(ruta, &largoRuta) != 0) return false;
#else
    ssize_t n = readlink("/proc/self/exe", ruta, sizeof(ruta)-1);
    if (n <= 0 || n >= (ssize_t)sizeof(ruta)-1) return false;
    ruta[n] = 0;
#endif
    string exe(ruta);
    if (chdir(exe.substr(0,exe.rfind('/')).c_str()) != 0) return false;
    if (!ifstream("telepass.cpp").good() && chdir("..") != 0) return false;
    if (getcwd(ruta, sizeof(ruta))) cout << "Carpeta de datos: " << ruta << endl;
#endif
    return ifstream("telepass.cpp").good() && ifstream("web/index.html").good()
        && ifstream("web/styles.css").good();
}

// Para la recuperacion, detenerse si falta un archivo o hay registros incompletos.
static int cantidadEnDisco(const char* nombre, int tam, int maximo) {
    ifstream f(nombre, ios::binary);
    char marca[sizeof(FORMATO_CI)];
    if (!f.read(marca,sizeof(marca)) || memcmp(marca,FORMATO_CI,sizeof(marca))) {
        cout << "Falta, no se puede leer o tiene otro formato: " << nombre << endl;
        return -1;
    }
    f.seekg(0,ios::end);
    streamoff bytes = (streamoff)f.tellg() - (streamoff)sizeof(marca);
    if (!f || bytes < 0 || bytes % tam || bytes > tam * maximo) {
        cout << "Tamano incompatible: " << nombre << endl;
        return -1;
    }
    return (int)(bytes/tam);
}

// Espera datos en varias conexiones. Una conexion vacia del navegador
// no debe bloquear la solicitud siguiente.
static SOCKET siguienteCliente(SOCKET servidor) {
    static vector<SOCKET> pendientes;
    for (;;) {
        fd_set lectura;
        FD_ZERO(&lectura);
        FD_SET(servidor, &lectura);
        SOCKET mayor = servidor;
        for (size_t i=0; i<pendientes.size(); ++i) {
            FD_SET(pendientes[i], &lectura);
            if (pendientes[i]>mayor) mayor=pendientes[i];
        }
        timeval limite = {3,0};
        int listos = select((int)mayor+1,&lectura,NULL,NULL,&limite);
        if (listos <= 0) {
            for (size_t i=0;i<pendientes.size();++i) closesocket(pendientes[i]);
            pendientes.clear();
            continue;
        }
        for (size_t i=0;i<pendientes.size();++i) {
            SOCKET c=pendientes[i];
            if (FD_ISSET(c,&lectura)) {
                pendientes.erase(pendientes.begin()+i);
                return c;
            }
        }
        SOCKET c=accept(servidor,0,0);
        if (c==INVALID_SOCKET) continue;
#ifndef _WIN32
        if (c>=FD_SETSIZE) { closesocket(c); continue; }
#endif
        if (pendientes.size()>=32) closesocket(c);
        else pendientes.push_back(c);
    }
}

// Evita guardar una copia desactualizada si se detectan cambios externos.
static string copiaBinaria(const char* nombre) {
    ifstream archivo(nombre, ios::binary);
    ostringstream datos;
    datos << archivo.rdbuf();
    return datos.str();
}

int main(int argc, char** argv) {
    if (!carpetaProyecto()) {
        cout << "Compile y ejecute dentro de servidor. Revise la carpeta del proyecto." << endl;
        return 1;
    }
    if(argc==2 && string(argv[1])=="--consola") return telepass_consola();
    ifstream pruebaU(ARCHIVO_USUARIOS,ios::binary), pruebaT(ARCHIVO_TRANSACCIONES,ios::binary);
    if(!pruebaU && !pruebaT) {
        // Crear una pareja vacia solo en una carpeta sin archivos de datos.
#ifdef _WIN32
        if(GetFileAttributesA(ARCHIVO_USUARIOS)!=INVALID_FILE_ATTRIBUTES || GetLastError()!=ERROR_FILE_NOT_FOUND) return 1;
        if(GetFileAttributesA(ARCHIVO_TRANSACCIONES)!=INVALID_FILE_ATTRIBUTES || GetLastError()!=ERROR_FILE_NOT_FOUND) return 1;
#else
        if(access(ARCHIVO_USUARIOS,F_OK)==0 || access(ARCHIVO_TRANSACCIONES,F_OK)==0) return 1;
#endif
        guardarArchivos(usuarios,transacciones);
    }
    pruebaU.close(); pruebaT.close();
    int nu=cantidadEnDisco(ARCHIVO_USUARIOS,sizeof(Usuario),MAX_USUARIOS);
    int nt=cantidadEnDisco(ARCHIVO_TRANSACCIONES,sizeof(Transaccion),MAX_TRANSACCIONES);
    if (nu<0 || nt<0) return 1;

#ifdef _WIN32
    WSADATA datosWinsock;
    if (WSAStartup(MAKEWORD(2, 2), &datosWinsock) != 0) {
        cout << "No se pudo iniciar Winsock." << endl;
        return 1;
    }
#endif

    // Recupera los archivos binarios al iniciar, usando la funcion original.
    cargarArchivos(usuarios, transacciones);
    if (!archivosCompatibles || (int)usuarios.size()!=nu || (int)transacciones.size()!=nt) return 1;
    if (leerArchivoWeb("index.html").empty() || leerArchivoWeb("styles.css").empty()) {
        cout << "No se encontro la carpeta web. Ejecute desde la carpeta TELEPASS." << endl;
        return 1;
    }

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
    setsockopt(servidor, SOL_SOCKET, SO_EXCLUSIVEADDRUSE,
               reinterpret_cast<const char*>(&reutilizar), sizeof(reutilizar));
#else
    setsockopt(servidor, SOL_SOCKET, SO_REUSEADDR, &reutilizar, sizeof(reutilizar));
#endif

    sockaddr_in direccion;
    memset(&direccion, 0, sizeof(direccion));
    direccion.sin_family = AF_INET;
    direccion.sin_addr.s_addr = inet_addr("127.0.0.1");
    direccion.sin_port = htons(8081);

    if (bind(servidor, reinterpret_cast<sockaddr*>(&direccion), sizeof(direccion)) != 0) {
        cout << "No se pudo utilizar el puerto 8081. Cierre otras copias de TELEPASS." << endl;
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

    cout << "TELEPASS listo. Abra http://127.0.0.1:8081/ y mantenga esta ventana abierta." << endl;
#ifdef _WIN32
    ShellExecuteW(NULL,L"open",L"http://127.0.0.1:8081/",NULL,NULL,SW_SHOWNORMAL);
#else
    signal(SIGPIPE,SIG_IGN);
#endif
    bool listado = false;
    string ultimoResultado;
    bool seguir = true;
    while (seguir) {
        SOCKET cliente = siguienteCliente(servidor);
        if (cliente == INVALID_SOCKET) continue;

        #ifdef _WIN32
        DWORD espera = 2000;
#else
        timeval espera = {2, 0};
#endif
        setsockopt(cliente, SOL_SOCKET, SO_RCVTIMEO, (const char*)&espera, sizeof(espera));
        string cabecera, cuerpo;
        if (leerPeticion(cliente, cabecera, cuerpo)) {
            istringstream primeraLinea(cabecera);
            string metodo, ruta;
            primeraLinea >> metodo >> ruta;

            // Recargar los archivos al consultar o enviar un formulario.
            bool refrescar = metodo == "GET" && (ruta=="/usuarios" || (ruta == "/resultado" && listado));
            bool datosOK = true;
            string inicioU, inicioT;
            if (metodo == "POST" || refrescar) {
                inicioU = copiaBinaria(ARCHIVO_USUARIOS);
                inicioT = copiaBinaria(ARCHIVO_TRANSACCIONES);
                nu = cantidadEnDisco(ARCHIVO_USUARIOS,sizeof(Usuario),MAX_USUARIOS);
                nt = cantidadEnDisco(ARCHIVO_TRANSACCIONES,sizeof(Transaccion),MAX_TRANSACCIONES);
                datosOK = nu >= 0 && nt >= 0;
                if (datosOK) {
                    cargarArchivos(usuarios,transacciones);
                    datosOK = archivosCompatibles && (int)usuarios.size()==nu &&
                        (int)transacciones.size()==nt &&
                        inicioU==copiaBinaria(ARCHIVO_USUARIOS) &&
                        inicioT==copiaBinaria(ARCHIVO_TRANSACCIONES);
                }
            }
            if (!datosOK) {
                responder(cliente,"text/plain","Revise los dos archivos de datos. Si la consola esta guardando, espere y vuelva a consultar.");
            } else if (metodo=="GET" && ruta=="/usuarios") {
                responder(cliente,"text/html",pagina("<section id='resultado'><h2>Usuarios registrados</h2><pre>"+esc(ejecutar(2,""))+"</pre></section>"));
            } else if (metodo == "GET" && ruta == "/resultado") {
                if (listado) ultimoResultado = "<section id='resultado'><h2>Listar usuarios</h2><pre>" + esc(ejecutar(2,"")) + "</pre></section>";
                responder(cliente, "text/html", pagina(ultimoResultado));
            } else if (metodo == "GET" && ruta == "/") {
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
                int opcion = -1;
                if (ruta == "/operacion/10") opcion = 10;
                else if (ruta.size() == 12 && isdigit((unsigned char)ruta[11]))
                    opcion = ruta[11] - '0';
                if (opcion < 0 || opcion > 10) {
                    responder(cliente, "text/plain", "Operacion no valida", "400 Bad Request");
                } else {
                    map<string, string> campos = leerCampos(cuerpo);
                    string salida;
                    listado = opcion == 2;
                    if ((opcion == 1 || opcion == 4) &&
                        (campos["nombre"].find_first_not_of(" \t") == string::npos || campos["nombre"].size() > 29))
                        salida = "Ingrese un nombre de hasta 29 bytes. Las letras con tilde pueden ocupar dos.";
                    else if (opcion == 0) salida = "Servidor cerrado. Los cambios web se guardan en cada operacion.";
                    else salida = ejecutar(opcion, entradaPara(opcion, campos));
                    // Solo guardar operaciones que realmente modificaron los vectores.
                    bool cambio = nu != (int)usuarios.size() || nt != (int)transacciones.size();
                    if (opcion == 4 && !cambio && nu > 0)
                        cambio = memcmp(&usuarios[0], inicioU.data()+sizeof(FORMATO_CI),
                                        nu*sizeof(Usuario)) != 0;
                    if (cambio && opcion != 0) {
                        if (inicioU != copiaBinaria(ARCHIVO_USUARIOS) ||
                            inicioT != copiaBinaria(ARCHIVO_TRANSACCIONES))
                            salida = "Los archivos cambiaron. Operacion cancelada. Vuelva a consultar.";
                        else {
                            string aviso = ejecutar(0,"");
                            if (aviso.find("Usuarios guardados correctamente") == string::npos ||
                                aviso.find("Transacciones guardadas correctamente") == string::npos)
                                salida = "Error al guardar. Revise los archivos.\n" + aviso;
                            else salida += "\nCambios guardados.";
                        }
                    }
                    string contenido = "<pre>" + esc(salida) + "</pre>";

                    bool guardado = opcion == 0;
                    if (guardado) {
                        string cierre = "<!doctype html><html lang='es'><meta charset='utf-8'>"
                            "<title>TELEPASS</title><style>" + leerArchivoWeb("styles.css") +
                            "</style><main><section><h2>TELEPASS Â· Grupo Spupys</h2>" +
                            contenido + "<p>Puede cerrar esta ventana.</p></section></main></html>";
                        responder(cliente, "text/html", cierre);
                        seguir = false;
                    } else {
                        ultimoResultado = string("<section id=\"resultado\"><h2>") +
                            TITULOS[opcion] + "</h2>" + contenido + "</section>";
                        // Recargar la pagina no debe repetir compras ni recargas.
                        responder(cliente, "text/plain", "", "303 See Other\r\nLocation: /resultado#resultado");
                    }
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
