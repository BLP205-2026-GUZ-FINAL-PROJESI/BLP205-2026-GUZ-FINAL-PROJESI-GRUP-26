#include <iostream>
#include "ortak.h"
#include "modul1.h"
#include "modul2.h"
#include "modul3.h"
#include "modul4.h"

int main() {
    KitapDugum* kitapBas = nullptr;
    KitapDugum* kitapSon = nullptr;
    DuyuruDugum* duyuruSon = nullptr;

    YiginDugum* yiginTepe = nullptr;
    KuyrukDugum* kuyrukOn = nullptr;
    KuyrukDugum* kuyrukArka = nullptr;

    while (true) {
        std::cout << "\n======================================================\n";
        std::cout << "    KAMPUS KUTUPHANE VE OGRENCI OTOMASYONU\n";
        std::cout << "======================================================\n";
        std::cout << "1. Modul 1: Bagli Listeler ve Dosya Islemleri\n";
        std::cout << "2. Modul 2: Yigin  ve Kuyruk \n";
        std::cout << "3. Modul 3: Siralama ve Arama Algoritmalari\n";
        std::cout << "4. Modul 4: Graf ve Kampus Rota Analizi\n";
        std::cout << "0. Bellegi Temizle ve Cikis\n";

        int secim = secimAl(0, 4);

        switch (secim) {
            case 1:
                modul1Menu(kitapBas, kitapSon, duyuruSon);
                break;
            case 2:
                modul2Menu(yiginTepe, kuyrukOn, kuyrukArka);
                break;
            case 3:
                modul3Menu(kitapBas);
                break;
            case 4:
                modul4Menu();
                break;
            case 0:
                modul1BellekTemizle(kitapBas, kitapSon, duyuruSon);
                modul2BellekTemizle(yiginTepe, kuyrukOn, kuyrukArka);
                std::cout << "[OK] Dinamik bellek temizlendi. Programdan cikiliyor.\n";
                return 0;
        }
    }
}