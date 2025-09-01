
// NOMBRE Y APELLIDOS

#include <iostream>
#include <vector>
#include <fstream>
using namespace std;


bool solucion(vector<int>& v, int ini, int fin, int& min, int& max) {

    if (fin <= ini)
        return true;
    else {

        min = v[ini] < min ? v[ini] : min;
        max = v[fin - 1] > max ? v[fin - 1] : max;

        if (solucion(v, ini + 1, fin - 1, min, max))
            return min <= v[fin - 1] && max >= v[ini];
        else
            return false;

        
    }

}


bool resuelveCaso() {

    int n;
    int min = 10, max = 0;

    cin >> n;
    if (n == 0)
        return false;

    vector<int> v;

    while (n != 0) {
        v.push_back(n);
        cin >> n;
    }

    solucion(v, 0, v.size(), min, max) ? cout << "SI\n" : cout << "NO\n";

    return true;
}


int main() {

    // ajuste para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
    std::ifstream in("casos.txt");
    auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

    while (resuelveCaso());

    // restablecimiento de cin
#ifndef DOMJUDGE
    std::cin.rdbuf(cinbuf);
    system("pause");
#endif
    return 0;
}