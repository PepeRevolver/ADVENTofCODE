#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <set>

using namespace std;

struct Estado {
    long long valor;
    int profundidad;
};

class FabricaRitmica {
private:
    vector<string> botones;

    long long aOctal(long long n) const {
        if (n == 0) return 0;
        long long res = 0;
        long long mult = 1;
        while (n > 0) {
            res += (n % 8) * mult;
            n /= 8;
            mult *= 10;
        }
        return res;
    }

    long long reemplazarDigito(long long n, char origen, char destino) const {
        string s = to_string(n);
        for (char& c : s) {
            if (c == origen) {
                c = destino;
            }
        }
        return stoll(s);
    }

    long long aplicarBoton(long long valor, const string& boton) const {
        if (boton == "bksp") {
            return valor / 10;
        }
        else if (boton == "oct") {
            return aOctal(valor);
        }
        else if (boton.find("->") != string::npos) {
            int pos = boton.find("->");
            char origen = boton[0];
            char destino = boton[pos + 2];
            return reemplazarDigito(valor, origen, destino);
        }
        else if (boton[0] == '*') {
            long long k = stoll(boton.substr(1));
            return valor * k;
        }
        else if (boton[0] == '/') {
            long long k = stoll(boton.substr(1));
            return valor / k;
        }
        else {
            return valor * 10 + stoll(boton);
        }
    }

public:
    bool cargarDesdeFichero(const string& nombreFichero) {
        ifstream fichero(nombreFichero);
        if (!fichero.is_open()) {
            return false;
        }

        string linea;
        if (getline(fichero, linea)) {
            stringstream ss(linea);
            string token;
            while (ss >> token) {
                if (token.size() >= 2 && token.front() == '[' && token.back() == ']') {
                    botones.push_back(token.substr(1, token.size() - 2));
                }
            }
        }

        fichero.close();
        return !botones.empty();
    }

    long long sumaAlcanzablesConLimite(int maxProfundidad) const {
        set<long long> visitados;
        queue<Estado> cola;

        cola.push({0, 0});
        visitados.insert(0);

        while (!cola.empty()) {
            Estado actual = cola.front();
            cola.pop();

            if (actual.profundidad == maxProfundidad) {
                continue;
            }

            for (const string& boton : botones) {
                long long siguiente = aplicarBoton(actual.valor, boton);

                if (visitados.find(siguiente) == visitados.end()) {
                    visitados.insert(siguiente);
                    cola.push({siguiente, actual.profundidad + 1});
                }
            }
        }

        long long suma = 0;
        for (long long val : visitados) {
            suma += val;
        }
        return suma;
    }

    long long sumaAlcanzablesSinLimite(long long limiteMax = 9999) const {
        set<long long> visitados;
        queue<long long> cola;

        cola.push(0);
        visitados.insert(0);

        while (!cola.empty()) {
            long long actual = cola.front();
            cola.pop();

            for (const string& boton : botones) {
                long long siguiente = aplicarBoton(actual, boton);

                if (siguiente >= 0 && siguiente <= limiteMax) {
                    if (visitados.find(siguiente) == visitados.end()) {
                        visitados.insert(siguiente);
                        cola.push(siguiente);
                    }
                }
            }
        }

        long long suma = 0;
        for (long long val : visitados) {
            suma += val;
        }
        return suma;
    }
};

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

    cout << "Parte 1 - Suma de los numeros alcanzables (max 3 pulsaciones): "
         << fabrica.sumaAlcanzablesConLimite(3) << endl;

    cout << "Parte 2 - Suma de los numeros alcanzables (max 4 digitos, sin limite de pulsaciones): "
         << fabrica.sumaAlcanzablesSinLimite(9999) << endl;

    return 0;
}