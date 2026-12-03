#include "Metin.hpp"
#include <string>
#include <sstream>
#include <fstream> //  Dosya okuma/yazma için
#include <cctype>  //  isspace, ispunct için
#include <map>
#include <chrono>
#include <iostream>

using namespace std;

Metin::Metin() {
    metin = "";
}

Metin::Metin(const string& metin) {
    this->metin = metin;
}

bool Metin::dosyadanOku(const string& yol) {
    ifstream dosya("data/" + yol);
    if (!dosya.is_open()) {
        cout << "Dosya acilamadi: " << yol << endl;
        return false;
    }
    stringstream ss;
    ss << dosya.rdbuf();
    metin = ss.str();
    dosyaYolu = yol;
    dosya.close();
    return true;
}

void Metin::kelimeSayisi() {
    auto baslangic = chrono::high_resolution_clock::now(); 

    int kelimeSayisi = 0;
    bool kelimeBasladi = false;

    for (char c : metin) {
        if (isspace((unsigned char)c) || c == '.' || c == ',' || c == ';' || c == ':' || c == '?' || c == '!') {
            if (kelimeBasladi) {
                kelimeSayisi++;
                kelimeBasladi = false;
            }
        } else {
            kelimeBasladi = true;
        }
    }

    if (kelimeBasladi) {
        kelimeSayisi++;
    }

    auto bitis = chrono::high_resolution_clock::now(); 
    double sure = chrono::duration<double, milli>(bitis - baslangic).count();
    toplamKelime = kelimeSayisi;
    analizSuresi += sure;

    cout << "Kelime Sayisi: " << kelimeSayisi << " (" << sure << " ms)" << endl;
}

void Metin::cumleSayisi() {
    auto baslangic = chrono::high_resolution_clock::now(); 

    int cumleSayisi = 0;

    for (char c : metin) {
        if (c == '.' || c == '!' || c == '?') {
            cumleSayisi++;
        }
    }

    auto bitis = chrono::high_resolution_clock::now(); 
    double sure = chrono::duration<double, milli>(bitis - baslangic).count();
    toplamCumle = cumleSayisi;
    analizSuresi += sure;

    cout << "Cumle Sayisi: " << cumleSayisi << " (" << sure << " ms)" << endl;
}

void Metin::ortalamaKelimeUzunlugu() {
    auto baslangic = chrono::high_resolution_clock::now(); 

    int toplamKarakter = 0;
    int kelimeSayisi = 0;
    bool kelimeBasladi = false;

    for (char c : metin) {
        if (isspace((unsigned char)c) || c == '.' || c == ',' || c == ';' || c == ':' || c == '?' || c == '!') {
            if (kelimeBasladi) {
                kelimeSayisi++;
                kelimeBasladi = false;
            }
        } else {
            toplamKarakter++;
            kelimeBasladi = true;
        }
    }

    if (kelimeBasladi) {
        kelimeSayisi++;
    }

    double ortalama = (kelimeSayisi > 0) ? static_cast<double>(toplamKarakter) / kelimeSayisi : 0.0;

    auto bitis = chrono::high_resolution_clock::now(); 
    double sure = chrono::duration<double, milli>(bitis - baslangic).count();
    ortalamaUzunluk = ortalama;
    analizSuresi += sure;

    cout << "Ortalama Kelime Uzunlugu: " << ortalama << " (" << sure << " ms)" << endl;
}

void Metin::enSikKullanilanKelime() {
    auto baslangic = chrono::high_resolution_clock::now(); 

    map<string, int> kelimeFrekansi;
    string kelime;
    istringstream iss(metin);

    while (iss >> kelime) {
        while (!kelime.empty() && ispunct((unsigned char)kelime.back())) {
            kelime.pop_back();
        }
        while (!kelime.empty() && ispunct((unsigned char)kelime.front())) {
            kelime.erase(0, 1);
        }

        if (!kelime.empty()) {
            kelimeFrekansi[kelime]++;
        }
    }

    string enSik;
    int enYuksekFrekans = 0;

    for (const auto& pair : kelimeFrekansi) {
        if (pair.second > enYuksekFrekans) {
            enYuksekFrekans = pair.second;
            enSik = pair.first;
        }
    }

    auto bitis = chrono::high_resolution_clock::now(); 
    double sure = chrono::duration<double, milli>(bitis - baslangic).count();
    enSikKelime = enSik.empty() ? "-" : enSik;
    enSikFrekans = enYuksekFrekans;
    analizSuresi += sure;

    cout << "En Sik Kullanilan Kelime: " << enSikKelime << " (" << enSikFrekans << " kez, " << sure << " ms)" << endl;
}

void Metin::kelimeBul(const string& kelime) {
    auto baslangic = chrono::high_resolution_clock::now(); 

    int sayac = 0;
    istringstream iss(metin);
    string kelimeTemp;

    while (iss >> kelimeTemp) {
        while (!kelimeTemp.empty() && ispunct((unsigned char)kelimeTemp.back())) {
            kelimeTemp.pop_back();
        }
        while (!kelimeTemp.empty() && ispunct((unsigned char)kelimeTemp.front())) {
            kelimeTemp.erase(0, 1);
        }

        if (kelimeTemp == kelime) {
            sayac++;
        }
    }

    auto bitis = chrono::high_resolution_clock::now(); 
    aramaSuresi = chrono::duration<double, milli>(bitis - baslangic).count();
    arananKelime = kelime;
    eslesmeSayisi = sayac;

    cout << "Kelime '" << kelime << "' metinde " << sayac << " kez geciyor. (" << aramaSuresi << " ms)" << endl;
}

void Metin::kelimeDegistir(const string& eskiKelime, const string& yeniKelime) {
    if (eskiKelime.empty()) return; 

    auto baslangic = chrono::high_resolution_clock::now(); 

    size_t pos = 0;
    int sayac = 0;

    while ((pos = metin.find(eskiKelime, pos)) != string::npos) 
    {
        bool baslangicKontrol = (pos == 0 || isspace((unsigned char)metin[pos - 1]) || ispunct((unsigned char)metin[pos - 1]));
        bool bitisKontrol = (pos + eskiKelime.length() == metin.length() || isspace((unsigned char)metin[pos + eskiKelime.length()]) || ispunct((unsigned char)metin[pos + eskiKelime.length()]));

        if (baslangicKontrol && bitisKontrol) {
            metin.replace(pos, eskiKelime.length(), yeniKelime);
            pos += yeniKelime.length();
            sayac++;
        } else {
            pos += eskiKelime.length();
        }
    }

    auto bitis = chrono::high_resolution_clock::now(); 
    degistirmeSuresi = chrono::duration<double, milli>(bitis - baslangic).count();
    this->yeniKelime = yeniKelime;
    degistirmeSayisi = sayac;

    cout << "Kelime '" << eskiKelime << "' " << sayac << " kez '" << yeniKelime << "' ile degistirildi. (" << degistirmeSuresi << " ms)" << endl;

    string kayitDosyasi = dosyaYolu.empty() ? "guncel_metin.txt" : dosyaYolu;
    ofstream cikti(kayitDosyasi);
    if (cikti.is_open()) {
        cikti << metin;
        cikti.close();
        cout << "Guncel metin '" << kayitDosyasi << "' dosyasina kaydedildi." << endl;
    }
}

void Metin::raporOlustur() {
    ofstream rapor("operation_report.txt");
    if (!rapor.is_open()) {
        cout << "Rapor dosyasi olusturulamadi!" << endl;
        return;
    }

    rapor << "Toplam Kelime Sayisi: " << toplamKelime << endl;
    rapor << "Toplam Cumle Sayisi: " << toplamCumle << endl;
    rapor << "Ortalama Kelime Uzunlugu: " << ortalamaUzunluk << endl;
    rapor << "En Sik Kullanilan Kelime: " << enSikKelime << " (" << enSikFrekans << " kez)" << endl;
    rapor << "Metin Analizi Suresi: " << analizSuresi << " ms" << endl;
    rapor << "Aranan Kelime: " << arananKelime << endl;
    rapor << "Eslesme Sayisi: " << eslesmeSayisi << endl;
    rapor << "Arama Suresi: " << aramaSuresi << " ms" << endl;
    rapor << "Yeni Kelime: " << yeniKelime << endl;
    rapor << "Degistirilen Kelime Sayisi: " << degistirmeSayisi << endl;
    rapor << "Degistirme Suresi: " << degistirmeSuresi << " ms" << endl;

    rapor.close();
    cout << "Rapor 'operation_report.txt' dosyasina kaydedildi." << endl;
}