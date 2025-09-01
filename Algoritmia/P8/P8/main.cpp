//NOMBRE y APELLIDOS


#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

/*

    ESPECIFICACIÓN
    --------------

    P = { 0 <= n <= 100.000 }
    
    fun pastoso(vector<int>& vec, int n) return i

    Q = { i

*/


//Función de cota: n - i

/*
    COSTE
    -----

    Coste = O(n)

    El coste es lineal ya que se recorre cada componente del vector una vez y todas las operaciones realizadas son de coste lineal
*/


int pastoso(vector<int>& vec, int n) {

    bool encontrado = false;
    int suma = 0;
    int i = n - 1;

    while (!encontrado && i >= 0) {

        if (suma == vec[i])
            encontrado = true;
        else {
            suma += vec[i];
            i--;
        }
    }
    return i;
}

void resuelveCaso() {
    
    int n;

    cin >> n;
    vector<int> vec(n);

    for (int i = 0; i < n; i++)
        cin >> vec[i];

    int sol = pastoso(vec, n);

    if (sol == -1)
        cout << "No\n";
    else
        cout << "Si " << sol << "\n";

    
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