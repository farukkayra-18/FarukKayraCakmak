#ifndef KUME_HPP
#define KUME_HPP

#include <iostream>
#include <vector>
#include <string>
#include <functional>

using namespace std;

class Kume {
private:
    vector<int> elemanlar;
    void tekrarlariTemizle();

public:
    Kume();
    Kume(const vector<int>& elemanlar);

    static bool jsonOkuma(const string& dosyaAdi, Kume& kumeA, Kume& kumeB);
    void jsonYazma(const string& dosyaAdi, const Kume& digerKume) const;

    Kume KumeBirlesim(const Kume& digerKume) const;
    Kume KumeKesisim(const Kume& digerKume) const;
    Kume KumeFark(const Kume& digerKume) const;

    static double gecenZamanHesapla(function<void()> islem);
    const vector<int>& getElemanlar() const;
};

#endif