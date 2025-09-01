//NOMBRE y APELLIDOS


#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

/*



*/
int resolver(const vector<int>& v, int l) {

    int numCeros = 0, numUnos = 0;
    int segmento = 0, numSegmentos = 1;

    segmento++;
    for (int i = l; i < v.size(); i++) {

        if (v[i] == 0) {
            numCeros++;
        }
        else if (v[i] == 1) {
            numUnos++;
        }

        segmento++;

        if (segmento == l) {

            segmento--;

            if (numCeros == numUnos) {
                numSegmentos++;
            }
            
            if (v[i - segmento] == 0) {
                numCeros--;
            }
            else if (v[i - segmento] == 1) {
                numUnos--;
            }
        }
    }
    return numSegmentos;
}

void resuelveCaso() {
    
    int n, l;
    
    cin >> l >> n;
    vector<int> v(n);

    for (int i = 0; i < n; i++) {
        cin >> v[i];
    }

    int sol = resolver(v, l);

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