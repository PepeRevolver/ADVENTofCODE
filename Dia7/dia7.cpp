/*
    Día 7: Resuelto con arboles

    Solo tenemos la parte 1 porque no se nos ocurrio como plantear la busqueda de la X ni con la ayuda de la IA

    Uso de IA: Google gemini
    Cuando me puse a plantearlo como arbol le pedi sugerencia a gemini sobre como realizarlo, dando la opción de usar la biblioteca map, por lo que acabe documentandome más sobre ella y me ayudo con dudas.
    También me ayudó a como realizar que los documentos los recibiese por linea de comandos

*/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>

using namespace std;

struct Punto {
    long long x, y;
};

struct Regla {
    int tipo;
    long long x, y;
    string nombre;
    string dep1, dep2;
};

// Nodo real del Árbol Binario de Dependencias
struct Nodo {
    string nombre;
    int tipo;
    long long dx, dy;
    Nodo* izq;
    Nodo* der;

    Nodo(string n, int t, long long x = 0, long long y = 0)
        : nombre(n), tipo(t), dx(x), dy(y), izq(nullptr), der(nullptr) {}
};

class ArbolMapaVolcan {
private:
    vector<Regla> todasLasReglas;
    map<string, vector<Regla>> reglasPorNombre;
    map<string, Punto> memo; // Para no recalcular subárboles ya resueltos

    // Libera la memoria dinámica del árbol
    void liberarArbol(Nodo* nodo) {
        if (nodo == nullptr) return;
        liberarArbol(nodo->izq);
        liberarArbol(nodo->der);
        delete nodo;
    }

    // Construye el arbol binario de forma recursiva
    Nodo* construirArbol(const string& objetivo, set<string>& enCamino) {
        // Evitamos posibles ciclos
        if (enCamino.count(objetivo)) return nullptr;

        auto it = reglasPorNombre.find(objetivo);
        if (it == reglasPorNombre.end()) return nullptr;

        enCamino.insert(objetivo);

        // Probamos las reglas asociadas
        for (const Regla& r : it->second) {
            if (r.tipo == 0) {
                enCamino.erase(objetivo);
                return new Nodo(objetivo, 0, r.x, r.y);
            }
            else if (r.tipo == 1) {
                Nodo* hijo = construirArbol(r.dep1, enCamino);
                if (hijo != nullptr) {
                    Nodo* nodo = new Nodo(objetivo, 1, r.x, r.y);
                    nodo->izq = hijo;
                    enCamino.erase(objetivo);
                    return nodo;
                }
            }
            else if (r.tipo == 2) {
                Nodo* hijoIzq = construirArbol(r.dep1, enCamino);
                Nodo* hijoDer = nullptr;
                if (hijoIzq != nullptr) {
                    hijoDer = construirArbol(r.dep2, enCamino);
                }

                if (hijoIzq != nullptr && hijoDer != nullptr) {
                    Nodo* nodo = new Nodo(objetivo, 2);
                    nodo->izq = hijoIzq;
                    nodo->der = hijoDer;
                    enCamino.erase(objetivo);
                    return nodo;
                }
                else {
                    liberarArbol(hijoIzq);
                    liberarArbol(hijoDer);
                }
            }
        }

        enCamino.erase(objetivo);
        return nullptr;
    }

    // Recorrido en POSTORDEN: primero evalúa los hijos y luego calcula el nodo actual
    Punto evaluarPostorden(Nodo* nodo) {
        if (nodo == nullptr) return {-1, -1};

        if (memo.find(nodo->nombre) != memo.end()) {
            return memo[nodo->nombre];
        }

        Punto res;
        if (nodo->tipo == 0) {
            res = {nodo->dx, nodo->dy};
        }
        else if (nodo->tipo == 1) {
            Punto p = evaluarPostorden(nodo->izq);
            res = {p.x + nodo->dx, p.y + nodo->dy};
        }
        else {
            Punto p1 = evaluarPostorden(nodo->izq);
            Punto p2 = evaluarPostorden(nodo->der);
            res = {(p1.x + p2.x) / 2, (p1.y + p2.y) / 2};
        }

        memo[nodo->nombre] = res;
        return res;
    }

public:
    bool cargarDesdeFichero(const string& nombreFichero) {
        ifstream fichero(nombreFichero);
        if (!fichero.is_open()) {
            return false;
        }

        string linea;
        while (getline(fichero, linea)) {
            if (linea.empty()) continue;
            if (linea.back() == '\r') linea.pop_back();

            stringstream ss(linea);
            string palabraIs, tipoStr;
            Regla r;
            ss >> r.nombre >> palabraIs >> tipoStr;

            if (tipoStr == "at") {
                char coma;
                r.tipo = 0;
                ss >> r.x >> coma >> r.y;
            }
            else if (tipoStr == "between") {
                string palabraAnd;
                r.tipo = 2;
                ss >> r.dep1 >> palabraAnd >> r.dep2;
            }
            else {
                int posComa = tipoStr.find(',');
                r.tipo = 1;
                r.x = stoll(tipoStr.substr(0, posComa));
                r.y = stoll(tipoStr.substr(posComa + 1));
                string palabraFrom;
                ss >> palabraFrom >> r.dep1;
            }

            todasLasReglas.push_back(r);
            reglasPorNombre[r.nombre].push_back(r);
        }

        fichero.close();
        return true;
    }

    // Construye y evalúa el árbol de dependencias
    Punto resolverConArbol(const string& objetivo) {
        memo.clear();
        set<string> enCamino;
        Nodo* raiz = construirArbol(objetivo, enCamino);

        if (raiz == nullptr) {
            return {-1, -1};
        }

        Punto resultado = evaluarPostorden(raiz);
        liberarArbol(raiz);
        return resultado;
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Uso: " << argv[0] << " <archivo_input>" << endl;
        return 1;
    }

    ArbolMapaVolcan mapa;
    if (!mapa.cargarDesdeFichero(argv[1])) {
        cout << "Error al abrir " << argv[1] << endl;
        return 1;
    }

    Punto shovel = mapa.resolverConArbol("SHOVEL");
    cout << "Parte 1 - Coordenadas de SHOVEL: " << shovel.x << ", " << shovel.y << endl;

    return 0;
}
