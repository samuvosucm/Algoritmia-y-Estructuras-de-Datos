//NOMBRE y APELLIDOS


#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

pair<bool, int> resolver(vector<int> v, int ini, int fin) {

    if (ini == fin - 1)
        return { true, v[ini] };
    else {

        int mitad = (ini + fin) / 2;

        pair<bool, int> mitad1 = resolver(v, ini, mitad);
        pair<bool, int> mitad2 = resolver(v, mitad, fin);

        int mult1 = 1, mult2 = 1, suma1 = 0, suma2 = 0;

        if (mitad1.second % 2 == 0)
            suma1 += mitad1.second;
        else if (mitad1.second % 2 != 0)
            mult1 *= mitad1.second;

        if (mitad2.second % 2 == 0)
            mult2 *= mitad2.second;
        else if (mitad2.second % 2 != 0)
            suma2 *= mitad2.second;

        return { mitad1.second <= mitad2.second && (mitad1.first || mitad2.first), mult1 + mult2 + suma1 + suma2};
    }
}



void resuelveCaso() {
    
    int n;

    cin >> n;

    vector<int> v(n);

    for (int i = 0; i < n; i++)
        cin >> v[i];

    resolver(v, 0, n).first ? cout << "SI\n" : cout << "NO\n";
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