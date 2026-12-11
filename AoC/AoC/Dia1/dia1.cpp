#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

struct Entrada {
    int id;
    int cantidad;
    bool ocupado;
};

int obtenerIndice(int id, int tam) {
    return id % tam;
}

int sondeoLineal(vector<Entrada>& tabla, int id, int tam) {
    int pos = obtenerIndice(id, tam);
    while (tabla[pos].ocupado && tabla[pos].id != id) {
        pos = (pos + 1) % tam;
    }
    return pos;
}

void anadirId(vector<Entrada>& tabla, int id, int tam) {
    int pos = sondeoLineal(tabla, id, tam);
    if (!tabla[pos].ocupado) {
        tabla[pos].id = id;
        tabla[pos].cantidad = 1;
        tabla[pos].ocupado = true;
    } else {
        tabla[pos].cantidad++;
    }
}

int calcularProducto(vector<Entrada>& tabla, int tam) {
    int id1 = 0, id2 = 0, id3 = 0;
    int max1 = 0, max2 = 0, max3 = 0;

    for (int i = 0; i < tam; i++) {
        if (tabla[i].ocupado) {
            if (tabla[i].cantidad > max1) {
                max3 = max2; id3 = id2;
                max2 = max1; id2 = id1;
                max1 = tabla[i].cantidad; id1 = tabla[i].id;
            } else if (tabla[i].cantidad > max2) {
                max3 = max2; id3 = id2;
                max2 = tabla[i].cantidad; id2 = tabla[i].id;
            } else if (tabla[i].cantidad > max3) {
                max3 = tabla[i].cantidad; id3 = tabla[i].id;
            }
        }
    }

    return id1 * id2 * id3;
}

int main() {
    ifstream fichero("input.txt");
    if (!fichero.is_open()) {
        cout << "Error al abrir input.txt" << endl;
        return 1;
    }

    int tam = 5003; // Número primo > 2n
    vector<Entrada> tabla(tam);
    for (int i = 0; i < tam; i++) {
        tabla[i].ocupado = false;
    }

    int id;
    while (fichero >> id) {
        anadirId(tabla, id, tam);
    }
    fichero.close();

    cout << "Resultado: " << calcularProducto(tabla, tam) << endl;

    return 0;
}
