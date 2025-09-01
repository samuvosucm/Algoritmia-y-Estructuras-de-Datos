//NOMBRE y APELLIDOS


#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
using namespace std;

char fugado(vector<char>& v, int ini, int fin, char x1, char x2) {

    if (ini == fin - 1)
        if (v[ini] == x1)
            return x2;
        else
            return x1;
    else {
        int m = (ini + fin) / 2;
        char cm = (x1 + x2) / 2;

        if (v[m] > cm)
            return fugado(v, ini, m, x1, cm);
        else
            return fugado(v, m, fin, cm, x2);
    }
}

void resuelveCaso() {
    
    char x1, x2;
    char i;
    cin >> x1 >> x2;
    vector<char> v(x2 - x1);

    for (int i = 0; i < v.size(); i++)
        cin >> v[i];

    cout << fugado(v, 0, v.size(), x1, x2) << "\n";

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