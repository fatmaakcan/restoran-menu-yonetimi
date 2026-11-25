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
        b.bolumAdi = NULL;
        b.bolumKodu = 0;
        b.yemekler = NULL;
        b.yemekSayisi = 0;
        b.kapasite = 0;
        return b;
    }

    b.bolumAdi = (char *)malloc((strlen(ad) + 1) * sizeof(char));
    if (b.bolumAdi != NULL)
    {

        strcpy(b.bolumAdi, ad);
        b.kapasite = 2;
        b.yemekler = (Yemek *)malloc(b.kapasite * sizeof(Yemek));
        if (b.yemekler != NULL)
        {
            b.yemekSayisi = 0;
            b.bolumKodu = kod;
            return b;
        }
    }
    free(b.bolumAdi);
    free(b.yemekler);
}
