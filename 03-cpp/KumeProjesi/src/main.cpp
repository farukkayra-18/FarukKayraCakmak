#include <iostream>
#include <string>
#include "Kume.hpp"

using namespace std;

int main() {
    string girisDosyasi, cikisDosyasi;

    cout << "Okunacak JSON dosyasinin adini girin (orn: veri.json): ";
    cin >> girisDosyasi;

    cout << "Olusturulacak JSON dosyasinin adini girin (orn: sonuc.json): ";
    cin >> cikisDosyasi;

    // Dosya adlarinin basina otomatik olarak data/ klasorunu ekler
    string girisYolu = "data/" + girisDosyasi;
    string cikisYolu = "data/" + cikisDosyasi;

    Kume kumeA, kumeB;
    if (!Kume::jsonOkuma(girisYolu, kumeA, kumeB)) {
        return 1;
    }

    kumeA.jsonYazma(cikisYolu, kumeB);

    return 0;
}