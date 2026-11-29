#include "Kume.hpp"
#include <fstream>      // dosya okuma ve yazma islemleri icin
#include <algorithm>    // kume islemleri icin set_union, set_intersection, set_difference fonksiyonlari
#include <chrono>       // zaman olcumu icin
#include <iterator>     // back_inserter icin
#include <nlohmann/json.hpp>    // JSON islemleri icin nlohmann/json kutuphanesi

using json = nlohmann::json;

Kume::Kume() {}

Kume::Kume(const vector<int>& elemanlar) : elemanlar(elemanlar) {
    tekrarlariTemizle();
}

void Kume::tekrarlariTemizle() {
    sort(elemanlar.begin(), elemanlar.end());
    auto son = unique(elemanlar.begin(), elemanlar.end());
    elemanlar.erase(son, elemanlar.end());
}

bool Kume::jsonOkuma(const string& dosyaAdi, Kume& kumeA, Kume& kumeB) {
    ifstream dosya(dosyaAdi);
    if (!dosya.is_open()) {
        cerr << "Hata: '" << dosyaAdi << "' dosyasi bulunamadi veya acilamadi!" << endl;
        return false;
    }

    // Dosya tamamen boşsa direkt uyar
    if (dosya.peek() == ifstream::traits_type::eof()) {
        cerr << "Hata: '" << dosyaAdi << "' dosyasinin ici bos!" << endl;
        dosya.close();
        return false;
    }

    json veri;
    try {
        dosya >> veri;
    } catch (const json::parse_error& e) {
        cerr << "Hata: '" << dosyaAdi << "' gecerli bir JSON formatinda degil!" << endl;
        dosya.close();
        return false;
    }

    // JSON içinde en az 2 liste var mı kontrol et
    if (!veri.is_object() || veri.size() < 2) {
        cerr << "Hata: JSON dosyasinda en az iki sayi listesi bulunmalidir!" << endl;
        dosya.close();
        return false;
    }

    try {
        auto it = veri.begin();
        kumeA = Kume(it.value().get<vector<int>>());
        ++it;
        kumeB = Kume(it.value().get<vector<int>>());
    } catch (const json::type_error& e) {
        cerr << "Hata: JSON icindeki listeler sadece tam sayilardan (int) olusmalidir!" << endl;
        dosya.close();
        return false;
    }

    dosya.close();
    return true;
}

Kume Kume::KumeBirlesim(const Kume& digerKume) const {
    vector<int> sonuc;
    set_union(
        elemanlar.begin(), elemanlar.end(),
        digerKume.elemanlar.begin(), digerKume.elemanlar.end(),
        back_inserter(sonuc)    // sonuc vektorune ekleme islemi
    );
    return Kume(sonuc);     // yeni Kume nesnesi olusturulup geri dondurulur
}

Kume Kume::KumeKesisim(const Kume& digerKume) const {
    vector<int> sonuc;
    set_intersection(
        elemanlar.begin(), elemanlar.end(),
        digerKume.elemanlar.begin(), digerKume.elemanlar.end(),
        back_inserter(sonuc)
    );
    return Kume(sonuc);
}

Kume Kume::KumeFark(const Kume& digerKume) const {
    vector<int> sonuc;
    set_difference(
        elemanlar.begin(), elemanlar.end(),
        digerKume.elemanlar.begin(), digerKume.elemanlar.end(),
        back_inserter(sonuc)
    );
    return Kume(sonuc);
}

double Kume::gecenZamanHesapla(function<void()> islem) {
    auto baslangic = chrono::high_resolution_clock::now();
    islem();    // verilen islemi calistir
    auto bitis = chrono::high_resolution_clock::now();

    chrono::duration<double, micro> sure = bitis - baslangic;
    return sure.count();
}

void Kume::jsonYazma(const string& dosyaAdi, const Kume& digerKume) const {
    Kume birlesim, kesisim, farkAB, farkBA;

    double sureBirlesim = gecenZamanHesapla([&]() {
        birlesim = KumeBirlesim(digerKume);
    });

    double sureKesisim = gecenZamanHesapla([&]() {
        kesisim = KumeKesisim(digerKume);
    });

    double sureFarkAB = gecenZamanHesapla([&]() {
        farkAB = KumeFark(digerKume);
    });

    double sureFarkBA = gecenZamanHesapla([&]() {
        farkBA = digerKume.KumeFark(*this);
    });

    json cikti;
    cikti["birlesim"] = {
        {"sonuc", birlesim.getElemanlar()},
        {"sure_mikrosaniye", sureBirlesim}
    };
    cikti["kesisim"] = {
        {"sonuc", kesisim.getElemanlar()},
        {"sure_mikrosaniye", sureKesisim}
    };
    cikti["fark_A_B"] = {
        {"sonuc", farkAB.getElemanlar()},
        {"sure_mikrosaniye", sureFarkAB}
    };
    cikti["fark_B_A"] = {
        {"sonuc", farkBA.getElemanlar()},
        {"sure_mikrosaniye", sureFarkBA}
    };

    ofstream dosya(dosyaAdi);
    if (!dosya.is_open()) {
        cerr << "Hata: " << dosyaAdi << " olusturulamadi!" << endl;
        return;
    }

    dosya << cikti.dump(4);     // JSON verisini dosyaya yaz, 4 bosluk ile girintile
    dosya.close();
    cout << "Islemler tamamlandi. Sonuclar '" << dosyaAdi << "' dosyasina kaydedildi." << endl;
}

const vector<int>& Kume::getElemanlar() const {
    return elemanlar;
}