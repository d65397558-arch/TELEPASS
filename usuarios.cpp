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

    for (int i = 0; i < usuarios.size(); i++){
        cout << usuarios[i].codigo << "\t\t" << usuarios[i].nombre << "\t\t" << "Bs " << usuarios[i].saldo << endl;
        totalSaldo += usuarios[i].saldo;
    }

    cout << "--------------------------------------------------------\n";
    cout << "\nRESUMEN DE USUARIOS\n";
    cout << "Cantidad de usuarios registrados: " << usuarios.size() << endl;
    cout << "Saldo total de los usuarios: Bs " << totalSaldo << endl;
    cout << "\n========================================================\n";
}
