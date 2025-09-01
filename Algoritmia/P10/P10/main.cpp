//NOMBRE y APELLIDOS


#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

/*
    ESPECIFICACIÓN


*/

pair<int, int> resolver(const vector<int>& v, int t) {

    int i = 0;
    int x, y, dx = 1, dy = 0;

    while (i < v.size()) {

        if (v[i] > t) {

            x = i;
            i++;
            while (i < v.size() && v[i] > t) {
                i++;
            }
            y = i - 1;

            if (y - x > dy - dx) {
                dy = y;
                dx = x;
            }
        }
        i++;
    }

    return { dx, dy };
}

void resuelveCaso() {
    
    int n, t;
    
    cin >> n >> t;
    vector<int> v(n);

    for (int i = 0; i < n; i++) {
        cin >> v[i];
    }

    pair<int, int> sol = resolver(v, t);

    cout << sol.first << " " << sol.second << "\n";
}

int main() {
    // Para la entrada por fichero.
#ifndef DOMJUDGE
    std::ifstream in("casos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    unsigned int numCasos;
    std::cin >> numCasos;
    // Resolvemos
    for (int i = 0; i < numCasos; ++i) {
        resuelveCaso();
    }


#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif

    return 0;
}