
// NOMBRE Y APELLIDOS

#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

/*

    RECURRENCIA
    -----------

    n = fin - ini

    T(n) = { k_0      si n < b
           { T(n/2)   si n >= b


    COSTE
    -----
    Si aplicamos el Teorema de la División a partir de la función de recurrencia (donde a = 1, b = 2, k = 0)
    obtenemos que el coste asintótico en tiempo de la función recursiva es del orden O(log n)
*/


int minimo(vector<int>& v, int ini, int fin) {

    int sol;

    if (ini == fin - 1)
        sol = v[ini];
    else if (ini == fin - 2) {

        if (v[ini] > v[fin - 1])
            sol = v[fin - 1];
        else
            sol = v[ini];
    }
    else {

        int mitad = (ini + fin) / 2;

        if (v[mitad] > v[mitad - 1])
            sol = minimo(v, ini, mitad);
        else if (v[mitad] > v[mitad + 1])
            sol = minimo(v, mitad + 1, fin);
        else
            sol = v[mitad];
    }
    return sol;

}

bool resuelveCaso() {

    int n;

    cin >> n;
    if (!std::cin)
        return false;

    vector<int> v(n);
    for (int i = 0; i < n; i++)
        cin >> v[i];

    int sol = minimo(v, 0, n);

    cout << sol << "\n";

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