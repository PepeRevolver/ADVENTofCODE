#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

struct Entrada {
    long long id;
    int cantidad;
    bool ocupado;
};

class TablaFrecuencias {
private:
    vector<Entrada> tabla;
    int tam;

    int obtenerIndice(long long id) {
        return id % tam;
    }

    int sondeoLineal(long long id) {
        int pos = obtenerIndice(id);
        while (tabla[pos].ocupado && tabla[pos].id != id) {
            pos = (pos + 1) % tam;
        }
        return pos;
    }

public:
    TablaFrecuencias(int t) {
        tam = t;
        tabla.resize(tam);
        for (int i = 0; i < tam; i++) {
            tabla[i].ocupado = false;
        }
    }

    void anadirId(long long id) {
        int pos = sondeoLineal(id);
        if (!tabla[pos].ocupado) {
            tabla[pos].id = id;
            tabla[pos].cantidad = 1;
            tabla[pos].ocupado = true;
        } else {
            tabla[pos].cantidad++;
        }
    }

    long long productoMasRepetidos() {
        long long id1 = 0, id2 = 0, id3 = 0;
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

    long long productoMenosRepetidos() {
        long long id1 = 0, id2 = 0, id3 = 0;
        int min1 = 0, min2 = 0, min3 = 0;

        for (int i = 0; i < tam; i++) {
            if (tabla[i].ocupado) {
                if (min1 == 0 || tabla[i].cantidad < min1) {
                    min3 = min2; id3 = id2;
                    min2 = min1; id2 = id1;
                    min1 = tabla[i].cantidad; id1 = tabla[i].id;
                } else if (min2 == 0 || tabla[i].cantidad < min2) {
                    min3 = min2; id3 = id2;
                    min2 = tabla[i].cantidad; id2 = tabla[i].id;
                } else if (min3 == 0 || tabla[i].cantidad < min3) {
                    min3 = tabla[i].cantidad; id3 = tabla[i].id;
                }
            }
        }

        return id1 * id2 * id3;
    }
};

int main(int argc, char* argv[]) {
    const char* nombreFichero = "input.txt";
    if (argc > 1) {
        nombreFichero = argv[1];
    }

    ifstream fichero(nombreFichero);
    if (!fichero.is_open()) {
        cout << "Error al abrir " << nombreFichero << endl;
        return 1;
    }

    TablaFrecuencias tf(5003); // Numero primo > 2n

    long long id;
    while (fichero >> id) {
        tf.anadirId(id);
    }
    fichero.close();

    cout << "Parte 1 (mas repetidos): " << tf.productoMasRepetidos() << endl;
    cout << "Parte 2 (menos repetidos): " << tf.productoMenosRepetidos() << endl;

    return 0;
}
