
// NOMBRE Y APELLIDOS


#include <stdio.h>
#include <iostream>
#include <fstream>
#include<algorithm>
#include <vector>
using namespace std;
const int MAX = 50;

bool esValida(vector<bool>& marcajeCantante, vector<int>& marcajeConcierto, vector<vector<int>>& vetos, const int& k, const int& cantante) {

	bool b = true;

	if (marcajeCantante[cantante])
		b = false;

	else if (k > 0 && !	vetos[cantante][marcajeConcierto[k - 1]])
		b = false;

	return b;
}

void resolver(const vector<vector<int>>& donaciones, vector<bool>& marcajeCantante, vector<int>& marcajeConcierto, vector<vector<int>>& vetos, vector<int>& poda, const int& n, int k, int& max, int suma) {

	for (int cantante = 0; cantante < n; cantante++) {

		suma += donaciones[k][cantante];
		marcajeConcierto[k] = cantante;

		if (esValida(marcajeCantante, marcajeConcierto, vetos, k, cantante)) {
			marcajeCantante[cantante] = true;

			if (k == n - 1)
				max = suma > max ? suma : max;
			else if (suma + poda[k + 1] > max)
				resolver(donaciones, marcajeCantante, marcajeConcierto, vetos, poda, 
					n, k + 1, max, suma);

			marcajeCantante[cantante] = false;
		}

		suma -= donaciones[k][cantante];
		marcajeConcierto[k] = -1;

	}
}


void resuelveCaso()
{

	int n; //n numero de artistas
	int max = 0;
	cin >> n;
	vector<vector<int>> donaciones(n, vector<int>(n)); //Leemos las donaciones esperadas
	vector<bool> marcajeCantante(n);
	vector<int> marcajeConcierto(n, -1);
	vector<int> poda(n, -1);

	for (int i = 0; i < n; i++)
		for (int j = 0; j < n; ++j)
		{
			cin >> donaciones[i][j];
			poda[i] = donaciones[i][j] > poda[i] ? donaciones[i][j] : poda[i];
		}

	vector<vector<int>> vetos(n, vector<int>(n)); //Leemos las donaciones esperadas
	for (int i = 0; i < n; i++)
		for (int j = 0; j < n; ++j)
		{
			cin >> vetos[i][j];
		}

	for (int i = n - 1; i > 0; i--)
		poda[i - 1] += poda[i];



	//Llama al algoritmo de vuelta atras
	
	resolver(donaciones, marcajeCantante, marcajeConcierto, vetos, poda, n, 0, max, 0);

	//Escribe en la salida el resultado.

	if (max == 0)
		cout << "NEGOCIA CON LOS ARTISTAS\n";
	else
		cout << max << "\n";
}





int main() {
	// ajuste para que cin extraiga directamente de un fichero
#ifndef DOMJUDGE
	std::ifstream in("casos.txt");
	auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif


	int numCasos;
	std::cin >> numCasos;
	for (int i = 0; i < numCasos; ++i) resuelveCaso();

	// restablecimiento de cin
#ifndef DOMJUDGE
	std::cin.rdbuf(cinbuf);
	system("pause");
#endif
	return 0;
}