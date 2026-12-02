#include <iostream>
#include <algorithm>
#include "modul3.h"

namespace {
    struct KitapKayit {
        int id;
        std::string ad;
        std::string yazar;
        int sayfa;
    };

    int listeyiDiziyeAktar(KitapDugum* bas, KitapKayit*& dizi) {
        dizi = nullptr;
        int n = 0;
        KitapDugum* gezici = bas;
        while (gezici != nullptr) {
            n++;
            gezici = gezici->sonraki;
        }
        if (n == 0) return 0;

        dizi = new KitapKayit[n];
        gezici = bas;
        int i = 0;
        while (gezici != nullptr) {
            dizi[i].id = gezici->id;
            dizi[i].ad = gezici->ad;
            dizi[i].yazar = gezici->yazar;
            dizi[i].sayfa = gezici->sayfa;
            i++;
            gezici = gezici->sonraki;
        }
        return n;
    }

    void diziYazdir(KitapKayit* dizi, int n) {
        for (int i = 0; i < n; ++i) {
            std::cout << "  ID: " << dizi[i].id
                      << " | Ad: " << dizi[i].ad
                      << " | Sayfa: " << dizi[i].sayfa << "\n";
        }
    }

    void quickSortYardimci(KitapKayit* dizi, int sol, int sag, long long& karsilastirma, long long& takas) {
        if (sol >= sag) return;
        int pivot = dizi[sag].id;
        int i = sol - 1;
        for (int j = sol; j < sag; ++j) {
            karsilastirma++;
            if (dizi[j].id <= pivot) {
                i++;
                if (i != j) {
                    std::swap(dizi[i], dizi[j]);
                    takas++;
                }
            }
        }
        if (i + 1 != sag) {
            std::swap(dizi[i + 1], dizi[sag]);
            takas++;
        }
        int pIndex = i + 1;
        quickSortYardimci(dizi, sol, pIndex - 1, karsilastirma, takas);
        quickSortYardimci(dizi, pIndex + 1, sag, karsilastirma, takas);
    }
}

void bubbleSortSayfa(KitapDugum* bas) {
    KitapKayit* dizi = nullptr;
    int n = listeyiDiziyeAktar(bas, dizi);
    if (n == 0) {
        std::cout << "\nUyari: Siralanacak kitap kaydi yok.\n";
        return;
    }

    long long karsilastirma = 0, takas = 0;
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - 1 - i; ++j) {
            karsilastirma++;
            if (dizi[j].sayfa > dizi[j + 1].sayfa) {
                std::swap(dizi[j], dizi[j + 1]);
                takas++;
            }
        }
    }

    std::cout << "\n--- Bubble Sort (Sayfa Sayisina Gore) ---\n";
    diziYazdir(dizi, n);
    std::cout << "Karsilastirma Sayisi: " << karsilastirma << " | Takas Sayisi: " << takas << "\n";
    delete[] dizi;
}

void insertionSortSayfa(KitapDugum* bas) {
    KitapKayit* dizi = nullptr;
    int n = listeyiDiziyeAktar(bas, dizi);
    if (n == 0) {
        std::cout << "\nUyari: Siralanacak kitap kaydi yok.\n";
        return;
    }

    long long karsilastirma = 0, kaydirma = 0;
    for (int i = 1; i < n; ++i) {
        KitapKayit anahtar = dizi[i];
        int j = i - 1;
        while (j >= 0) {
            karsilastirma++;
            if (dizi[j].sayfa > anahtar.sayfa) {
                dizi[j + 1] = dizi[j];
                kaydirma++;
                j--;
            } else {
                break;
            }
        }
        dizi[j + 1] = anahtar;
    }

    std::cout << "\n--- Insertion Sort (Sayfa Sayisina Gore) ---\n";
    diziYazdir(dizi, n);
    std::cout << "Karsilastirma Sayisi: " << karsilastirma << " | Kaydirma Sayisi: " << kaydirma << "\n";
    delete[] dizi;
}

void quickSortVeBinarySearchId(KitapDugum* bas) {
    KitapKayit* dizi = nullptr;
    int n = listeyiDiziyeAktar(bas, dizi);
    if (n == 0) {
        std::cout << "\nUyari: Siralanacak veya aranacak kitap kaydi yok.\n";
        return;
    }

    long long karsilastirma = 0, takas = 0;
    quickSortYardimci(dizi, 0, n - 1, karsilastirma, takas);

    std::cout << "\n--- Quick Sort (ID'ye Gore Sirali Dizi) ---\n";
    diziYazdir(dizi, n);
    std::cout << "Karsilastirma Sayisi: " << karsilastirma << " | Takas Sayisi: " << takas << "\n";

    int arananId = tamSayiAl("\nBinary Search ile aranacak Kitap ID: ");
    int sol = 0, sag = n - 1, adim = 0, bulunanIndex = -1;

    while (sol <= sag) {
        adim++;
        int orta = sol + (sag - sol) / 2;
        if (dizi[orta].id == arananId) {
            bulunanIndex = orta;
            break;
        } else if (dizi[orta].id < arananId) {
            sol = orta + 1;
        } else {
            sag = orta - 1;
        }
    }

    std::cout << "Arama Adim Sayisi: " << adim << "\n";
    if (bulunanIndex != -1) {
        std::cout << "[OK] Kayit bulundu -> ID: " << dizi[bulunanIndex].id
                  << " | Ad: " << dizi[bulunanIndex].ad
                  << " | Yazar: " << dizi[bulunanIndex].yazar
                  << " | Sayfa: " << dizi[bulunanIndex].sayfa << "\n";
    } else {
        std::cout << "[!] ID " << arananId << " dizide bulunamadi.\n";
    }

    delete[] dizi;
}

void modul3Menu(KitapDugum* bas) {
    while (true) {
        std::cout << "\n=== SIRALAMA VE ARAMA ALGORITMALARI ===\n";
        std::cout << "1. Bubble Sort (Sayfa Sayisina Gore)\n";
        std::cout << "2. Insertion Sort (Sayfa Sayisina Gore)\n";
        std::cout << "3. Quick Sort (ID'ye Gore) \n";
        std::cout << "0. Ana Menuye Don\n";

        int secim = secimAl(0, 3);
        if (secim == 0) {
            break;
        } else if (secim == 1) {
            bubbleSortSayfa(bas);
        } else if (secim == 2) {
            insertionSortSayfa(bas);
        } else if (secim == 3) {
            quickSortVeBinarySearchId(bas);
        }
    }
}