#include <iostream>
#include <fstream>
#include <sstream>
#include "modul1.h"

namespace {
    KitapDugum* yeniKitapDugumuOlustur() {
        KitapDugum* yeni = new KitapDugum;
        yeni->id = tamSayiAl("Kitap ID: ");
        yeni->ad = satirOku("Kitap Adi: ");
        yeni->yazar = satirOku("Yazar Adi: ");
        yeni->sayfa = tamSayiAl("Sayfa Sayisi: ");
        while (yeni->sayfa <= 0) {
            std::cout << "Uyari: Sayfa sayisi 0'dan buyuk olmalidir!\n";
            yeni->sayfa = tamSayiAl("Sayfa Sayisi: ");
        }
        yeni->onceki = nullptr;
        yeni->sonraki = nullptr;
        return yeni;
    }
}

void kitapBasaEkle(KitapDugum*& bas, KitapDugum*& son) {
    std::cout << "\n--- Kitap Basa Ekle ---\n";
    KitapDugum* yeni = yeniKitapDugumuOlustur();

    if (bas == nullptr) {
        bas = son = yeni;
    } else {
        yeni->sonraki = bas;
        bas->onceki = yeni;
        bas = yeni;
    }
    std::cout << "[OK] Kitap listenin basina eklendi.\n";
}

void kitapSonaEkle(KitapDugum*& bas, KitapDugum*& son) {
    std::cout << "\n--- Kitap Sona Ekle ---\n";
    KitapDugum* yeni = yeniKitapDugumuOlustur();

    if (son == nullptr) {
        bas = son = yeni;
    } else {
        son->sonraki = yeni;
        yeni->onceki = son;
        son = yeni;
    }
    std::cout << "[OK] Kitap listenin sonuna eklendi.\n";
}

void kitapArayaEkle(KitapDugum*& bas, KitapDugum*& son, int hedefId) {
    if (bas == nullptr) {
        std::cout << "Uyari: Liste bos, hedef ID bulunamadi.\n";
        return;
    }

    KitapDugum* gezici = bas;
    while (gezici != nullptr && gezici->id != hedefId) {
        gezici = gezici->sonraki;
    }

    if (gezici == nullptr) {
        std::cout << "Uyari: " << hedefId << " ID'li kitap bulunamadi!\n";
        return;
    }

    std::cout << "\n--- Hedef ID (" << hedefId << ") Oncesine Kitap Ekle ---\n";
    KitapDugum* yeni = yeniKitapDugumuOlustur();

    if (gezici == bas) {
        yeni->sonraki = bas;
        bas->onceki = yeni;
        bas = yeni;
    } else {
        yeni->onceki = gezici->onceki;
        yeni->sonraki = gezici;
        gezici->onceki->sonraki = yeni;
        gezici->onceki = yeni;
    }
    std::cout << "[OK] Kitap ID " << hedefId << " oncesine eklendi.\n";
}

void kitapSilIdIle(KitapDugum*& bas, KitapDugum*& son, int silinecekId) {
    if (bas == nullptr) {
        std::cout << "Uyari: Kitap listesi bos, silme yapilamaz.\n";
        return;
    }

    KitapDugum* gezici = bas;
    while (gezici != nullptr && gezici->id != silinecekId) {
        gezici = gezici->sonraki;
    }

    if (gezici == nullptr) {
        std::cout << "Uyari: " << silinecekId << " ID'li kitap bulunamadi!\n";
        return;
    }

    if (gezici == bas && gezici == son) {
        bas = son = nullptr;
    } else if (gezici == bas) {
        bas = bas->sonraki;
        bas->onceki = nullptr;
    } else if (gezici == son) {
        son = son->onceki;
        son->sonraki = nullptr;
    } else {
        gezici->onceki->sonraki = gezici->sonraki;
        gezici->sonraki->onceki = gezici->onceki;
    }

    delete gezici;
    std::cout << "[OK] ID " << silinecekId << " olan kitap silindi.\n";
}

void kitaplariIleriListele(KitapDugum* bas) {
    std::cout << "\n--- Kitaplar (Bastan Sona / next) ---\n";
    if (bas == nullptr) {
        std::cout << "Liste bos.\n";
        return;
    }
    KitapDugum* gezici = bas;
    while (gezici != nullptr) {
        std::cout << "ID: " << gezici->id
                  << " | Ad: " << gezici->ad
                  << " | Yazar: " << gezici->yazar
                  << " | Sayfa: " << gezici->sayfa << "\n";
        gezici = gezici->sonraki;
    }
}

void kitaplariTersListele(KitapDugum* son) {
    std::cout << "\n--- Kitaplar (Sondan Basa / prev) ---\n";
    if (son == nullptr) {
        std::cout << "Liste bos.\n";
        return;
    }
    KitapDugum* gezici = son;
    while (gezici != nullptr) {
        std::cout << "ID: " << gezici->id
                  << " | Ad: " << gezici->ad
                  << " | Yazar: " << gezici->yazar
                  << " | Sayfa: " << gezici->sayfa << "\n";
        gezici = gezici->onceki;
    }
}

void katalogAnalizi(KitapDugum* bas) {
    std::cout << "\n--- Katalog Analizi ---\n";
    if (bas == nullptr) {
        std::cout << "Katalog bos, analiz yapilamadi.\n";
        return;
    }

    int toplamKitap = 0;
    long long toplamSayfa = 0;
    int minSayfa = bas->sayfa;
    int maxSayfa = bas->sayfa;
    std::string minKitap = bas->ad;
    std::string maxKitap = bas->ad;

    KitapDugum* gezici = bas;
    while (gezici != nullptr) {
        toplamKitap++;
        toplamSayfa += gezici->sayfa;
        if (gezici->sayfa < minSayfa) {
            minSayfa = gezici->sayfa;
            minKitap = gezici->ad;
        }
        if (gezici->sayfa > maxSayfa) {
            maxSayfa = gezici->sayfa;
            maxKitap = gezici->ad;
        }
        gezici = gezici->sonraki;
    }

    double ortalama = static_cast<double>(toplamSayfa) / toplamKitap;
    std::cout << "Toplam Kitap Sayisi  : " << toplamKitap << "\n";
    std::cout << "Toplam Sayfa Sayisi  : " << toplamSayfa << "\n";
    std::cout << "Ortalama Sayfa Sayisi: " << ortalama << "\n";
    std::cout << "En Az Sayfali Kitap  : " << minKitap << " (" << minSayfa << " sayfa)\n";
    std::cout << "En Cok Sayfali Kitap : " << maxKitap << " (" << maxSayfa << " sayfa)\n";

    int esik = tamSayiAl("Filtrelenecek minimum sayfa esigini girin: ");
    std::cout << "--- " << esik << " Sayfa Uzerindeki Kitaplar ---\n";
    bool varMi = false;
    gezici = bas;
    while (gezici != nullptr) {
        if (gezici->sayfa > esik) {
            std::cout << "ID: " << gezici->id << " | Ad: " << gezici->ad << " (" << gezici->sayfa << " sayfa)\n";
            varMi = true;
        }
        gezici = gezici->sonraki;
    }
    if (!varMi) {
        std::cout << "Bu sayfa esigini asan kitap bulunamadi.\n";
    }
}

void duyuruEkle(DuyuruDugum*& sonDuyuru) {
    std::cout << "\n--- Yeni Duyuru Ekle (Dairesel Liste) ---\n";
    DuyuruDugum* yeni = new DuyuruDugum;
    yeni->no = tamSayiAl("Duyuru No: ");
    yeni->baslik = satirOku("Duyuru Basligi: ");
    yeni->icerik = satirOku("Duyuru Icerigi: ");

    if (sonDuyuru == nullptr) {
        sonDuyuru = yeni;
        yeni->sonraki = yeni;
    } else {
        yeni->sonraki = sonDuyuru->sonraki;
        sonDuyuru->sonraki = yeni;
        sonDuyuru = yeni;
    }
    std::cout << "[OK] Duyuru dairesel listeye eklendi.\n";
}

void duyurulariListele(DuyuruDugum* sonDuyuru) {
    std::cout << "\n--- Duyuru Panosu (Tek Tam Tur) ---\n";
    if (sonDuyuru == nullptr) {
        std::cout << "Duyuru bulunmuyor.\n";
        return;
    }

    DuyuruDugum* baslangic = sonDuyuru->sonraki;
    DuyuruDugum* gezici = baslangic;
    do {
        std::cout << "[" << gezici->no << "] " << gezici->baslik << " - " << gezici->icerik << "\n";
        gezici = gezici->sonraki;
    } while (gezici != baslangic);
}

void dosyayaYaz(KitapDugum* bas, const std::string& dosyaAdi) {
    std::ofstream dosya(dosyaAdi.c_str());
    if (!dosya.is_open()) {
        std::cout << "Hata: " << dosyaAdi << " dosyasi acilamadi!\n";
        return;
    }

    KitapDugum* gezici = bas;
    while (gezici != nullptr) {
        dosya << gezici->id << "|" << gezici->ad << "|" << gezici->yazar << "|" << gezici->sayfa << "\n";
        gezici = gezici->sonraki;
    }
    dosya.close();
    std::cout << "[OK] Katalog '" << dosyaAdi << "' dosyasina yazildi.\n";
}

void dosyadanOkuVeGoster(const std::string& dosyaAdi) {
    std::ifstream dosya(dosyaAdi.c_str());
    if (!dosya.is_open()) {
        std::cout << "Uyari: '" << dosyaAdi << "' dosyasi bulunamadi veya acilamadi.\n";
        return;
    }

    std::cout << "\n--- Dosyadan Okunan Kayitlar (" << dosyaAdi << ") ---\n";
    std::string satir;
    int sayac = 0;
    while (std::getline(dosya, satir)) {
        if (satir.empty()) continue;
        std::stringstream ss(satir);
        std::string idStr, ad, yazar, sayfaStr;

        if (std::getline(ss, idStr, '|') &&
            std::getline(ss, ad, '|') &&
            std::getline(ss, yazar, '|') &&
            std::getline(ss, sayfaStr)) {
            std::cout << "ID: " << idStr
                      << " | Ad: " << ad
                      << " | Yazar: " << yazar
                      << " | Sayfa: " << sayfaStr << "\n";
            sayac++;
        }
    }
    if (sayac == 0) {
        std::cout << "Dosyada kayit bulunamadi.\n";
    }
    dosya.close();
}

void modul1BellekTemizle(KitapDugum*& bas, KitapDugum*& son, DuyuruDugum*& sonDuyuru) {
    while (bas != nullptr) {
        KitapDugum* sil = bas;
        bas = bas->sonraki;
        delete sil;
    }
    son = nullptr;

    if (sonDuyuru != nullptr) {
        DuyuruDugum* baslangic = sonDuyuru->sonraki;
        sonDuyuru->sonraki = nullptr;
        while (baslangic != nullptr) {
            DuyuruDugum* sil = baslangic;
            baslangic = baslangic->sonraki;
            delete sil;
        }
        sonDuyuru = nullptr;
    }
}

void modul1Menu(KitapDugum*& bas, KitapDugum*& son, DuyuruDugum*& sonDuyuru) {
    const std::string dosyaAdi = "katalog.txt";
    while (true) {
        std::cout << "\n===  BAGLI LISTELER VE DOSYA ISLEMLERI ===\n";
        std::cout << "1. Kitap Ekle\n";
        std::cout << "2. Kitap Sona Ekle\n";
        std::cout << "3. Kitap Araya Ekle ( ID Oncesine)\n";
        std::cout << "4. Kitap Sil (ID ile)\n";
        std::cout << "5. Kitaplari Bastan Sona Listele \n";
        std::cout << "6. Kitaplari Ters Listele \n";
        std::cout << "7. Katalog Analizi\n";
        std::cout << "8. Duyuru Ekle / Duyurulari Listele\n";
        std::cout << "9. Dosyaya Yaz \n";
        std::cout << "0. Ana Menuye Don\n";

        int secim = secimAl(0, 9);
        if (secim == 0) {
            break;
        } else if (secim == 1) {
            kitapBasaEkle(bas, son);
        } else if (secim == 2) {
            kitapSonaEkle(bas, son);
        } else if (secim == 3) {
            int hedef = tamSayiAl("Hangi ID'nin oncesine eklensin?: ");
            kitapArayaEkle(bas, son, hedef);
        } else if (secim == 4) {
            int silId = tamSayiAl("Silinecek Kitap ID: ");
            kitapSilIdIle(bas, son, silId);
        } else if (secim == 5) {
            kitaplariIleriListele(bas);
        } else if (secim == 6) {
            kitaplariTersListele(son);
        } else if (secim == 7) {
            katalogAnalizi(bas);
        } else if (secim == 8) {
            std::cout << "1. Yeni Duyuru Ekle | 2. Duyurulari Listele\n";
            int dSecim = secimAl(1, 2);
            if (dSecim == 1) duyuruEkle(sonDuyuru);
            else duyurulariListele(sonDuyuru);
        } else if (secim == 9) {
            dosyayaYaz(bas, dosyaAdi);
            dosyadanOkuVeGoster(dosyaAdi);
        }
    }
}