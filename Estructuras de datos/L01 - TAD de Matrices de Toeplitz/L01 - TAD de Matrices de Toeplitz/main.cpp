/*
 * ---------------------------------------------------
 *                ESTRUCTURAS DE DATOS
 * ---------------------------------------------------
 *              Facultad de Informática
 *         Universidad Complutense de Madrid
 * ---------------------------------------------------
 */

 /*
   Indica el nombre y apellidos de los componentes del grupo
   ---------------------------------------------------------
   Componente 1:
   Componente 2:
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <cassert>


using namespace std;

// Define aquí la clase ToeplitzMatrix e implementa sus métodos.
//
// No te olvides de indicar y justificar el coste del constructor y el coste de cada método.

class ToeplitzMatrix {
public:
	ToeplitzMatrix(int n, int m, int v) : m(m) {
		matrix = vector<int>(n + m - 1, v);
	}

	int get(int i, int j) {
		return matrix[i - j + m - 1];
	}

	void set(int i, int j, int v) {
		matrix[i - j + m - 1] = v;
	}

private:
	vector<int> matrix;
	int m;
};





bool tratar_caso() {

	int n, m, v;
	cin >> n >> m >> v;

	if (n == 0 && m == 0 && v == 0)
		return false;

	string fun;
	ToeplitzMatrix matrix(n, m, v);

	cin >> fun;
	while (fun != "FIN") {

		if (fun == "set") {
			cin >> n >> m >> v;
			matrix.set(n, m, v);
		}
		else {
			cin >> n >> m;
			cout << matrix.get(n, m);
			cout << "\n";
		}
		cin >> fun;
	}

	if (fun == "set")
		cout << "\n";
	cout << "---\n";
	return true;
}

int main() {
#ifndef DOMJUDGE
	std::ifstream in("sample.in");
	auto cinbuf = std::cin.rdbuf(in.rdbuf());
#endif

	while (tratar_caso()) {}

#ifndef DOMJUDGE
	std::cin.rdbuf(cinbuf);
#endif
	return 0;
}
