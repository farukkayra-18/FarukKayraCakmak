#include "Atbash.hpp"
#include <iostream>
#include <sstream>
#include <fstream>
#include <string>

using namespace std;

int main(){
    cout << "Atbahs şifreleme ve şifre çözümüne hoşgeldiniz!" << endl;
    string dosyaYolu;
    cout << "Sifrelemek istediginiz metnin dosya adini giriniz: " << endl;
    cin >> dosyaYolu;

    ifstream dosya(dosyaYolu);
    if(!dosya.is_open()){
        cerr << "Dosya acilamadi: " << dosyaYolu << endl;
        return 1;
    }

    stringstream buffer;
    buffer << dosya.rdbuf();
    string metin = buffer.str();
    dosya.close();

    Atbash atbash(metin, dosyaYolu);
    atbash.sifrele();
    atbash.dosyayaYaz("sifreli_metin.txt", atbash.getSifreliMetin());
    atbash.sifreCoz();
    atbash.dosyayaYaz("cozulmus_metin.txt", atbash.getCozulmusMetin());
    atbash.raporOlustur("rapor.txt");


    return 0;
}