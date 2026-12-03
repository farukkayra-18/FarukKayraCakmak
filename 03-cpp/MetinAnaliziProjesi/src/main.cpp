#include "Metin.hpp"
#include <iostream>

using namespace std;

int main() {
    cout << "Metin Analizi Projesi" << endl;
    cout << "---------------------" << endl;
    cout << "Analiz edilecek metni giriniz (1) veya dosya yolunu belirtiniz (2): ";
    int secim;
    cin >> secim;
    cin.ignore(); // Newline karakterini temizle

    Metin analiz;

    switch (secim) {
        case 1: {
            cout << "Metni giriniz: ";
            string metin;
            getline(cin, metin);
            analiz = Metin(metin);
            break;
        }
        case 2: {
            cout << "Dosya yolunu giriniz: ";
            string dosyaYolu;
            getline(cin, dosyaYolu);
            if (!analiz.dosyadanOku(dosyaYolu)) { 
                return 1;
            }
            break;
        }
        default:
            cout << "Gecersiz secim!" << endl;
            return 1;
    }

    analiz.kelimeSayisi();
    analiz.cumleSayisi();
    analiz.ortalamaKelimeUzunlugu();
    analiz.enSikKullanilanKelime();

    int devam; 
    do {
        cout << "Aramak istediginiz kelimeyi giriniz: ";
        string kelime;
        getline(cin, kelime);
        analiz.kelimeBul(kelime);

        cout << "Kelime degistirmek ister misiniz? (E/H): ";
        string degistirCevap;
        getline(cin, degistirCevap);
        if (degistirCevap == "E" || degistirCevap == "e") {
            cout << "Yeni kelimeyi giriniz: ";
            string yeniKelime;
            getline(cin, yeniKelime);
            analiz.kelimeDegistir(kelime, yeniKelime); 
        } else if (degistirCevap == "H" || degistirCevap == "h") {
            cout << "Kelime degistirme islemi atlandi." << endl;
        } else {
            cout << "Gecersiz giris! Kelime degistirme islemi atlandi." << endl;
        }

        cout << "Baska bir kelime aramak veya degistirmek ister misiniz? (0|1): ";
        cin >> devam;
        cin.ignore(); 
    } while (devam == 1);

    analiz.raporOlustur(); 

    return 0;
}