//NOMBRE y APELLIDOS


#include <iostream>
#include <fstream>
#include <vector>
using namespace std;


void sol(const vector<vector<int>>& cnm, vector<int>& an, vector<int>& am, vector<bool>& mm, int& maxValue, int suma, int k, const int n, const int m) {

    for (int camino = 0; camino < m; camino++) {

        suma += cnm[k][camino];

        if (an[k] <= am[camino] && !mm[camino]) {

            mm[camino] = true;

            if (k == n - 1)
                maxValue = suma > maxValue ? suma : maxValue;
            else
                sol(cnm, an, am, mm, maxValue, suma, k + 1, n, m);
            
            mm[camino] = false;
        }

        suma -= cnm[k][camino];

    }

}


void resuelveCaso() {
    
    int n, m;
    int max = 0;

    cin >> n >> m;

    vector<int> an(n);
    vector<int> am(m);
    vector<bool> mm(m);

    vector<vector<int>> cnm(n, vector<int>(m));

    for (int i = 0; i < n; i++)
        cin >> an[i];
    for (int i = 0; i < m; i++)
        cin >> am[i];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            cin >> cnm[i][j];
    }

    if (n != 0)
        sol(cnm, an, am, mm, max, 0, 0, n, m);

    cout << max << "\n";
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