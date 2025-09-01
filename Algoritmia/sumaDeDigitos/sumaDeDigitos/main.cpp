#include <iostream>
#include <fstream>
using namespace std;

int resuelve(int n, string& s) {

	if (n < 10)
		return n;
	else {

		int c = n % 10;

		s = c + " + " + s;

		return c + resuelve(n/10, s);
		
	}
}

bool resuelveCaso() {

	int n;
	string s = "";

	cin >> n;

	if (n == -1)
		return false;

	int sol = resuelve(n, s);

	cout << s << " = " << sol << "\n";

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