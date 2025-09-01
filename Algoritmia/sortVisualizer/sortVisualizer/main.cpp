#include <iostream>
#include <vector>
#include <time.h>
#include <windows.h>
using namespace std;

void bubbleSort(vector<int>& v);
string vectorVisualizer(const vector<int>& v);

int main() {

	vector<int> v = { 3,18,11,22,14,9,25,26,30,4,13,15,21,6,1,5,8,7,20,16,24,10,27,2,28,19,12,23,17,29 };

	cout << vectorVisualizer(v);
	Sleep(3000);
	system("cls");
	bubbleSort(v);
	cout << vectorVisualizer(v);

}

void bubbleSort(vector<int>& v) {

	for (int i = 0; i < v.size() - 1; i++) {
		for (int j = 0; j < v.size() - i - 1; j++) {
			if (v[j] > v[j + 1]) {
				int temp = v[j + 1];
				v[j + 1] = v[j];
				v[j] = temp;
			}
			cout << vectorVisualizer(v);
			Sleep((0,001));
			system("cls");

		}

	}
}

string vectorVisualizer(const vector<int>& v) {

	string str = "\n\n\n\n";

	for (int j = 35; j > 0; j--) {

		for (int i = 0; i < v.size(); i++) {

			if (v[i] >= j) {
				str += "o";
			}
			else {
				str += " ";
			}

		}

		str += "\n";
	}
	
	return str;
}