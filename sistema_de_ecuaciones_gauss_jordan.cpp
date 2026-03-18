#include <iostream>
#include <iomanip>
using namespace std;

const int MAX = 10;

void mostrarMatriz(float matriz[][MAX], int n) {
	cout << "\nMATRIZ AUMENTADA\n";
	for (int i = 0; i < n; i++) {
		for (int j = 0; j <= n; j++) {
			cout << setw(10) << fixed << setprecision(2) << matriz[i][j] << " ";
		}
		cout << endl;
	}
	cout << "------------------------\n";
}

int resolverSistema(float matriz[][MAX], int n) {
	for (int i = 0; i < n; i++) {
		if (matriz[i][i] == 0) {
			int filaCambio = i + 1;
			while (filaCambio < n && matriz[filaCambio][i] == 0) {
				filaCambio++;
			}
			
			if (filaCambio == n) {
				return -1; // Sería tipo[0][0][0][0] o sea no hay única solución
			}
			
			for (int k = 0; k <= n; k++) {
				float temp = matriz[i][k];
				matriz[i][k] = matriz[filaCambio][k];
				matriz[filaCambio][k] = temp;
			}
		}
		
		float pivote = matriz[i][i];
		for (int k = 0; k <= n; k++) {
			matriz[i][k] = matriz[i][k] / pivote;
		}
		
		for (int j = 0; j < n; j++) {
			if (i != j) {
				float factor = matriz[j][i];
				
				for (int k = 0; k <= n; k++) {
					matriz[j][k] = matriz[j][k] - factor * matriz[i][k];
				}
			}
		}
		
		cout << "\nPaso " << i + 1 << " completado:";
		mostrarMatriz(matriz, n);
	}
	
	return 0;
}

void imprimirSoluciones(float matriz[][MAX], int n, int estado) {
	cout << "\nRESULTADO\n";
	
	if (estado == -1) {
		cout << "El sistema no tiene solucion unica\n";
	} else {
		cout << "Soluciones del sistema:\n";
		for (int i = 0; i < n; i++) {
			cout << "x" << i + 1 << " = " << fixed << setprecision(3) << matriz[i][n] << endl;
		}
	}
	cout << "================================\n";
}

int main() {
	float miMatriz[MAX][MAX];
	int n;
	
	cout << "SOLUCIÓN A SISTEMA DE ECUACIONES POR GAUSS-JORDAN:\n";
	
	cout << "Ingresar el numero de ecuaciones:";
	cin >> n;
	
	if (n > MAX) {
		cout << "Error: El máximo permitido es " << MAX << endl;
		return 1;
	}
	
	cout << "\nIngresa los coeficientes y terminos independientes:\n";
	cout << "Ej: Si 1a + 1b + c = 7, entonces será 1 1 1 7\n";
	
	for (int i = 0; i < n; i++) {
		cout << "Ecuacion " << i + 1 << ": ";
		for (int j = 0; j <= n; j++) {
			cin >> miMatriz[i][j];
		}
	}
	
	cout << "\nSistema ingresado:";
	mostrarMatriz(miMatriz, n);
	
	int resultado = resolverSistema(miMatriz, n);
	
	cout << "\nMatriz final:";
	mostrarMatriz(miMatriz, n);
	imprimirSoluciones(miMatriz, n, resultado);
	
	return 0;
}
