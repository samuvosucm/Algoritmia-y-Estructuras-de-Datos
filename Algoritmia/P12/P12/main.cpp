//NOMBRE y APELLIDOS


#include <iostream>
#include <fstream>
#include <vector>
using namespace std;


//Encuentra el número de números consecutivos en un vector v

/*
    ESPECIFICACIÓN


    P = {n >= 0}

    fun resolver(const vector<int>& v) return int max

    Q = {sum w : 0 <= w < n : v[w]}

*/

int resolver(const vector<int>& v) {

    int i = 1;
    int max = 0;

    if (i <= v.size()) {

        int x = 1;
        max = x;

        while (i != v.size()) {

            if (v[i - 1] + 1 == v[i] || v[i - 1] - 1 == v[i]) {
                x++;
            }
            else {
                
                x = 1;
            }

            if (x > max) {
                max = x;
            }

            i++;
        }
    }

    return max;
}


void resuelveCaso() {
    
    int n;
   //Lee los datos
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