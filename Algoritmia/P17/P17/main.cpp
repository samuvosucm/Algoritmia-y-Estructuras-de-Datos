//Samuel Pérez Vos


#include <iostream>
#include <fstream>
using namespace std;

int numComplementario(int n) {

    //caso base
    if (n < 10)
        return 9 - n;
    else
        return (numComplementario(n / 10) * 10 + (9 - (n % 10)));
}

pair<int, int> numComplementarioInverso(int n) {

    //caso base
    if (n < 10)
        return { 9 - n, 10 };
    else {
        pair<int, int> sol = numComplementarioInverso(n / 10);
        return { (sol.first + (9 - (n % 10)) * sol.second), sol.second * 10 };
    }
}

void resuelveCaso() {
    
    int n;

    cin >> n;

    cout << numComplementario(n) << " " << numComplementarioInverso(n).first << "\n";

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