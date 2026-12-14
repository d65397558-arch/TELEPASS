void cargarArchivos(vector<Usuario>& usuarios, vector<Transaccion>& transacciones){
    ifstream archivoTransacciones("transacciones.dat", ios::binary);

    if (!archivoTransacciones){
        return;
    }
    Transaccion transaccion;
    transacciones.clear();

    while (archivoTransacciones.read((char*)&transaccion, sizeof(Transaccion))){
        transacciones.push_back(transaccion);
    }
    archivoTransacciones.close();
}


void guardarArchivos(const vector<Usuario>& usuarios, const vector<Transaccion>& transacciones){
    ofstream archivoTransacciones("transacciones.dat", ios::binary | ios::trunc);

    if (!archivoTransacciones){
        cout << "Error al guardar las transacciones." << endl;
        return;
    }

    for (int i = 0; i < transacciones.size(); i++){
        archivoTransacciones.write((char*)&transacciones[i], sizeof(Transaccion));
    }
    archivoTransacciones.close();
    cout << "Transacciones guardadas correctamente." << endl;
}
