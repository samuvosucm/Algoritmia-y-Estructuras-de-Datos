
// NOMBRE Y APELLIDOS

#include <iostream>

#include <fstream>
#include <vector>
using namespace std;

void sol(vector<vector<int>>& regalos, vector<bool> marcaje, const int& tope, const int& n, int dinero, int superficie, int& maxSuperficie, int k) {

    for (int regalo = 0; regalo < n; regalo++) {

        if (!marcaje[regalo]) {
            marcaje[regalo] = true;

            if (dinero + regalos[regalo][0] <= tope) {

                dinero += regalos[regalo][0];
                superficie += regalos[regalo][1];

                if (dinero == tope || k == n - 1)
                    maxSuperficie = superficie > maxSuperficie ? superficie : maxSuperficie;
                else
                    sol(regalos, marcaje, tope, n, dinero, superficie, maxSuperficie, k + 1);

                dinero -= regalos[regalo][0];
                superficie -= regalos[regalo][1];

            }

            marcaje[regalo] = false;
        }

    }
}

bool resuelveCaso() {

    int n, tope;
    int max = 0;

    cin >> n;

    if (!std::cin)
        return false;

    cin >> tope;

    vector<vector<int>> regalos(n, vector<int>(2));
    vector<bool> marcaje(n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < 2; j++)
            cin >> regalos[i][j];
    }

    sol(regalos, marcaje, tope, n, 0, 0, max, 0);

    cout << max << "\n";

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