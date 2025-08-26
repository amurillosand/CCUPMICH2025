#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;

int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  int n;
  cin >> n;

  vector<vector<int>> matrix(n, vector<int>(n));
  unordered_set<int> unique_numbers;
  int magic_sum = 0;

  // Leer la matriz y verificar que los números sean únicos y válidos
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      int value;
      cin >> value;
      if (value < 1 || value > n * n || unique_numbers.count(value)) {
        cout << "NO\n";
        return 0;
      }
      matrix[i][j] = value;
      unique_numbers.insert(value);
    }
  }

  // Calcular la suma mágica esperada usando la primera fila
  for (int j = 0; j < n; ++j) {
    magic_sum += matrix[0][j];
  }

  // Verificar filas
  for (int i = 0; i < n; ++i) {
    int row_sum = 0;
    for (int j = 0; j < n; ++j) {
      row_sum += matrix[i][j];
    }
    if (row_sum != magic_sum) {
      cout << "NO\n";
      return 0;
    }
  }

  // Verificar columnas
  for (int j = 0; j < n; ++j) {
    int column_sum = 0;
    for (int i = 0; i < n; ++i) {
      column_sum += matrix[i][j];
    }
    if (column_sum != magic_sum) {
      cout << "NO\n";
      return 0;
    }
  }

  // Verificar diagonales
  int diagonal1_sum = 0, diagonal2_sum = 0;
  for (int i = 0; i < n; ++i) {
    diagonal1_sum += matrix[i][i];
    diagonal2_sum += matrix[i][n - 1 - i];
  }
  if (diagonal1_sum != magic_sum || diagonal2_sum != magic_sum) {
    cout << "NO\n";
    return 0;
  }

  cout << "YES\n";
  return 0;
}