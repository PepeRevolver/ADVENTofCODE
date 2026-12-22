#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class WordPass {
private:
    string seed;

    long long letrasAnadidas(long long n) {
        if (n % 2 == 0)
            return (n / 2) * (n + 1);
        return n * ((n + 1) / 2);
    }

    long long buscarPaso(long long obj, long long inf, long long sup) {
        if (inf == sup)
            return inf;
        long long med = (inf + sup) / 2;
        if (letrasAnadidas(med) >= obj)
            return buscarPaso(obj, inf, med);
        return buscarPaso(obj, med + 1, sup);
    }

    char obtenerLetra(long long pos) {
        if (pos <= (long long)seed.size())
            return seed[pos - 1];

        long long obj = pos - seed.size();
        long long paso = buscarPaso(obj, 1, 4000000000LL);
        long long desp = obj - letrasAnadidas(paso - 1);
        long long origen = 2 * paso - desp;

        return obtenerLetra(origen);
    }

public:
    WordPass(string s) {
        seed = s;
    }

    string obtenerPassword(long long inicio, long long longitud) {
        string pass = "";
        for (long long i = 0; i < longitud; i++) {
            pass += obtenerLetra(inicio + i);
        }
        return pass;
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

    string aux, seed;
    long long inicio, longitud;
    fichero >> aux >> seed;
    fichero >> aux >> aux >> inicio;
    fichero >> aux >> aux >> longitud;
    fichero.close();

    WordPass wp(seed);
    cout << "Parte 1: " << wp.obtenerPassword(inicio, longitud) << endl;
    cout << "Parte 2: " << wp.obtenerPassword(inicio + 100000000000000LL, longitud) << endl;

    return 0;
}
