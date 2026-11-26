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

Yemek YemekOlustur(const char *ad, const char *malzemeMetni, unsigned short kod, float fiyat, int kalori)
{
    int size = strlen(ad);
    Yemek y;
    if (size > 40)
    {
        printf("Hata! Yemek adi maksimum 40 karakterden olusmalidir! ");
        return y;
    }

    y.yemekAdi = (char *)malloc((strlen(ad) + 1) * sizeof(char));
    if (y.yemekAdi == NULL)
    {
        free(y.yemekAdi);
        return y;
    }
    strcpy(y.yemekAdi, ad);

    if (malzemeMetni == " " || malzemeMetni == NULL)
    {
        return y; // malzemeler sıfırlasnın denmiş!!!
    }
    char kopya[strlen(malzemeMetni) + 1]; /*Orijinal metni korumak icin stack üzerinden acilan bir kopya dizi.*/

    int virgulSayisi = 0;

    const char *ptr = strchr(malzemeMetni, ',');
    while (ptr != NULL)
    {
        virgulSayisi++;
        ptr = strchr(ptr + 1, ',');
    }
    int malzemeSayisi = virgulSayisi + 1;
    char **malzemeler[] = (char **)malloc(malzemeSayisi * sizeof(char *));


    char *malzeme = strtok(kopya, ",");
    char *hedef = malloc(strlen(malzeme) + 1);  // +1: sondaki '\0' (null terminator) karakteri icin
   int i=0;
    while (malzeme != NULL)
    {
        strcpy(hedef,malzeme);
        y.malzemeler[i]=hedef;
        i++;
        malzeme = strtok(NULL, ","); /*Sonraki parçaya geçmek için ilk parametre NULL verilir*/
    }
}
