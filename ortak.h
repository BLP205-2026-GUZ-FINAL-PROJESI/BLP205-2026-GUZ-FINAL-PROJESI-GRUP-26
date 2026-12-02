#ifndef ORTAK_H
#define ORTAK_H

#include <iostream>
#include <string>
#include <limits>

struct KitapDugum {
    int id;
    std::string ad;
    std::string yazar;
    int sayfa;
    KitapDugum* onceki;
    KitapDugum* sonraki;
};

struct DuyuruDugum {
    int no;
    std::string baslik;
    std::string icerik;
    DuyuruDugum* sonraki;
};

inline int secimAl(int minDeger, int maxDeger) {
    int secim;
    while (true) {
        std::cout << "Seciminiz (" << minDeger << "-" << maxDeger << "): ";
        if (std::cin >> secim) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (secim >= minDeger && secim <= maxDeger) {
                return secim;
            }
            std::cout << "Uyari: Lutfen " << minDeger << " ile " << maxDeger << " arasinda bir sayi girin!\n";
        } else {
            std::cout << "Uyari: Gecersiz giris! Lutfen sadece sayi girin.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

inline int tamSayiAl(const std::string& mesaj) {
    int deger;
    while (true) {
        std::cout << mesaj;
        if (std::cin >> deger) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return deger;
        }
        std::cout << "Uyari: Gecersiz sayi! Tekrar girin.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

inline std::string satirOku(const std::string& mesaj) {
    std::string metin;
    std::cout << mesaj;
    std::getline(std::cin, metin);
    while (metin.empty()) {
        std::cout << "Uyari: Bu alan bos birakilamaz, tekrar girin: ";
        std::getline(std::cin, metin);
    }
    return metin;
}

#endif