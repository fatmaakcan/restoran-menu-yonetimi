/*
@file
main.c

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
#include <stdlib.h>
#include "Proje1.h"

int main(void)
{
    int bolumSayisi = 4;
    MenuBolumu *menu = (MenuBolumu *)malloc((size_t)bolumSayisi * sizeof(MenuBolumu));
    if (menu == NULL)
    {
        printf("Hata! Ana menu dizisi olusturulamadi.\n");
        return 1;
    }

    printf("=== Test 1: Bolumlerin olusturulmasi ===\n");
    menu[0] = BolumOlustur("Corbalar", 1);
    menu[1] = BolumOlustur("Ana Yemekler", 2);
    menu[2] = BolumOlustur("Tatlilar", 3);
    menu[3] = BolumOlustur("Icecekler", 4);

    printf("=== Test 2: Yemek ekleme ve kapasite artisi (2 -> 4) ===\n");
    YemekEkle(menu, bolumSayisi, YemekOlustur("Mercimek Corbasi", "kirmizi mercimek,sogan,havuc", 1, 95.0f, 180));
    YemekEkle(menu, bolumSayisi, YemekOlustur("Menemen", "domates,biber,yumurta", 2, 150.0f, 320));
    YemekEkle(menu, bolumSayisi, YemekOlustur("Karniyarik", "patlican,kiyma,sogan,domates,biber", 2, 260.0f, 540));
    YemekEkle(menu, bolumSayisi, YemekOlustur("Manti", "hamur,kiyma,sogan,yogurt,tereyagi", 2, 240.0f, 610));
    YemekEkle(menu, bolumSayisi, YemekOlustur("Sutlac", "sut,pirinc,seker,nisasta", 3, 110.0f, 290));

    printf("=== Test 3: TumMenuyuYazdir ===\n");
    TumMenuyuYazdir(menu, bolumSayisi);

    /* Test sonu bellek temizligi (ileride BellekIadeEt hazir olunca ona devredilebilir) */
    for (int i = 0; i < bolumSayisi; i++)
    {
        for (int j = 0; j < menu[i].yemekSayisi; j++)
        {
            if (menu[i].yemekler[j].malzemeler != NULL)
            {
                for (int k = 0; k < menu[i].yemekler[j].malzemeSayisi; k++)
                {
                    free(menu[i].yemekler[j].malzemeler[k]);
                }
                free(menu[i].yemekler[j].malzemeler);
            }
            free(menu[i].yemekler[j].yemekAdi);
        }
        free(menu[i].yemekler);
        free(menu[i].bolumAdi);
    }
    free(menu);

    return 0;
}