//NOMBRE y APELLIDOS


#include <iostream>
#include <fstream>
#include <vector>
using namespace std;


/*
    1. 
        P = { n = v.size() y n >= 0 }
        fun todosPares(v, p, q) return bool b
        Q = { b = paratodo i : p <= i < q : v[i] % 2 == 0 }

    2.
        P = { n = v.size() y n >= 0 }
        fun numSegmentos(v) return int x
        Q = { x = # p, q : 0 <= p < q < n : todosPares(v, p, q) }

    4.

        Función de cota: v.size()


    
    5.
        El coste asintótico es de orden lineal O(n), siendo n el tamaño del vector
        
*/




int resolver(const vector<int>& v) {

    int num = 0;
    int n = 0;
    int subSeg = 1;

    while (n < v.size()) {

        if (v[n] % 2 == 0) {

            num += subSeg;
            subSeg++;

        }
        else {
            subSeg = 1;
        }

        n++;
    }

    return num;
}

void resuelveCaso() {
    
    int n;

    cin >> n;
    vector<int> v(n);

    for (int i = 0; i < n; i++) {
        cin >> v[i];
    }

    int sol = resolver(v);

    cout << sol << "\n";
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