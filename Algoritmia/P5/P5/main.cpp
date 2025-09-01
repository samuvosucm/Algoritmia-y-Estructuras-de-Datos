//Samuel Pérez Vos


#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

bool resolver(const vector<int>& v, int p) {

    int max = v[0];
    bool isTrue = true;
    for (int i = 1; i < v.size(); i++) {

        if (i <= p && v[i] > max) {
            max = v[i];
        }
        else if (i > p && v[i] <= max) {
            isTrue = false;
        }
    }

    return isTrue;
}

void resuelveCaso() {
    
    int n;
    int p;

    cin >> n >> p;
    vector<int> v(n);

    for (int i = 0; i < n; i++) {

        cin >> v[i];
    }

    if (resolver(v, p)) {
        cout << "SI\n";
    }
    else {
        cout << "NO\n";
    }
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