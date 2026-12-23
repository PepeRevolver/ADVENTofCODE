/*
 *Dia 8, realizado mediante la tecnica divide y vencerás.

 *Uso de ia: Google Gemini:
 No encontraba claramente un dia que encajara con dyv pero le pregunte a gemini y me dijo que este dia, al usar numeros tan grandes en la parte 2, seria perfecto para esta tecnica.
 Sobretodo le pregunte por dimensiones y tamaños, como por ejemplo me aconsejo usar long long, me dijo que en la funcion letrasAnadidas dividiera antes de multiplicar para no desbordar, etc.
 En este me ayudo tambien a poner para pasar el fichero por comandos.
 Me ayudo mucho tambien en el tema de los strings, caracteres y tal, ya que no lo llevo demasiado bien.
*/

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class WordPass {
private:
    string seed;

    // Suma de letras anadidas tras n pasos: 1 + 2 + ... + n
    // Se divide el par antes de multiplicar para no hacer overflow
    long long letrasAnadidas(long long n) {
        if (n % 2 == 0)
            return (n / 2) * (n + 1);
        return n * ((n + 1) / 2);
    }

    // Busqueda binaria recursiva para encontrar en que paso cae obj
    long long buscarPaso(long long obj, long long inf, long long sup) {
        if (inf == sup)
            return inf;
        long long med = (inf + sup) / 2;
        if (letrasAnadidas(med) >= obj)
            return buscarPaso(obj, inf, med);
        return buscarPaso(obj, med + 1, sup);
    }

    // Obtiene la letra en la posicion pos (empezando en 1) yendo hacia atras
    char obtenerLetra(long long pos) {
        if (pos <= (long long)seed.size()) // caso base: ya estamos en la seed
            return seed[pos - 1];

        long long obj = pos - seed.size();
        // 4e9 cubre de sobra el tamano del problema sin desbordar long long
        long long paso = buscarPaso(obj, 1, 4000000000LL);
        long long desp = obj - letrasAnadidas(paso - 1); // posicion dentro del paso
        long long origen = 2 * paso - desp; // de que posicion anterior viene

        return obtenerLetra(origen);
    }

public:
    WordPass(string s) {
        seed = s;
    }

    // Monta la contrasena pidiendo cada letra desde inicio
    string obtenerPassword(long long inicio, long long longitud) {
        string pass = "";
        for (long long i = 0; i < longitud; i++) {
            pass += obtenerLetra(inicio + i);
        }
        return pass;
    }
};

int main(int argc, char* argv[]) {
    // Permite pasar el fichero por linea de comandos o usar input.txt
    const char* nombreFichero = "input.txt";
    if (argc > 1) {
        nombreFichero = argv[1];
    }

    ifstream fichero(nombreFichero);
    if (!fichero.is_open()) {
        cout << "Error al abrir " << nombreFichero << endl;
        return 1;
    }

    // Leemos los valores saltando las etiquetas de texto del input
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
