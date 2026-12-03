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

int main()
{
    // YemekBilgileriniYazdir
    //  printf("--- Test 1: Cok malzemeli yemek ---\n");
    //  Yemek y1 = YemekOlustur("Menemen", "domates,biber,yumurta", 2, 150.0f, 320);
    //  YemekBilgileriniYazdir(&y1);

    // printf("--- Test 2: Tek malzemeli yemek ---\n");
    // Yemek y2 = YemekOlustur("Cay", "cay yapragi", 4, 25.0f, 5);
    // YemekBilgileriniYazdir(&y2);

    // printf("--- Test 3: Malzemesiz yemek ---\n");
    // Yemek y3 = YemekOlustur("Ayran", "", 4, 30.0f, 60);
    // YemekBilgileriniYazdir(&y3);

    // printf("--- Test 4: NULL pointer ---\n");
    // YemekBilgileriniYazdir(NULL);

    // YemekDinamikAlanTemizle(&y1);
    // YemekDinamikAlanTemizle(&y2);
    // YemekDinamikAlanTemizle(&y3);

    // BolumBilgileriniYazdir
    //  printf("--- Test 1: Gecerli bolum ---\n");
    //  MenuBolumu b1 = BolumOlustur("Ana Yemekler", 2);
    //  BolumBilgileriniYazdir(&b1);

    // printf("--- Test 2: NULL pointer ---\n");
    // BolumBilgileriniYazdir(NULL);

    // free(b1.yemekler);
    // free(b1.bolumAdi);

    // TumMenuyuYazdir
    //  int bolumSayisi = 4;
    //  MenuBolumu *menu = (MenuBolumu *)malloc((size_t)bolumSayisi * sizeof(MenuBolumu));
    //  if (menu == NULL)
    //  {
    //      return 1;
    //  }

    // menu[0] = BolumOlustur("Corbalar", 1);
    // menu[1] = BolumOlustur("Ana Yemekler", 2);
    // menu[2] = BolumOlustur("Tatlilar", 3);
    // menu[3] = BolumOlustur("Icecekler", 4);

    // YemekEkle(menu, bolumSayisi, YemekOlustur("Mercimek Corbasi", "kirmizi mercimek,sogan,havuc", 1, 95.0f, 180));
    // YemekEkle(menu, bolumSayisi, YemekOlustur("Menemen", "domates,biber,yumurta", 2, 150.0f, 320));
    // YemekEkle(menu, bolumSayisi, YemekOlustur("Karniyarik", "patlican,kiyma,sogan,domates,biber", 2, 260.0f, 540));
    // YemekEkle(menu, bolumSayisi, YemekOlustur("Manti", "hamur,kiyma,sogan,yogurt,tereyagi", 2, 240.0f, 610));
    // YemekEkle(menu, bolumSayisi, YemekOlustur("Sutlac", "sut,pirinc,seker,nisasta", 3, 110.0f, 290));

    // printf("--- Test 1: Dolu ve bos bolumlerle menu ---\n");
    // TumMenuyuYazdir(menu, bolumSayisi);

    // printf("--- Test 2: NULL menu ---\n");
    // TumMenuyuYazdir(NULL, bolumSayisi);

    // for (int i = 0; i < bolumSayisi; i++)
    // {
    //     for (int j = 0; j < menu[i].yemekSayisi; j++)
    //     {
    //         YemekDinamikAlanTemizle(&menu[i].yemekler[j]);
    //     }
    //     free(menu[i].yemekler);
    //     free(menu[i].bolumAdi);
    // }
    // free(menu);

    // MalzemeIceren fonksiyonu
    // int bolumSayisi = 4;
    // MenuBolumu *menu = (MenuBolumu *)malloc((size_t)bolumSayisi * sizeof(MenuBolumu));
    // if (menu == NULL)
    // {
    //     return 1;
    // }

    // menu[0] = BolumOlustur("Corbalar", 1);
    // menu[1] = BolumOlustur("Ana Yemekler", 2);
    // menu[2] = BolumOlustur("Tatlilar", 3);
    // menu[3] = BolumOlustur("Icecekler", 4);

    // YemekEkle(menu, bolumSayisi, YemekOlustur("Mercimek Corbasi", "kirmizi mercimek,sogan,havuc", 1, 95.0f, 180));
    // YemekEkle(menu, bolumSayisi, YemekOlustur("Menemen", "domates,biber,yumurta", 2, 150.0f, 320));
    // YemekEkle(menu, bolumSayisi, YemekOlustur("Karniyarik", "patlican,kiyma,sogan,domates,biber", 2, 260.0f, 540));
    // YemekEkle(menu, bolumSayisi, YemekOlustur("Manti", "hamur,kiyma,sogan,yogurt,tereyagi", 2, 240.0f, 610));
    // YemekEkle(menu, bolumSayisi, YemekOlustur("Biber Dolmasi", "kirmizi biber,pirinc,sogan", 2, 220.0f, 430));
    // YemekEkle(menu, bolumSayisi, YemekOlustur("Sutlac", "sut,pirinc,seker,nisasta", 3, 110.0f, 290));

    // printf("--- Test 1: 'biber' aramasi ---\n");
    // MalzemeIcerenYemekleriListele(menu, bolumSayisi, "biber");

    // printf("\n--- Test 2: 'sogan' aramasi (farkli bolumlerde) ---\n");
    // MalzemeIcerenYemekleriListele(menu, bolumSayisi, "sogan");

    // printf("\n--- Test 3: 'sarimsak' aramasi (bulunamayan malzeme) ---\n");
    // MalzemeIcerenYemekleriListele(menu, bolumSayisi, "sarimsak");

    // for (int i = 0; i < bolumSayisi; i++)
    // {
    //     for (int j = 0; j < menu[i].yemekSayisi; j++)
    //     {
    //         YemekDinamikAlanTemizle(&menu[i].yemekler[j]);
    //     }
    //     free(menu[i].yemekler);
    //     free(menu[i].bolumAdi);
    // }
    // free(menu);

    // return 0;

   int bolumSayisi = 1;
    MenuBolumu *menu = (MenuBolumu *)malloc((size_t)bolumSayisi * sizeof(MenuBolumu));
    if (menu == NULL)
    {
        return 1;
    }

    menu[0] = BolumOlustur("Ana Yemekler", 20);

    /* Tek malzemeli ve cok malzemeli yemeklerle son eleman ayiracini test edelim */
    YemekEkle(menu, bolumSayisi, YemekOlustur("Menemen", "domates,biber,sogan", 20, 150.0f, 320));
    YemekEkle(menu, bolumSayisi, YemekOlustur("Hizli Tost", "kasar", 20, 90.0f, 250));

    DiziyiDosyayaYaz(menu, bolumSayisi);

    /* Olusan yemekler.txt icerigini dogrudan terminalde okuyup gorelim */
    FILE *fp = fopen("yemekler.txt", "r");
    if (fp != NULL)
    {
        printf("--- yemekler.txt icerigi ---\n");
        int ch;
        while ((ch = fgetc(fp)) != EOF)
        {
            putchar(ch);
        }
        fclose(fp);
    }

    for (int i = 0; i < bolumSayisi; i++)
    {
        for (int j = 0; j < menu[i].yemekSayisi; j++)
        {
            YemekDinamikAlanTemizle(&menu[i].yemekler[j]);
        }
        free(menu[i].yemekler);
        free(menu[i].bolumAdi);
    }
    free(menu);

    return 0;
}