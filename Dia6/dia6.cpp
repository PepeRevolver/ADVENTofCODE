/*
    Día 6: Resuelto con grafos

    Uso de IA: Google Gemini
    Le pedí ayuda a Gemini sobre como plantear la resolución con grafos, además de corección de errores y resolución de dudas.
    También me ayudo a implementar la lectura de los ficheros mediante la linea de comandos
*/
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <map>

using namespace std;

struct Punto {
    int x, y;
};

class RedLuces {
private:
    map<int, vector<int>> grafo;
    map<int, Punto> local;

    void anadirArista(int u, int v) {
        bool existe = false;
        for (int vecino : grafo[u]) {
            if (vecino == v) {
                existe = true;
                break;
            }
        }
        if (!existe) grafo[u].push_back(v);

        existe = false;
        for (int vecino : grafo[v]) {
            if (vecino == u) {
                existe = true;
                break;
            }
        }
        if (!existe) grafo[v].push_back(u);
    }

    bool estaColocado(int id) const {
        return local.find(id) != local.end();
    }

    Punto transformar(Punto p, int op) const {
        switch (op) {
            case 0: return { p.x,  p.y};
            case 1: return { p.x, -p.y};
            case 2: return {-p.x,  p.y};
            case 3: return {-p.x, -p.y};
            case 4: return { p.y,  p.x};
            case 5: return { p.y, -p.x};
            case 6: return {-p.y,  p.x};
            default: return {-p.y, -p.x};
        }
    }

    void desplegarCuadricula() {
        local.clear();

        int esquina = -1;
        for (auto it = grafo.begin(); it != grafo.end(); ++it) {
            if (it->second.size() == 2) {
                esquina = it->first;
                break;
            }
        }

        local[esquina] = {0, 0};
        int v1 = grafo[esquina][0];
        int v2 = grafo[esquina][1];

        int prev = esquina;
        int curr = v1;
        int u = 1;
        while (true) {
            local[curr] = {u, 0};
            if (grafo[curr].size() == 2) break;

            int siguiente = -1;
            for (int vec : grafo[curr]) {
                if (vec != prev && grafo[vec].size() <= 3) {
                    siguiente = vec;
                    break;
                }
            }
            prev = curr;
            curr = siguiente;
            u++;
        }

        prev = esquina;
        curr = v2;
        int v = 1;
        while (true) {
            local[curr] = {0, v};
            if (grafo[curr].size() == 2) break;

            int siguiente = -1;
            for (int vec : grafo[curr]) {
                if (vec != prev && grafo[vec].size() <= 3) {
                    siguiente = vec;
                    break;
                }
            }
            prev = curr;
            curr = siguiente;
            v++;
        }

        queue<int> cola;
        for (auto it = local.begin(); it != local.end(); ++it) {
            cola.push(it->first);
        }

        while (!cola.empty()) {
            int actual = cola.front();
            cola.pop();

            for (int cand : grafo[actual]) {
                if (estaColocado(cand)) continue;

                vector<Punto> conocidos;
                for (int vec : grafo[cand]) {
                    if (estaColocado(vec)) {
                        conocidos.push_back(local[vec]);
                    }
                }

                if (conocidos.size() >= 2) {
                    int nx = conocidos[0].x;
                    int ny = conocidos[0].y;
                    if (conocidos[1].x > nx) nx = conocidos[1].x;
                    if (conocidos[1].y > ny) ny = conocidos[1].y;

                    local[cand] = {nx, ny};
                    cola.push(cand);
                }
            }
        }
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

            int posGuion = linea.find('-');
            int u = stoi(linea.substr(0, posGuion));

            string resto = linea.substr(posGuion + 1);
            stringstream ss(resto);
            string token;
            while (getline(ss, token, ',')) {
                if (!token.empty()) {
                    int v = stoi(token);
                    anadirArista(u, v);
                }
            }
        }

        fichero.close();
        return true;
    }

    // PARTE 1
    int encontrarCentro() const {
        map<int, int> dist;
        queue<int> cola;

        for (auto it = grafo.begin(); it != grafo.end(); ++it) {
            int id = it->first;
            int grado = it->second.size();

            if (grado < 4) {
                dist[id] = 0;
                cola.push(id);
            }
        }

        int centro = -1;
        int maxDist = -1;

        while (!cola.empty()) {
            int actual = cola.front();
            cola.pop();

            if (dist[actual] > maxDist) {
                maxDist = dist[actual];
                centro = actual;
            }

            for (int vecino : grafo.at(actual)) {
                if (dist.find(vecino) == dist.end()) {
                    dist[vecino] = dist[actual] + 1;
                    cola.push(vecino);
                }
            }
        }

        return centro;
    }

    // PARTE 2
    Punto encontrarCoordenadas(int id1, Punto p1, int id2, Punto p2, int id3, Punto p3, int idObjetivo) {
        desplegarCuadricula();

        for (int op = 0; op < 8; op++) {
            Punto t1 = transformar(local[id1], op);
            Punto t2 = transformar(local[id2], op);
            Punto t3 = transformar(local[id3], op);

            int dx = p1.x - t1.x;
            int dy = p1.y - t1.y;

            if (t2.x + dx == p2.x && t2.y + dy == p2.y &&
                t3.x + dx == p3.x && t3.y + dy == p3.y) {

                Punto tObj = transformar(local[idObjetivo], op);
                return {tObj.x + dx, tObj.y + dy};
            }
        }

        return {-1, -1};
    }
};

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Uso: " << argv[0] << " <archivo_input>" << endl;
        return 1;
    }

    RedLuces red;
    if (!red.cargarDesdeFichero(argv[1])) {
        cout << "Error al abrir " << argv[1] << endl;
        return 1;
    }


    cout << "Parte 1 - ID de la luz en el centro: " << red.encontrarCentro() << endl;

    Punto res = red.encontrarCoordenadas(
        1, {47, 30},
        2, {29, 59},
        3, {56, 35},
        2026
    );
    cout << "Parte 2 - Coordenadas de la luz 2026: " << res.x << ", " << res.y << endl;

    return 0;
}
