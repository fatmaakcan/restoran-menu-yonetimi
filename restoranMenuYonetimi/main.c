/*
@file
main.c

@description
Bu dosya, programın çalıştırıldığı kısımdır.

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

    MenuBolumu *menu = NULL;
    int bolumSayisi = 0;

    printf("\n--- 1. DosyadanDiziyeAktar ---\n");
    DosyadanDiziyeAktar(&menu, &bolumSayisi);

    if (menu == NULL || bolumSayisi == 0)
    {
        printf("Dosyalar bulunamadi veya bos. Varsayilan bolum ve yemekler olusturuluyor...\n");
        printf("\n--- 2. BolumOlustur Testi ---\n");
        MenuBolumu *tempMenu = realloc(menu, 2 * sizeof(MenuBolumu));

        if (tempMenu == NULL)
        {
            printf("Hata! Bellek ayrilamadi.\n");
            return 1;
        }
        menu = tempMenu;

        menu[0] = BolumOlustur("Ana Yemekler", 1);
        menu[1] = BolumOlustur("Corbalar", 2);
        bolumSayisi = 2;

        printf("\n--- 3. YemekOlustur ve YemekEkle Testi ---\n");
        Yemek y1 = YemekOlustur("Karniyarik", "domates,sogan,kiyma,biber", 1, 400.0f, 450);
        Yemek y2 = YemekOlustur("Mercimek", "mercimek,patates,havuc,sogan", 2, 180.0f, 225);

        if (!YemekEkle(menu, bolumSayisi, y1))
        {
            YemekDinamikAlanTemizle(&y1);
        }
        if (!YemekEkle(menu, bolumSayisi, y2))
        {
            YemekDinamikAlanTemizle(&y2);
        }
    }

    printf("\n--- 2.1 Ek BolumOlustur Testi ---\n");
    MenuBolumu *ekBolum = NULL;
    int ekBolumSayisi = 0;

    MenuBolumu *tempEkBolum = realloc(ekBolum, 2 * sizeof(MenuBolumu));
    if (tempEkBolum == NULL)
    {
        printf("Hata! Bellek ayrilamadi.\n");
        BellekIadeEt(menu, bolumSayisi);
        return 1;
    }
    ekBolum = tempEkBolum;

    ekBolum[0] = BolumOlustur("Ara Sicaklar", 1);
    ekBolum[1] = BolumOlustur("Soslar", 2);
    ekBolumSayisi = 2;

    printf("\n--- 3.1 Ek YemekOlustur ve YemekEkle Testi ---\n");
    Yemek ekY1 = YemekOlustur("Borek", "kapya biber,sogan,kiyma,biber", 1, 400.0f, 500);
    Yemek ekY2 = YemekOlustur("Soya Sos", "soya", 2, 120.0f, 100);

    if (!YemekEkle(ekBolum, ekBolumSayisi, ekY1))
    {
        YemekDinamikAlanTemizle(&ekY1);
    }
    if (!YemekEkle(ekBolum, ekBolumSayisi, ekY2))
    {
        YemekDinamikAlanTemizle(&ekY2);
    }
    printf("\n--- 4.0 Ek YemekBilgileriniYazdir Testi ---\n");
    YemekBilgileriniYazdir(&ekBolum[0].yemekler[0]);
    YemekBilgileriniYazdir(&ekBolum[1].yemekler[0]);

    printf("\n--- 5.0 Ek BolumBilgileriniYazdir Testi ---\n");
    BolumBilgileriniYazdir(&ekBolum[0]);
    BolumBilgileriniYazdir(&ekBolum[1]);

    BellekIadeEt(ekBolum, ekBolumSayisi);
    printf("\n--- 4. YemekBilgileriniYazdir Testi ---\n");

    YemekBilgileriniYazdir(&menu[0].yemekler[0]);

    printf("\n--- 5. BolumBilgileriniYazdir Testi ---\n");

    BolumBilgileriniYazdir(&menu[0]);

    printf("\n--- 6. TumMenuyuYazdir Testi ---\n");
    TumMenuyuYazdir(menu, bolumSayisi);

    printf("\n--- 7. OrtalamaKaloriHesapla Testi ---\n");
    printf("%s ortalama kalori: %.2f\n", menu[0].bolumAdi, OrtalamaKaloriHesapla(&menu[0]));

    printf("\n--- 8. MalzemeIcerenYemekleriListele Testi ---\n");
    MalzemeIcerenYemekleriListele(menu, bolumSayisi, "sogan");

    printf("\n--- 9. EnUcuzYemekleriYazdir Testi ---\n");
    EnUcuzYemekleriYazdir(menu, bolumSayisi);

    printf("\n--- 10. FiyatArttir Testi ---\n");
    FiyatArttir(menu, bolumSayisi, menu[0].bolumKodu, 10.0f);
    for (int i = 0; i < menu[0].yemekSayisi; i++)
    {
        YemekBilgileriniYazdir(&menu[0].yemekler[i]);
    }

    printf("\n--- 11. DiziyiDosyayaYaz ve DosyadanDiziyeAktar Karsilastirma Testi ---\n");
    DiziyiDosyayaYaz(menu, bolumSayisi);
    MenuBolumu *testMenu = NULL;
    int testBolumSayisi = 0;
    DosyadanDiziyeAktar(&testMenu, &testBolumSayisi);

    printf("\n--- Dosyadan Okunan Yedek Menu ---\n");
    TumMenuyuYazdir(testMenu, testBolumSayisi);
    BellekIadeEt(testMenu, testBolumSayisi);
    testMenu = NULL;

    printf("\n--- Kapanis: DiziyiDosyayaYaz ve BellekIadeEt ---\n");
    DiziyiDosyayaYaz(menu, bolumSayisi);
    BellekIadeEt(menu, bolumSayisi);
    menu = NULL;
    bolumSayisi = 0;
    return 0;
}