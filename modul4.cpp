#include <iostream>
#include <queue>
#include <vector>
#include "modul4.h"
#include "ortak.h"

namespace {
    const int BIRIM_SAYISI = 6;
    const int SONSUZ = 1000000000;

    const char* BIRIM_ADLARI[BIRIM_SAYISI] = {
        "Merkez Kutuphane",
        "MYO Bilgisayar Laboratuvari",
        "Muhendislik Binasi",
        "Ogrenci Isleri",
        "Yemekhane ve Sosyal Alan",
        "Konferans Salonu"
    };

    const int MATRIS[BIRIM_SAYISI][BIRIM_SAYISI] = {
        {0, 120, 200, 150,   0,   0},
        {120, 0,  90,   0, 180,   0},
        {200, 90,  0, 110,   0, 240},
        {150,  0, 110,  0, 130, 160},
        {0,  180,  0, 130,  0, 140},
        {0,    0, 240, 160, 140,  0}
    };

    void birimListesiniYazdir() {
        std::cout << "\nKampus Birimleri:\n";
        for (int i = 0; i < BIRIM_SAYISI; ++i) {
            std::cout << "  " << i << " - " << BIRIM_ADLARI[i] << "\n";
        }
    }

    void dfsYardimci(int dugum, std::vector<bool>& ziyaret) {
        ziyaret[dugum] = true;
        std::cout << " -> " << BIRIM_ADLARI[dugum] << " (" << dugum << ")";
        for (int komsu = 0; komsu < BIRIM_SAYISI; ++komsu) {
            if (MATRIS[dugum][komsu] > 0 && !ziyaret[komsu]) {
                dfsYardimci(komsu, ziyaret);
            }
        }
    }
}

void komsulukMatrisiYazdir() {
    std::cout << "\n--- Kampus Komsuluk Matrisi (Yurume Mesafesi - Metre) ---\n";
    std::cout << "Birim\\ID |  0   1   2   3   4   5\n";
    std::cout << "---------+------------------------\n";
    for (int i = 0; i < BIRIM_SAYISI; ++i) {
        std::cout << "Birim " << i << "  |";
        for (int j = 0; j < BIRIM_SAYISI; ++j) {
            std::cout << " " << (MATRIS[i][j] < 100 ? " " : "") << MATRIS[i][j];
            if (MATRIS[i][j] == 0) std::cout << "  ";
            else std::cout << " ";
        }
        std::cout << "\n";
    }
    birimListesiniYazdir();
}

void bfsGezinme(int baslangic) {
    if (baslangic < 0 || baslangic >= BIRIM_SAYISI) {
        std::cout << "Uyari: Gecersiz birim numarasi!\n";
        return;
    }

    std::vector<bool> ziyaret(BIRIM_SAYISI, false);
    std::queue<int> kuyruk;

    ziyaret[baslangic] = true;
    kuyruk.push(baslangic);

    std::cout << "\n--- BFS Gezinme (" << BIRIM_ADLARI[baslangic] << ") ---\n";
    while (!kuyruk.empty()) {
        int aktif = kuyruk.front();
        kuyruk.pop();
        std::cout << " -> " << BIRIM_ADLARI[aktif] << " (" << aktif << ")";

        for (int komsu = 0; komsu < BIRIM_SAYISI; ++komsu) {
            if (MATRIS[aktif][komsu] > 0 && !ziyaret[komsu]) {
                ziyaret[komsu] = true;
                kuyruk.push(komsu);
            }
        }
    }
    std::cout << "\n";
}

void dfsGezinme(int baslangic) {
    if (baslangic < 0 || baslangic >= BIRIM_SAYISI) {
        std::cout << "Uyari: Gecersiz birim numarasi!\n";
        return;
    }

    std::vector<bool> ziyaret(BIRIM_SAYISI, false);
    std::cout << "\n--- DFS Gezinme (" << BIRIM_ADLARI[baslangic] << ") ---\n";
    dfsYardimci(baslangic, ziyaret);
    std::cout << "\n";
}

void dijkstraEnKisaRota(int baslangic, int hedef) {
    if (baslangic < 0 || baslangic >= BIRIM_SAYISI || hedef < 0 || hedef >= BIRIM_SAYISI) {
        std::cout << "Uyari: Gecersiz baslangic veya hedef birim numarasi!\n";
        return;
    }

    std::vector<int> mesafe(BIRIM_SAYISI, SONSUZ);
    std::vector<int> onceki(BIRIM_SAYISI, -1);
    std::vector<bool> kesin(BIRIM_SAYISI, false);

    mesafe[baslangic] = 0;

    for (int sayac = 0; sayac < BIRIM_SAYISI - 1; ++sayac) {
        int u = -1;
        int minMesafe = SONSUZ;
        for (int i = 0; i < BIRIM_SAYISI; ++i) {
            if (!kesin[i] && mesafe[i] < minMesafe) {
                minMesafe = mesafe[i];
                u = i;
            }
        }

        if (u == -1) break;
        kesin[u] = true;

        for (int v = 0; v < BIRIM_SAYISI; ++v) {
            if (!kesin[v] && MATRIS[u][v] > 0 && mesafe[u] != SONSUZ) {
                if (mesafe[u] + MATRIS[u][v] < mesafe[v]) {
                    mesafe[v] = mesafe[u] + MATRIS[u][v];
                    onceki[v] = u;
                }
            }
        }
    }

    std::cout << "\n--- Dijkstra En Kisa Rota ---\n";
    if (mesafe[hedef] == SONSUZ) {
        std::cout << "Hedefe ulasilabilir rota bulunamadi.\n";
        return;
    }

    std::vector<int> rota;
    for (int adim = hedef; adim != -1; adim = onceki[adim]) {
        rota.push_back(adim);
    }

    std::cout << "Rota: ";
    for (int i = static_cast<int>(rota.size()) - 1; i >= 0; --i) {
        std::cout << BIRIM_ADLARI[rota[i]];
        if (i > 0) std::cout << " -> ";
    }
    std::cout << "\nToplam Mesafe: " << mesafe[hedef] << " metre\n";
}

void modul4Menu() {
    while (true) {
        std::cout << "\n===  GRAF VE KAMPUS ROTA ANALIZI ===\n";
        std::cout << "1. Komsuluk Matrisini Goruntule\n";
        std::cout << "2. BFS Gezinmesi\n";
        std::cout << "3. DFS Gezinmesi\n";
        std::cout << "4. En Kisa Rota (Dijkstra)\n";
        std::cout << "0. Ana Menuye Don\n";

        int secim = secimAl(0, 4);
        if (secim == 0) {
            break;
        } else if (secim == 1) {
            komsulukMatrisiYazdir();
        } else if (secim == 2) {
            birimListesiniYazdir();
            int b = secimAl(0, BIRIM_SAYISI - 1);
            bfsGezinme(b);
        } else if (secim == 3) {
            birimListesiniYazdir();
            int b = secimAl(0, BIRIM_SAYISI - 1);
            dfsGezinme(b);
        } else if (secim == 4) {
            birimListesiniYazdir();
            std::cout << "Baslangic birimi: ";
            int b = secimAl(0, BIRIM_SAYISI - 1);
            std::cout << "Hedef birimi: ";
            int h = secimAl(0, BIRIM_SAYISI - 1);
            dijkstraEnKisaRota(b, h);
        }
    }
}