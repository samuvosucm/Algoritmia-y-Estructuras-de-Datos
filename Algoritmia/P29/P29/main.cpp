
// NOMBRE Y APELLIDOS

#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

/*
    RECURRENCIA 
    -----------

    n = tamaño del vector jugadores

    T(n) = { k_0                    si n = 0
           { 2 * T(n / 2) + k_1     si n > 1 

    COSTE
    -----

    Si aplicamos el Teorma de la División a partir de la función de recurrencia ( a = 2, b = 2, k = 0 ),
    obtenemos que el coste asintótico de la función recursiva es del orden O(n)

*/

pair<string, int> partida(vector<pair<string, int>>& jugadores, int ini, int fin) {

    if (ini == fin - 1)
        return jugadores[ini];
    else {

        int mitad = (ini + fin) / 2;

        pair<string, int> ronda1 = partida(jugadores, ini, mitad);
        pair<string, int> ronda2 = partida(jugadores, mitad, fin);

        if (ronda1.second >= ronda2.second)
            return { ronda1.first, ronda1.second + ronda2.second / 2 };
        else
            return { ronda2.first, ronda2.second + ronda1.second / 2 };
    }

}

bool resuelveCaso() {
    
    int n;

    cin >> n;

    if (!std::cin)
        return false;

    vector<pair<string, int>> jugadores(n);

    for (int i = 0; i < n; i++)
        cin >> jugadores[i].first >> jugadores[i].second;

    pair<string, int> sol = partida(jugadores, 0, n);

    cout << sol.first << " " << sol.second << "\n";
    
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