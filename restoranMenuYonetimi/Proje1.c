/*
@file
Proje1.c

@description

@assignment
Proje 1

@date
25.11.2026 - 23.18

@author
Fatma Akcan
fatma.akcan@stu.fsm.edu.tr
*/

#include <stdio.h>
#include "Proje1.h"

MenuBolumu BolumOlustur(const char *ad, unsigned short kod)
{
    int size = strlen(ad);
    MenuBolumu b;
    if (size > 30)
    {
        printf("Hata! Bolum adi en fazla 30 karakter icermelidir.");
        BolumuSifirla(&b);
        return b;
    }

    b.bolumAdi = (char *)malloc((strlen(ad) + 1) * sizeof(char));
    if (b.bolumAdi == NULL)

    {
        free(b.bolumAdi);
        BolumuSifirla(&b);
        return b;
    }
    strcpy(b.bolumAdi, ad);
    b.kapasite = 2;
    b.yemekler = (Yemek *)malloc(b.kapasite * sizeof(Yemek));
    if (b.yemekler == NULL)
    {
        free(b.bolumAdi);
        BolumuSifirla(&b);

        return b;
    }

    b.bolumKodu = kod;
    b.yemekSayisi = 0;
    return b;
}

void BolumuSifirla(MenuBolumu *b) /*Bu fonksiyon eğer malloc ile heap'te alan ayrılamamışsa ilgili struct'ı sıfırlayıp o şekilde döndürmek için yazılmıştır.*/
{
    b->bolumAdi = NULL;
    b->bolumKodu = 0;
    b->yemekler = NULL;
    b->yemekSayisi = 0;
    b->kapasite = 0;
}
