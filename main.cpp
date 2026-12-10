#include <iostream>
#include <vector>
#include <cstring>
#include <fstream>

using namespace std; 
//registro de usuarios

struct Usuario {
    int codigo;
    char nombre[30];
    double saldo;
};

const int MAX_USUARIOS = 100;
const char archivo[] = "usuarios.dat";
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
void guardarUsuarios(vector<Usuario>& usuarios) {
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
void leerDatosUsuario(Usuario& usuario) {

    cout << "Ingrese codigo del usuario: ";
    cin >> usuario.codigo;
    cin.ignore();
    cout << "Ingrese nombre completo: ";
    cin.getline(usuario.nombre, 30);
}
bool existeUsuario(vector<Usuario>& usuarios, int codigo) {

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
    int contar= 0;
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
int main() {
    vector<Usuario> usuarios;
    cargarUsuarios(usuarios);
    registrarUsuario(usuarios);
    guardarUsuarios(usuarios);

    return 0;
}
