#include <iostream>
#include <cstring>
#include <fstream>
#include <cctype>
using namespace std;

// argc = jumlah kata yang diketik di terminal
// argv = berisi tiap kata yang kita ketik dengan format
// ./cipher.exe xor pesan.txt rahasia.txt K
/*
    argv[0] - argv[4] mewakili kata yang kita tulis diterminal, dipisahkan oleh spasi
*/

// char* argv[] -> bekerja seperti array 2d, dan akan berhenti jika ada \0 atau null terminator

bool isVokal(char ch){
    char c = tolower(static_cast<unsigned char>(ch)); // menghindari karakter non-ASCII
    switch (c){
        case 'a':
        case 'i':
        case 'u':
        case 'e':
        case 'o':
            return true;
        default:
            return false;
    }
}

void xorOperation(const char *fileInput, const char *fileOutput, const char *kunci)
{
    int panjangKunci = strlen(kunci);

    ifstream in(fileInput, ios::binary);
    if (!in.is_open())
    {
        cout << "Gagal membuka file: " << fileInput << '\n';
        return;
    }

    ofstream out(fileOutput, ios::binary);
    if (!out.is_open())
    {
        cout << "Gagal membuka file: " << fileOutput << '\n';
        return;
    }

    char ch;
    long long indeks = 0;
    while (in.get(ch))
    {
        char hasil = ch ^ kunci[indeks % panjangKunci]; // operasi XOR
        out.put(hasil);                                 // menulis tepat satu byte tanpa ada formatting lagi
        indeks++;
    }

    in.close();
    out.close();

    cout << "Berhasil proses proses " << fileInput << " -> " << fileOutput << '\n';
}

void analyzeFile(const char *fileInput)
{
    ifstream in(fileInput, ios::binary);
    if (!in.is_open())
    {
        cout << "File tidak bisa dibuka! \n";
        return;
    }

    in.seekg(0, ios::end);
    long long ukuranByte = in.tellg(); // menghitung byte di end of file
    in.seekg(0, ios::beg);             // mengembalikan cursor ke start of file

    char ch;
    long long jumlahBaris = 0;
    long long jumlahVokal = 0;
    long long jumlahAngka = 0;
    long long jumlahKata = 0;

    bool diDalamKata = false;

    while (in.get(ch)){
        if (ch == '\n'){
            jumlahBaris++;
        } else if (isdigit(static_cast<unsigned char>(ch))){
            jumlahAngka++;
        } else if (isVokal(ch)){
            jumlahVokal++;
        }

        if (isspace(static_cast<unsigned char>(ch))){
            diDalamKata = false;
        }

        if ((!isspace(static_cast<unsigned char>(ch))) && diDalamKata == false){
            jumlahKata++;
            diDalamKata = true;
        }
    }

    cout << "Ukuran Byte    : " << ukuranByte << '\n';
    cout << "Jumlah Baris   : " << jumlahBaris << '\n';
    cout << "Jumlah Angka   : " << jumlahAngka << '\n';
    cout << "Jumlah Vokal   : " << jumlahVokal << '\n';
    cout << "Jumlah Kata    : " << jumlahKata << '\n';

    in.close();
}

int main(int argc, char *argv[])
{

    if (argc < 2){
        cout << "Argumen terlalu sedikit \n";
        return 1;
    }

    if (strcmp(argv[1], "xor") == 0) // 0 jika true
    {
        if (argc < 5)
        {
            cout << "Gunakan format: [./yourprogam.exe] [xor] [fileAwal] [fileTujuan] [key] \n";
            return 1;
        }

        const char *fileInput = argv[2];
        const char *fileOutput = argv[3];
        const char *kunci = argv[4];

        xorOperation(fileInput, fileOutput, kunci);
    }
    else if (strcmp(argv[1], "analyze") == 0)
    {
        if (argc < 3)
        {
            cout << "Gunakan format: [./yourprogram.exe] [analyze] [file] \n";
            return 1;
        }

        const char *fileInput = argv[2];

        analyzeFile(fileInput);
    }

    return 0;
}