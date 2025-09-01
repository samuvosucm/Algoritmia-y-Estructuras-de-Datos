//NOMBRE y APELLIDOS


#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

/*
    
    RECURRENCIA
    -----------

    n = fin - ini

    T(n) { k_0                  si n = 1
         { T(n / 2) + k_1       si n > 1


    COSTE
    -----

    Si aplicamos el Teorema de la División a partir de la función de recurrencia (donde a = 1, b = 2, k = 0)
    obtenemos que el coste asintótico en tiempo de la función recursiva es del orden O(log n)
         
 */


int bongo(vector<int> const& carton, int ini, int fin, int const& p) {

    int sol;

    if (fin - ini == 1) {

        if (carton[ini] - ini == p)
            sol = carton[ini];
        else
            sol = -1;
    }
    else {

        int mitad = (ini + fin) / 2;

        if (carton[mitad] - mitad == p)
            sol = carton[mitad];
        else if (carton[mitad] - mitad > p)
            sol = bongo(carton, ini, mitad, p);
        else
            sol = bongo(carton, mitad, fin, p);
    }
    return sol;
}

void resuelveCaso() {
    
    int n, p;

    cin >> n >> p;
    
    vector<int> carton(n);

    for (int i = 0; i < n; i++)
        cin >> carton[i];

    int sol = bongo(carton, 0, n, p);

    sol == -1 ? cout << "NO\n" : cout << sol << "\n";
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