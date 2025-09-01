
// NOMBRE Y APELLIDOS

#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

/*
    RECURRENCIA
    -----------

    n = número de elementos del vector v

    T(n) { k_0              si n = 1
         { T(n/2) + k_1     si n > 1


    COSTE
    -----

    Aplicando el teorema de la división a partir de la función de recurencia (a = 1, b = 2, k = 0)
    obtenemos que el coste asintótico de la función recursiva es del orden O(log N)
*/

int minimo(vector<int>& v, int ini, int fin) {

    if (fin - ini == 1)
        return v[ini];
    else {
        int mitad = (ini + fin) / 2;

        if (v[mitad] < v[ini])
            return minimo(v, mitad, fin);
        else
            return minimo(v, ini, mitad);
    }
}

bool resuelveCaso() {

    int n;
    cin >> n;

    if (!std::cin)
        return false;
    
    vector<int> v(n);

    for (int i = 0; i < n; i++)
        cin >> v[i];

    cout << minimo(v, 0, n) << "\n";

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