//NOMBRE y APELLIDOS


#include <iostream>
#include <vector>
#include <fstream>
using namespace std;

/*
    RECURRENCIA
    -----------

    n = número de elementos del vector

    T(n) = { k_0            si n = 1
           { T(n/2) + k_1   si n > 1

    COSTE
    -----
    Si aplicamos el Teorema de la División a partir de la función de recurrencia (a = 1, b = 2, k = 0)
    obtenemos que el coste asintótico de la función recursiva es del orden O(log N).
*/

int solucion(vector<int>& v, int ini, int fin, int k) {

    if (fin == ini)
        return -1;
    else {

        int mitad = (ini + fin) / 2;

        if (v[mitad] - mitad == k)
            return v[mitad];
        else if (v[mitad] - mitad > k)
            return solucion(v, ini, mitad, k);
        else
            return solucion(v, mitad + 1, fin, k);
    }
}


void resuelveCaso() {
    
    int n, k;

    cin >> n >> k;

    vector<int> v(n);

    for (int i = 0; i < n; i++)
        cin >> v[i];

    int sol = solucion(v, 0, n, k);
    sol == -1 ? cout << "NO" : cout << sol;
    cout << "\n";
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