#ifndef METIN_HPP
#define METIN_HPP

#include <iostream>
#include <string> 
using namespace std;

class Metin {
    private:
        string metin;
        string dosyaYolu; 

        int toplamKelime = 0;
        int toplamCumle = 0;
        double ortalamaUzunluk = 0.0;
        string enSikKelime = "-";
        int enSikFrekans = 0;

        string arananKelime = "-";
        int eslesmeSayisi = 0;
        string yeniKelime = "-";
        int degistirmeSayisi = 0;

        double analizSuresi = 0.0;
        double aramaSuresi = 0.0;
        double degistirmeSuresi = 0.0;

    public:
        Metin();
        Metin(const string& metin);
        bool dosyadanOku(const string& yol); 
        void kelimeSayisi();
        void cumleSayisi();
        void ortalamaKelimeUzunlugu();
        void enSikKullanilanKelime();
        void kelimeBul(const string& kelime);
        void kelimeDegistir(const string& eskiKelime, const string& yeniKelime);
        void raporOlustur();
};

#endif // METIN_HPP