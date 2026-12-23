/*
 * Dia 1, realizado mediante tablas hash.
 * Uso de ia: Google Gemini.
 * Tenia dudas sobre a cuanto inicializar la tabla asi que le pregunté a que valor deberia inicializarla.
 * Tambien queria pasar el fichero por comandos en lugar de asignar uno especifico en la programacion, y no me acordaba como hacerlo asi que le pregunte que debia implementar para pasarle un fichero por comandos.
 * Por ultimo que revisara mi codigo en busca de fallos graves y me dijo que hiciera algo por si entraban numeros negativos y que hiciera un rehash por si entravan mas valores de los que puse para la tabla, gemini me ayudo a corregir esos errores.
*/




#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

// Cada celda guarda un ID distinto, sus apariciones y si esta ocupada
struct Entrada {
    long long id;
    int cantidad;
    bool ocupado;
};

class TablaFrecuencias {
private:
    vector<Entrada> tabla;
    int tam;
    int ocupados;

    // Funcion hash por division, protegida por si llega algun ID negativo
    int obtenerIndice(long long id) {
        int idx = id % tam;
        return (idx < 0) ? idx + tam : idx;
    }

    // Direccionamiento abierto con sondeo lineal.
    // Siempre encuentra sitio porque el factor de carga no pasa de 0.5.
    int sondeoLineal(long long id) {
        int pos = obtenerIndice(id);
        while (tabla[pos].ocupado && tabla[pos].id != id) {
            pos = (pos + 1) % tam;
        }
        return pos;
    }

    // Amplia la tabla y reinserta los elementos cuando se supera el 50% de carga
    void rehash() {
        vector<Entrada> vieja = tabla;
        int tamAntiguo = tam;

        tam = tam * 2 + 1;
        tabla.assign(tam, {0, 0, false});

        for (int i = 0; i < tamAntiguo; i++) {
            if (vieja[i].ocupado) {
                int pos = sondeoLineal(vieja[i].id);
                tabla[pos] = vieja[i];
            }
        }
    }

public:
    TablaFrecuencias(int t) {
        tam = t;
        ocupados = 0;
        tabla.assign(tam, {0, 0, false});
    }

    // Inserta un ID nuevo o suma 1 si ya existia en la tabla
    void anadirId(long long id) {
        int pos = sondeoLineal(id);
        if (!tabla[pos].ocupado) {
            if ((ocupados + 1) * 2 > tam) {
                rehash();
                pos = sondeoLineal(id);
            }
            tabla[pos].id = id;
            tabla[pos].cantidad = 1;
            tabla[pos].ocupado = true;
            ocupados++;
        } else {
            tabla[pos].cantidad++;
        }
    }

    // Busca los 3 IDs mas frecuentes en un solo recorrido O(tam) sin ordenar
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

    // Busca los 3 IDs menos frecuentes en un solo recorrido O(tam) sin ordenar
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
    // Permite pasar el fichero por argumento o usar input.txt por defecto
    const char* nombreFichero = "input.txt";
    if (argc > 1) {
        nombreFichero = argv[1];
    }

    ifstream fichero(nombreFichero);
    if (!fichero.is_open()) {
        cout << "Error al abrir " << nombreFichero << endl;
        return 1;
    }

    TablaFrecuencias tf(5003); // Numero primo inicial

    long long id;
    while (fichero >> id) {
        tf.anadirId(id);
    }
    fichero.close();

    cout << "Parte 1 (mas repetidos): " << tf.productoMasRepetidos() << endl;
    cout << "Parte 2 (menos repetidos): " << tf.productoMenosRepetidos() << endl;

    return 0;
}
