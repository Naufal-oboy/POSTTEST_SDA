#include <iostream>
using namespace std;

struct Mahasiswa {
    string nama;
    string nim;   
    double ipk;
};

int main() {
    const int JUMLAH = 5; 
    Mahasiswa mhs[JUMLAH];

    cout << "Input data 5 mahasiswa:" << endl;
    for (int i = 0; i < JUMLAH; i++) {
        cout << "\nMahasiswa " << i + 1 << endl;
        cout << "Nama: "; cin >> mhs[i].nama;
        cout << "NIM: "; cin >> mhs[i].nim;
        cout << "IPK: "; cin >> mhs[i].ipk;
    }

    int mhsIpkTertinggi = 0;  
    for (int i = 1; i < JUMLAH; i++) {
        if (mhs[i].ipk > mhs[mhsIpkTertinggi].ipk) {
            mhsIpkTertinggi = i; 
        }
    }

    cout << "\nMahasiswa dengan IPK tertinggi:" << endl;
    cout << "Nama: " << mhs[mhsIpkTertinggi].nama << endl;
    cout << "NIM: " << mhs[mhsIpkTertinggi].nim << endl;
    cout << "IPK: " << mhs[mhsIpkTertinggi].ipk << endl;
}
