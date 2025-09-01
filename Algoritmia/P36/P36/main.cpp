//NOMBRE y APELLIDOS


#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

void sol(vector<int>& numU, vector<int>& numP, vector<int>& precioP, vector<int> marcador, int k, int precio, int& min) {

    for (int p = 0; p < numP.size(); p++) {

        if (marcador[p] == k) {

            marcador[p] = k;
            
            for (int m = 0; m < numP[p]; m++) {

                numU[k] -= m;

                if (k == numU.size() - 1 && numU[k] == 0)
                    min = precio < min || min == -1 ? precio : min;
                else if (numU[k] == 0)
                    sol(numU, numP, precioP, marcador, k + 1, precio, min);
                else
                    sol(numU, numP, precioP, marcador, k + 1, precio, min);

                numU[k] += m;

            }

            marcador[p] = -1;
            
        }

    }


}



void resuelveCaso() {
    
    int u, p;
    int min = -1;

    cin >> u >> p;

    vector<int> numU(u);
    vector<int> numP(p);
    vector<int> precioP(p);
    vector<int> marcador(p);

    for (int i = 0; i < u; i++)
        cin >> numU[i];
    for (int i = 0; i < p; i++)
        cin >> numP[i];
    for (int i = 0; i < p; i++)
        cin >> precioP[i];

    sol(numU, numP, precioP, marcador, 0, 0, min);

    cout << min << "\n";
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