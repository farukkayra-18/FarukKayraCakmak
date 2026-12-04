#ifndef ATBASH_HPP
#define ATBASH_HPP

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

class Atbash {
private:
    // 29 harflik Türkçe alfabe (UTF-8 uyumlu string vektörleri)
    const vector<string> kucukHarfler = {
        "a", "b", "c", "ç", "d", "e", "f", "g", "ğ", "h", "ı", "i", "j", "k", "l",
        "m", "n", "o", "ö", "p", "r", "s", "ş", "t", "u", "ü", "v", "y", "z"
    };
    const vector<string> buyukHarfler = {
        "A", "B", "C", "Ç", "D", "E", "F", "G", "Ğ", "H", "I", "İ", "J", "K", "L",
        "M", "N", "O", "Ö", "P", "R", "S", "Ş", "T", "U", "Ü", "V", "Y", "Z"
    };

    // Hızlı dönüşüm için eşleme tablosu (a -> z, A -> Z vb.)
    unordered_map<string, string> donusumTablosu;

    string orijinalMetin;
    string sifreliMetin;
    string cozulmusMetin;

    string girisDosyasi;
    string sifreliDosya;
    string cozulmusDosya;

    double sifrelerkenGecenSure;
    double cozerkenGecenSure;

    // Yardımcı fonksiyonlar
    void tabloyuOlustur();
    string metniDonustur(const string& metin);

public:
    Atbash();
    Atbash(const string& metin, const string& girisDosyaAdi);

    void sifrele();
    void sifreCoz();
    void dosyayaYaz(const string& dosyaAdi, const string& icerik);
    void raporOlustur(const string& raporDosyaAdi);

    // Dışarıdan erişim için getter'lar
    string getSifreliMetin() const { return sifreliMetin; }
    string getCozulmusMetin() const { return cozulmusMetin; }
};

#endif