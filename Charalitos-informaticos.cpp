#include <iostream>
#include <cctype>
using namespace std;

int main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  string inputString;
  string digitsOnly;

  cin >> inputString;

  for (char character : inputString) {
    if (isdigit(character)) {
      digitsOnly += character;
    }
  }

  cout << digitsOnly << '\n';

  return 0;
}