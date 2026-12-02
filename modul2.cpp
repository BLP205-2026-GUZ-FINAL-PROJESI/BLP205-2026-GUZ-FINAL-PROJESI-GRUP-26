#include <iostream>
#include "modul2.h"

void yiginPush(YiginDugum*& tepe, const std::string& islem) {
    YiginDugum* yeni = new YiginDugum;
    yeni->islem = islem;
    yeni->sonraki = tepe;
    tepe = yeni;
    std::cout << "[OK] Islem yigina eklendi (Push).\n";
}

void yiginPop(YiginDugum*& tepe) {
    if (tepe == nullptr) {
        std::cout << "Uyari: Yigin bos, cikarilacak kayit yok!\n";
        return;
    }
    YiginDugum* sil = tepe;
    std::cout << "[OK] Yigindan cikarilan (Pop): " << sil->islem << "\n";
    tepe = tepe->sonraki;
    delete sil;
}

void yiginPeek(YiginDugum* tepe) {
    if (tepe == nullptr) {
        std::cout << "Uyari: Yigin bos, en ust kayit yok!\n";
        return;
    }
    std::cout << "En Ust Kayit (Peek/Top): " << tepe->islem << "\n";
}

void yiginListele(YiginDugum* tepe) {
    std::cout << "\n--- Islem Gecmisi Yigini  ---\n";
    if (tepe == nullptr) {
        std::cout << "Yigin bos.\n";
        return;
    }
    YiginDugum* gezici = tepe;
    int sira = 1;
    while (gezici != nullptr) {
        std::cout << sira++ << ". " << gezici->islem << "\n";
        gezici = gezici->sonraki;
    }
}

void kuyrukEnqueue(KuyrukDugum*& on, KuyrukDugum*& arka) {
    std::cout << "\n--- Odunc Bekleme Kuyruguna Ekle  ---\n";
    KuyrukDugum* yeni = new KuyrukDugum;
    yeni->ogrenciNo = tamSayiAl("Ogrenci No: ");
    yeni->adSoyad = satirOku("Ogrenci Ad Soyad: ");
    yeni->kitapAdi = satirOku("Talep Edilen Kitap: ");
    yeni->sonraki = nullptr;

    if (arka == nullptr) {
        on = arka = yeni;
    } else {
        arka->sonraki = yeni;
        arka = yeni;
    }
    std::cout << "[OK] Ogrenci kuyrugun sonuna eklendi.\n";
}

void kuyrukDequeue(KuyrukDugum*& on, KuyrukDugum*& arka) {
    if (on == nullptr) {
        std::cout << "Uyari: Bekleyen ogrenci kuyrugu bos!\n";
        return;
    }
    KuyrukDugum* sil = on;
    std::cout << "[OK] Hizmet verildi ve kuyruktan cikarildi : "
              << sil->ogrenciNo << " - " << sil->adSoyad
              << " (" << sil->kitapAdi << ")\n";
    on = on->sonraki;
    if (on == nullptr) {
        arka = nullptr;
    }
    delete sil;
}

void kuyrukListeleFIFO(KuyrukDugum* on) {
    std::cout << "\n--- Bekleyen Ogrenci Kuyrugu  ---\n";
    if (on == nullptr) {
        std::cout << "Kuyruk bos.\n";
        return;
    }
    KuyrukDugum* gezici = on;
    int sira = 1;
    while (gezici != nullptr) {
        std::cout << sira++ << ". [" << gezici->ogrenciNo << "] "
                  << gezici->adSoyad << " -> " << gezici->kitapAdi << "\n";
        gezici = gezici->sonraki;
    }
}

void modul2BellekTemizle(YiginDugum*& tepe, KuyrukDugum*& on, KuyrukDugum*& arka) {
    while (tepe != nullptr) {
        YiginDugum* sil = tepe;
        tepe = tepe->sonraki;
        delete sil;
    }
    while (on != nullptr) {
        KuyrukDugum* sil = on;
        on = on->sonraki;
        delete sil;
    }
    arka = nullptr;
}

void modul2Menu(YiginDugum*& tepe, KuyrukDugum*& on, KuyrukDugum*& arka) {
    while (true) {
        std::cout << "\n===  YIGIN  VE KUYRUK  ===\n";
        std::cout << "1. Yigina Islem Ekle \n";
        std::cout << "2. Yigindan Islem Cikar \n";
        std::cout << "3. En Ust Islemi Gor  ve Yigini Listele\n";
        std::cout << "4. Kuyruga Ogrenci Ekle \n";
        std::cout << "5. Siradaki Ogrenciye Hizmet Ver \n";
        std::cout << "6. Bekleyen Kuyrugu Listele \n";
        std::cout << "0. Ana Menuye Don\n";

        int secim = secimAl(0, 6);
        if (secim == 0) {
            break;
        } else if (secim == 1) {
            std::string islem = satirOku("Islem aciklamasi: ");
            yiginPush(tepe, islem);
        } else if (secim == 2) {
            yiginPop(tepe);
        } else if (secim == 3) {
            yiginPeek(tepe);
            yiginListele(tepe);
        } else if (secim == 4) {
            kuyrukEnqueue(on, arka);
        } else if (secim == 5) {
            kuyrukDequeue(on, arka);
        } else if (secim == 6) {
            kuyrukListeleFIFO(on);
        }
    }
}