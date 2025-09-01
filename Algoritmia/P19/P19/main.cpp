//NOMBRE y APELLIDOS


#include <iostream>
#include <fstream>
using namespace std;

struct tSol {
    int max;
    bool cambio;
    int sol;
};

tSol solucion(int n, int min) {

    if (n < 10)
        return { n, true, n * 3 + min };
    else {
        tSol sol = solucion(n / 10, (min > n % 10) ? n % 10 : min);
        if (sol.cambio)
            return { (sol.max < n % 10) ? n % 10 : sol.max, false, sol.sol + (n % 10 * 2 + sol.max) };
        else
            return { (sol.max < n % 10) ? n % 10 : sol.max, true, sol.sol + (n % 10 * 3 + min) };
    }
}

void resuelveCaso() {

    int n;

    cin >> n;

    cout << solucion(n, 10).sol << "\n";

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