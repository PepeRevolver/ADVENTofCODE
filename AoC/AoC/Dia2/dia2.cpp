#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

string leerPrograma(string nombreFichero) {
    ifstream fichero(nombreFichero);
    if (!fichero.is_open()) {
        cout << "Error al abrir " << nombreFichero << endl;
        return "";
    }

    string programa = "";
    string linea;
    while (fichero >> linea) {
        programa += linea;
    }
    fichero.close();

    return programa;
}

int avanzarHastaColor(vector<char>& colores, int& posActual, char objetivo) {
    int pasos = 0;
    int totalColores = colores.size();

    do {
        posActual = (posActual + 1) % totalColores;
        pasos++;
    } while (colores[posActual] != objetivo);

    return pasos;
}

int calcularDistanciaTotal(string programa) {
    vector<char> colores = {'r', 'o', 'y', 'g', 'b', 'v'};
    int posActual = 0;
    int distanciaTotal = 0;

    int n = programa.size();
    for (int i = 0; i < n; i++) {
        distanciaTotal += avanzarHastaColor(colores, posActual, programa[i]);
    }

    return distanciaTotal;
}

int main() {
    string programa = leerPrograma("input.txt");
    if (programa == "") {
        return 1;
    }

    int resultado = calcularDistanciaTotal(programa);
    cout << "Resultado: " << resultado << endl;

    return 0;
}
