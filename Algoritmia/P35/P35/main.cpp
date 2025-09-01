
// NOMBRE Y APELLIDOS

#include <iostream>
#include <vector>
#include <fstream>
#include <stdlib.h>
using namespace std;

/*
    RECURRENCIA
    -----------

    n = tamaño del vector

    T(n) {  k_0                     n = 1
         {  2 * T(n / 2) + k_1      n > 1

    COSTE
    -----

    Aplicando el Teorema de la División a partir de la función de recurrencia ( a = 2, b = 2, k = 0 ),
    obtenemos que el coste asintótico de la función recursiva es del orden O(n)

*/


pair<bool, int> esCaucasico(vector<int>& vec, int ini, int fin) {

    if (ini == fin - 1)
        return { true, vec[ini] % 2 == 0 ? 1 : 0 };
    else {

        int mitad = (ini + fin) / 2;

        pair<bool, int> mitad1 = esCaucasico(vec, ini, mitad);
        pair<bool, int> mitad2 = esCaucasico(vec, mitad, fin);

        return { mitad1.first && mitad2.first && abs(mitad1.second - mitad2.second) <= 2, mitad2.second + mitad1.second };
    }


}

bool resuelveCaso() {

    int n;

    cin >> n;

    if (n == 0)
        return false;

    vector<int> vec(n);

    for (int i = 0; i < n; i++)
        cin >> vec[i];

    cout << (esCaucasico(vec, 0, n).first ? "SI\n" : "NO\n");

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