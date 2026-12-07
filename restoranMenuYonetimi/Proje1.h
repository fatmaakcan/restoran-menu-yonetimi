/*
@file
Proje1.h

@description
Bu dosya, struct yapılarını ve Proje1.c dosyasında kullanılan fonksiyonların prototiplerini
içeren bir header dosyasıdır.

@assignment
Proje 1

@date
25.11.2026 - 23.18

@author
Fatma Akcan
fatma.akcan@stu.fsm.edu.tr
*/

#ifndef PROJE1_H
#define PROJE1_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char *yemekAdi;           /* Yemeğin adı (en fazla 40 karakter)
                               */
    char **malzemeler;        /* Malzeme adlarının dizisi; her
          malzeme ayrı bir dizgidir */
    int malzemeSayisi;        /* Dizideki malzeme sayısı */
    unsigned short bolumKodu; /* Yemeğin ait olduğu menü bölümünün
   kodu */
    float fiyat;              /* Yemeğin fiyatı (TL) */
    int kalori;               /* Bir porsiyonun kalorisi (kcal) */
} Yemek;
typedef struct
{
    char *bolumAdi;           /* Bölümün adı (en fazla 30 karakter)
                               */
    unsigned short bolumKodu; /* Bölümün benzersiz kodu */
    Yemek *yemekler;          /* Bu bölüme ait yemeklerin dizisi */
    int yemekSayisi;          /* Dizideki mevcut yemek sayısı */
    int kapasite;             /* Dizinin o anki kapasitesi */
} MenuBolumu;

MenuBolumu BolumOlustur(const char *ad, unsigned short kod);
void BolumuSifirla(MenuBolumu *b);
Yemek YemekOlustur(const char *ad, const char *malzemeMetni, unsigned short kod, float fiyat, int kalori);
void YemekSifirla(Yemek *y);
int YemekEkle(MenuBolumu *menu, int bolumSayisi, Yemek yeni);
void YemekDinamikAlanTemizle(Yemek *y);
void BolumDinamikAlanTemizle(MenuBolumu *b);
void YemekBilgileriniYazdir(const Yemek *y);
void BolumBilgileriniYazdir(const MenuBolumu *b);
void TumMenuyuYazdir(const MenuBolumu *menu, int bolumSayisi);
float OrtalamaKaloriHesapla(const MenuBolumu *b);
void MalzemeIcerenYemekleriListele(const MenuBolumu *menu, int bolumSayisi, const char *malzeme);
void EnUcuzYemekleriYazdir(const MenuBolumu *menu, int bolumSayisi);
void FiyatArttir(MenuBolumu *menu, int bolumSayisi, unsigned short bolumKodu, float yuzde);
void DiziyiDosyayaYaz(const MenuBolumu *menu, int bolumSayisi);
void DosyadanDiziyeAktar(MenuBolumu **menuPtr, int *bolumSayisiPtr);
void BellekIadeEt(MenuBolumu *menu, int bolumSayisi);
#endif