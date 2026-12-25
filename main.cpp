#include <iostream>
#include <fstream>
using namespace std;

// argc = jumlah kata yang diketik di terminal
// argv = berisi tiap kata yang kita ketik dengan format
// ./cipher.exe xor pesan.txt rahasia.txt K
/*
    argv[0] - argv[4] mewakili kata yang kita tulis diterminal, dipisahkan oleh spasi
*/

//char* argv[] -> bekerja seperti array 2d, dan akan berhenti jika ada \0 atau null terminator
int main(int argc, char* argv[]){
    if (argc < 5){
        return 1;
    }

    const char* fileInput = argv[2];
    const char* fileOutput = argv[3];
    char kunci = argv[4][0];

    ifstream in(fileInput, ios::binary);
    if (!in.is_open()){
        cout << "Gagal membuka file: " << fileInput << '\n';
        return 1;
    }

    ofstream out(fileOutput, ios::binary);
    if (!out.is_open()){
        cout << "Gagal membuka file: " << fileOutput << '\n';
        return 1;
    }

    char ch;
    while(in.get(ch)){
        char hasil = ch ^ kunci; // operasi XOR
        out.put(hasil); // menulis tepat satu byte tanpa ada formatting lagi
    }

    in.close();
    out.close();

    cout << "Berhasil proses proses " << fileInput << " -> " << fileOutput << '\n';

    return 0;
}