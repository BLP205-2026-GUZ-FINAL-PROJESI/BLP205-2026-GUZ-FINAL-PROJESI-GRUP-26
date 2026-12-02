#ifndef MODUL1_H
#define MODUL1_H

#include <string>
#include "ortak.h"

void kitapBasaEkle(KitapDugum*& bas, KitapDugum*& son);
void kitapSonaEkle(KitapDugum*& bas, KitapDugum*& son);
void kitapArayaEkle(KitapDugum*& bas, KitapDugum*& son, int hedefId);
void kitapSilIdIle(KitapDugum*& bas, KitapDugum*& son, int silinecekId);
void kitaplariIleriListele(KitapDugum* bas);
void kitaplariTersListele(KitapDugum* son);
void katalogAnalizi(KitapDugum* bas);
void duyuruEkle(DuyuruDugum*& sonDuyuru);
void duyurulariListele(DuyuruDugum* sonDuyuru);
void dosyayaYaz(KitapDugum* bas, const std::string& dosyaAdi);
void dosyadanOkuVeGoster(const std::string& dosyaAdi);
void modul1BellekTemizle(KitapDugum*& bas, KitapDugum*& son, DuyuruDugum*& sonDuyuru);
void modul1Menu(KitapDugum*& bas, KitapDugum*& son, DuyuruDugum*& sonDuyuru);

#endif