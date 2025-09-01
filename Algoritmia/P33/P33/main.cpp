//NOMBRE y APELLIDOS


#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

void sol(vector<vector<int>>& vec, vector<int>& sp, vector<int>& mp, int n, int m, int suma, int& min, int k) {

    for (int i = 0; i < n; i++) {

        sp[i]++;
        suma += vec[i][k];

        if (sp[i] <= 3) {

            if (k == m - 1)
                min = (suma < min || min == -1) ? suma : min;
            else if (suma + mp[k + 1] < min || min == -1)
                sol(vec, sp, mp, n, m, suma, min, k + 1);
        }

        suma -= vec[i][k];
        sp[i]--;

    }
}

void resuelveCaso() {
    
    int n, m;
    int min = -1;

    cin >> n >> m;
    vector<int> sp(n);
    vector<int> mp(m);

    vector<vector<int>> vec(n, vector<int>(m));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> vec[i][j];

            if (i == 0)
                mp[j] = vec[i][j];
            else if (mp[j] > vec[i][j])
                mp[j] = vec[i][j];
        }
    }

    for (int i = m - 1; i > 0; i--)
        mp[i - 1] += mp[i];

    sol(vec, sp, mp, n, m, 0, min, 0);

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