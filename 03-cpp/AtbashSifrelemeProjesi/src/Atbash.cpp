#include "Atbash.hpp"
#include <fstream>
#include <chrono>

Atbash::Atbash() : sifrelerkenGecenSure(0.0), cozerkenGecenSure(0.0) {
    tabloyuOlustur();
}

Atbash::Atbash(const string& metin, const string& girisDosyaAdi) 
    : orijinalMetin(metin), girisDosyasi(girisDosyaAdi), sifrelerkenGecenSure(0.0), cozerkenGecenSure(0.0) {
    tabloyuOlustur();
}

void Atbash::tabloyuOlustur(){
    int n = kucukHarfler.size();
    for(int i = 0; i < n; ++i){
        donusumTablosu[kucukHarfler[i]] = kucukHarfler[n - 1 - i];
        donusumTablosu[buyukHarfler[i]] = buyukHarfler[n - 1 - i];
    }
}

string Atbash::metniDonustur(const string& metin){
    string sonuc = "";
    size_t i = 0;

    while(i < metin.size()){
        string karakter = "";
        char c = metin[i];

        if((c & 0xE0) == 0xC0 && i + 1 < metin.size()){
            karakter = metin.substr(i, 2);
            i += 2;
        }
        else{
            karakter = metin.substr(i, 1);
            i += 1;
        }

        if(donusumTablosu.find(karakter) != donusumTablosu.end()){
            sonuc += donusumTablosu[karakter];
        }
        else{
            sonuc += karakter;
        }
    }
    return sonuc;
}

void Atbash::sifrele(){
    auto baslangic = chrono::high_resolution_clock::now();
    sifreliMetin = metniDonustur(orijinalMetin);
    auto bitis = chrono::high_resolution_clock::now();
    sifrelerkenGecenSure = chrono::duration<double>(bitis - baslangic).count();
}

void Atbash::sifreCoz(){
    auto baslangic = chrono::high_resolution_clock::now();
    cozulmusMetin = metniDonustur(sifreliMetin);
    auto bitis = chrono::high_resolution_clock::now();
    cozerkenGecenSure = chrono::duration<double>(bitis - baslangic).count();
}

void Atbash::dosyayaYaz(const string& dosyaAdi, const string& icerik){
    ofstream dosya(dosyaAdi);
    if(!dosya.is_open()){
        cerr << "Dosya " << dosyaAdi << "olusturulamadi." << endl;
        return;
    }
    dosya << icerik;
    dosya.close();

    if(icerik == sifreliMetin){
        sifreliDosya = dosyaAdi;
    }
    else if(icerik == cozulmusMetin){
        cozulmusDosya = dosyaAdi;
    }
}

void Atbash::raporOlustur(const string& raporDosyaAdi){
    ofstream raporDosyasi(raporDosyaAdi);
    if(!raporDosyasi.is_open()){
        cerr << "Rapor dosyasi " << raporDosyaAdi << " oluşturulamadi.." << endl;
        return;
    }

    raporDosyasi << "Atbash Şifreleme ve Çözme Raporu" << endl;
    raporDosyasi << "---------------------------------" << endl;
    raporDosyasi << "Giriş Dosyasi: " << girisDosyasi << endl;
    raporDosyasi << "Şifreli Dosya: " << sifreliDosya << endl;
    raporDosyasi << "Çözülen Dosya: " << cozulmusDosya << endl;
    raporDosyasi << "Şifreleme Süresi: " << sifrelerkenGecenSure << " saniye" << endl;
    raporDosyasi << "Çözme Süresi: " << cozerkenGecenSure << " saniye" << endl;

    raporDosyasi.close();
}