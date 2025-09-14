#include <iostream>
using namespace std;

int main() {
    const int N = 3;
    int matriks[N][N];

    cout << "Masukkan elemen matriks 3x3:" << endl;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << "Matriks[" << i << "][" << j << "] = ";
            cin >> matriks[i][j];
        }
    }

    int jumlah = 0;
    for (int i = 0; i < N; i++) {
        jumlah += matriks[i][i];            
        jumlah += matriks[i][N - 1 - i];    
    }

    cout << "\nMatriks yang diinput:" << endl;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << matriks[i][j] << " ";
        }
        cout << endl;
    }

    cout << "\nJumlah diagonal utama + diagonal sekunder = " << jumlah << endl;
}
