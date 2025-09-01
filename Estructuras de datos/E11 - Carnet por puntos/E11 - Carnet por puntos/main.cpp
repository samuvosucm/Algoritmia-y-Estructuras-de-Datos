#include <iostream>
#include <stdexcept>
#include <unordered_map>
#include <set>
#include <vector>

using namespace std;

constexpr int MAX_PUNTOS = 15;

class CarnetPuntos {
public:

	CarnetPuntos() : puntosCond(vector<int>(MAX_PUNTOS + 1, 0)) {}

	void nuevo(const string& dni) {
		
		if (conductores.count(dni))
			throw domain_error("Conductor duplicado");

		conductores[dni] = MAX_PUNTOS;
		puntosCond[MAX_PUNTOS]++;
	}


	void quitar(const string& dni, int puntos) {
		
		if (!conductores.count(dni))
			throw domain_error("Conductor inexistente");

		puntosCond[conductores[dni]]--;
		conductores[dni] -= puntos;

		if (conductores[dni] < 0)
			conductores[dni] = 0;

		puntosCond[conductores[dni]]++;
	}


	int consultar(const string& dni) const {

		if (!conductores.count(dni))
			throw domain_error("Conductor inexistente");

		return conductores.at(dni);
	}


	int cuantos_con_puntos(int puntos) const {
	
		if (puntos < 0 || puntos > 15)
			throw domain_error("Puntos no validos");

		return puntosCond[puntos];
	}


private:
	
	unordered_map<string, int> conductores;
	vector<int> puntosCond;
};

bool tratar_caso() {
	CarnetPuntos cp;
	string operacion;
	cin >> operacion;

	if (cin.eof()) return false;

	while (operacion != "FIN") {
		try {
			if (operacion == "nuevo") {
				string dni; cin >> dni;
				cp.nuevo(dni);
			}
			else if (operacion == "quitar") {
				string dni; cin >> dni;
				int num; cin >> num;
				cp.quitar(dni, num);
			}
			else if (operacion == "consultar") {
				string dni; cin >> dni;
				int result = cp.consultar(dni);
				cout << "Puntos de " << dni << ": " << result << endl;
			}
			else if (operacion == "cuantos_con_puntos") {
				int p; cin >> p;
				int result = cp.cuantos_con_puntos(p);
				cout << "Con " << p << " puntos hay " << result << endl;
			}
		}
		catch (exception& e) {
			cout << "ERROR: " << e.what() << endl;
		}
		cin >> operacion;
	}

	cout << "---\n";

	return true;
}

int main() {
	while (tratar_caso()) {}
	return 0;
}

