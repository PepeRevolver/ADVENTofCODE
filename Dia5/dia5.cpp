int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Uso: " << argv[0] << " <archivo_input>" << endl;
        return 1;
    }

    FabricaRitmica fabrica;

    if (!fabrica.cargarDesdeFichero(argv[1])) {
        cout << "Error al abrir " << argv[1] << endl;
        return 1;
    }

    // Parte 1
    cout << "Parte 1 - Suma de los numeros alcanzables (max 3 pulsaciones): "
         << fabrica.sumaAlcanzablesConLimite(3) << endl;

    // Parte 2
    cout << "Parte 2 - Suma de los numeros alcanzables (max 4 digitos, sin limite de pulsaciones): "
         << fabrica.sumaAlcanzablesSinLimite(9999) << endl;

    return 0;
}