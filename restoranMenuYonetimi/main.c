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

int main(void)
{

    /*Ana Yemekler ve Corbalar adında 2 menu bölümü oluşturuldu.*/
    MenuBolumu menu[2];
    menu[0] = BolumOlustur("Ana Yemekler", 1);
    menu[1] = BolumOlustur("Corbalar", 2);

    /*2 tane yemek oluşturulup eklendi.*/
    Yemek y1 = YemekOlustur("Karniyarik", "domates,sogan,kiyma,biber", 1, 400.0f, 450);
    Yemek y2 = YemekOlustur("Mercimek", "mercimek,patates,havuc,sogan", 2, 180.0f, 225);

    int y1Ekle = YemekEkle(menu, 2, y1);
    if (!y1Ekle)
    {
        YemekDinamikAlanTemizle(&y1);
    }

    int y2Ekle = YemekEkle(menu, 2, y2);
    if (!y2Ekle)
    {
        YemekDinamikAlanTemizle(&y2);
    }
    printf("\n=== 2. YemekBilgileriniYazdir ve BolumBilgileriniYazdir Testi ===\n");
    YemekBilgileriniYazdir(&y1);
    YemekBilgileriniYazdir(&y2);
    BolumBilgileriniYazdir(&menu[0]);
    BolumBilgileriniYazdir(&menu[1]);

    printf("\n=== 3. TumMenuyuYazdir Testi ===\n");
    TumMenuyuYazdir(menu, 2);

    printf("\n=== 4. OrtalamaKaloriHesapla Testi ===\n");
    printf("%s ortalama kalori: %.2f\n", menu[0].bolumAdi, OrtalamaKaloriHesapla(&menu[0]));
    printf("%s ortalama kalori: %.2f\n", menu[1].bolumAdi, OrtalamaKaloriHesapla(&menu[1]));

    printf("\n=== 5. MalzemeIcerenYemekleriListele Testi ===\n");
    MalzemeIcerenYemekleriListele(menu, 2, "sogan");

    printf("\n=== 6. EnUcuzYemekleriYazdir Testi ===\n");
    EnUcuzYemekleriYazdir(menu, 2);

    printf("\n=== 7. FiyatArttir Testi ===\n");
    FiyatArttir(menu, 2, menu[0].bolumKodu, 10.0f);
    for (int i = 0; i < menu[0].yemekSayisi; i++)
    {
        YemekBilgileriniYazdir(&menu[0].yemekler[i]);
    }

    printf("\n=== 8. DiziyiDosyayaYaz ve DosyadanDiziyeAktar Karsilastirma Testi ===\n");
    DiziyiDosyayaYaz(menu, 2);
    MenuBolumu *testMenu = NULL;
    int testBolumSayisi = 0;
    DosyadanDiziyeAktar(&testMenu, &testBolumSayisi);

    printf("--- Yazilan Menu (Bellekteki) ---\n");
    TumMenuyuYazdir(menu, 2);

    printf("--- Dosyadan Okunan Menu (testMenu) ---\n");
    TumMenuyuYazdir(testMenu, testBolumSayisi);

    printf("\n=== 9. Bellek Iadesi Testi ===\n");
    BellekIadeEt(testMenu, testBolumSayisi);
    testMenu = NULL;

    for (int i = 0; i < 2; i++)
    {
        BolumDinamikAlanTemizle(&menu[i]);
    }
    return 0;
}