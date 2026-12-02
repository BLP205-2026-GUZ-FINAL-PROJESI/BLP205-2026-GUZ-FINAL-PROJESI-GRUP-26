#ifndef MODUL2_H
#define MODUL2_H

#include <string>
#include "ortak.h"

struct YiginDugum {
    std::string islem;
    YiginDugum* sonraki;
};

struct KuyrukDugum {
    int ogrenciNo;
    std::string adSoyad;
    std::string kitapAdi;
    KuyrukDugum* sonraki;
};

void yiginPush(YiginDugum*& tepe, const std::string& islem);
void yiginPop(YiginDugum*& tepe);
void yiginPeek(YiginDugum* tepe);
void yiginListele(YiginDugum* tepe);

void kuyrukEnqueue(KuyrukDugum*& on, KuyrukDugum*& arka);
void kuyrukDequeue(KuyrukDugum*& on, KuyrukDugum*& arka);
void kuyrukListeleFIFO(KuyrukDugum* on);

void modul2BellekTemizle(YiginDugum*& tepe, KuyrukDugum*& on, KuyrukDugum*& arka);
void modul2Menu(YiginDugum*& tepe, KuyrukDugum*& on, KuyrukDugum*& arka);

#endif