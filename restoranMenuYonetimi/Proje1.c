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
#include <stdlib.h>
#include <string.h>
#include "Proje1.h"

MenuBolumu BolumOlustur(const char *ad, unsigned short kod)
{
    MenuBolumu b;
    if (ad == NULL)
    {
        BolumuSifirla(&b);
        return b;
    }

    int size = strlen(ad);

    if (size > 30)
    {
        printf("Hata! Bolum adi en fazla 30 karakter icermelidir.");
        BolumuSifirla(&b);
        return b;
    }

    b.bolumAdi = (char *)malloc((strlen(ad) + 1) * sizeof(char));
    if (b.bolumAdi == NULL)

    {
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
    Yemek y;

    if (ad == NULL)
    {
        YemekSifirla(&y);
        return y;
    }

    int size = strlen(ad);
    if (size > 40)
    {
        printf("Hata! Yemek adi maksimum 40 karakterden olusmalidir! ");
        YemekSifirla(&y);
        return y;
    }

    y.yemekAdi = (char *)malloc((strlen(ad) + 1) * sizeof(char));
    if (y.yemekAdi == NULL)
    {

        YemekSifirla(&y);

        return y;
    }
    strcpy(y.yemekAdi, ad);

    if (malzemeMetni == NULL)
    {
        free(y.yemekAdi); /*Öncesinde heap'te yemekAdi için ayrılan bellek serbest bırakılır.*/
        YemekSifirla(&y);
        return y;
    }

    int malzemeSayisi = 0;
    if (malzemeMetni[0] == '\0')
    {
        /*malzemeMetni boş geldiyse ("")  malzeme yok demektir. */
        y.malzemeler = NULL;
        y.malzemeSayisi = 0;
    }
    else
    {

        int virgulSayisi = 0;

        const char *metin = strchr(malzemeMetni, ','); /*Bu fonksiyon parametre olarak gelen malzemeMetni'ndeki virgülle ayrılan malzemleri aramak için kullaılmıştır.*/
        while (metin != NULL)
        {
            virgulSayisi++;
            metin = strchr(metin + 1, ',');
        }
        malzemeSayisi = virgulSayisi + 1;
        y.malzemeler = (char **)malloc(malzemeSayisi * sizeof(char *));
        if (y.malzemeler == NULL)
        {
            free(y.yemekAdi);
            YemekSifirla(&y);
            return y;
        }

        char malzemeMetniKopya[strlen(malzemeMetni) + 1]; /*Orijinal metni korumak icin stack üzerinden acilan bir kopya dizi.*/
        strcpy(malzemeMetniKopya, malzemeMetni);

        char *malzeme = strtok(malzemeMetniKopya, ","); /*strtok() fonksiyonuna parçalanan kelimenin başlangıç adresi verilir. */
        int i = 0;

        while (malzeme != NULL)
        {
            char *malzemeAdres = (char *)malloc(strlen(malzeme) + 1); /*+1 sondaki \0 karakteri için. Her malzeme için heap'te ayrı bir alan açmamız gerektiği için while içerisinde.*/
            if (malzemeAdres == NULL)
            {
                printf("Hata! Bellek ayirilamadi.\n");
                for (int j = 0; j < i; j++) /*Eğer ki malloc basarisiz olursa basariyla ayrilmis önceki malzemeler serbest birakilir.*/
                {
                    free(y.malzemeler[j]);
                }
                free(y.malzemeler); /*Sonra da malzemeler serbest birakilir.*/
                free(y.yemekAdi);

                YemekSifirla(&y);
                return y;
            }
            strcpy(malzemeAdres, malzeme);
            y.malzemeler[i] = malzemeAdres;
            i++;
            malzeme = strtok(NULL, ","); /*Sonraki parcaya gecmek icin ilk parametre NULL verilir.*/
        }
    }
    y.malzemeSayisi = malzemeSayisi;
    y.fiyat = fiyat;
    y.kalori = kalori;
    y.bolumKodu = kod;
    return y;
}

void YemekSifirla(Yemek *y) /*Bu fonksiyon eğer malloc ile heap'te alan ayrılamamışsa ilgili struct'ı sıfırlayıp o şekilde döndürmek için yazılmıştır.*/
{

    y->yemekAdi = NULL;
    y->malzemeler = NULL;
    y->malzemeSayisi = 0;
    y->fiyat = 0;
    y->kalori = 0;
    y->bolumKodu = 0;
}

int YemekEkle(MenuBolumu *menu, int bolumSayisi, Yemek yeni)
{
    if (menu == NULL || yeni.yemekAdi == NULL)
    {
        printf("Gelen menu veya yemek bilgisi bos!");
        YemekDinamikAlanTemizle(&yeni);
        return 0;
    }

    for (int i = 0; i < bolumSayisi; i++)
    {
        if (yeni.bolumKodu == menu[i].bolumKodu)
        {
            if (menu[i].yemekSayisi == menu[i].kapasite)
            {
                int yeniKapasite = menu[i].kapasite * 2;

                Yemek *yeniYemekler = (Yemek *)realloc(menu[i].yemekler, yeniKapasite * sizeof(Yemek));
                if (yeniYemekler == NULL)
                {
                    printf("Hata!İlgili alan artirilamadi.");
                    YemekDinamikAlanTemizle(&yeni);
                    return 0;
                }
                menu[i].kapasite = yeniKapasite;
                menu[i].yemekler = yeniYemekler;
                menu[i].yemekler[(menu[i].yemekSayisi)] = yeni;
                menu[i].yemekSayisi++;
                return 1;
            }
            else
            {
                menu[i].yemekler[(menu[i].yemekSayisi)] = yeni;
                menu[i].yemekSayisi++;
                return 1;
            }
        }
    }
    printf("Hata! İlgili bolum bulunamadi!");
    YemekDinamikAlanTemizle(&yeni);
    return 0;
}

void YemekDinamikAlanTemizle(Yemek *y)
{
    for (int j = 0; j < y->malzemeSayisi; j++)
    {
        free(y->malzemeler[j]);
    }
    free(y->malzemeler);
    free(y->yemekAdi);
}

void YemekBilgileriniYazdir(const Yemek *y)
{
    if (y == NULL)
    {
        return;
    }
    printf("%s,%hu,%.2f,%d", y->yemekAdi, y->bolumKodu, y->fiyat, y->kalori);

    if (y->malzemeSayisi > 0)
    {

        for (int i = 0; i < y->malzemeSayisi; i++)
        {

            printf(",%s", y->malzemeler[i]); /*Terminal ciktisinda fazladan virgul gozukmemesi icin ",%s" yapilmistir.*/
        }
    }
    printf("\n");
}

void BolumBilgileriniYazdir(const MenuBolumu *b)
{
    if (b == NULL)
    {
        return;
    }

    printf("%s,%hu,%d,%d\n", b->bolumAdi, b->bolumKodu, b->yemekSayisi, b->kapasite);
}

void TumMenuyuYazdir(const MenuBolumu *menu, int bolumSayisi)
{
    if (menu == NULL)
    {
        printf("Menu hicbir bolum icermemektedir!");
        return;
    }
    if (bolumSayisi <= 0)
    {
        return;
    }
    printf("%30s\n", "--- MENU ---");

    for (int i = 0; i < bolumSayisi; i++)
    {
        printf("\n");
        if (menu[i].bolumAdi == NULL)
        {
            return;
        }
        printf("%s\n", menu[i].bolumAdi);
        if (menu[i].yemekSayisi == 0)
        {
            printf("Bu bolumde yemek bilgisi bulunmamakta.\n");
            continue;
        }
        for (int j = 0; j < menu[i].yemekSayisi; j++)
        {

            printf("- %s", menu[i].yemekler[j].yemekAdi);
            printf("\n");
        }
        printf("\n");
    }
}
float OrtalamaKaloriHesapla(const MenuBolumu *b)
{
    if (b == NULL || b->yemekSayisi == 0 || b->yemekler == NULL)
    {
        return 0;
    }
    float totalKalori = 0;
    for (int i = 0; i < b->yemekSayisi; i++)
    {

        totalKalori += b->yemekler[i].kalori;
    }
    float ortalamaKalori = totalKalori / (float)b->yemekSayisi;
    return ortalamaKalori;
}

void MalzemeIcerenYemekleriListele(const MenuBolumu *menu, int bolumSayisi, const char *malzeme)
{
    if (menu == NULL || bolumSayisi <= 0 || malzeme == NULL)
    {
        return;
    }
    int bulundu = 0;
    for (int i = 0; i < bolumSayisi; i++)
    {
        if (menu[i].bolumAdi != NULL && menu[i].yemekler != NULL)
        {
            for (int j = 0; j < menu[i].yemekSayisi; j++)
            {
                for (int k = 0; k < menu[i].yemekler[j].malzemeSayisi; k++)
                {
                    if (strcmp(menu[i].yemekler[j].malzemeler[k], malzeme) == 0)
                    {
                        printf("%s - %s\n", menu[i].bolumAdi, menu[i].yemekler[j].yemekAdi);
                        bulundu = 1;
                        break; /*Ayni yemekte ayni malzeme birden fazla geciyorsa eger, terminalde ayni ciktiyi birden fazla kez gormemek adina break anahtar kelimesi ile k dongusunden cikilir.*/
                    }
                }
            }
        }
    }
    if (bulundu == 0)
    {
        printf("Aranan malzemeyi iceren bir yemek bulunamadi.\n");
    }
}

void EnUcuzYemekleriYazdir(const MenuBolumu *menu, int bolumSayisi)
{
    if (menu == NULL)
    {
        printf("Menu hicbir bolum icermemektedir!");
        return;
    }
    printf("%30s\n", "--- MENU ---");

    for (int i = 0; i < bolumSayisi; i++)
    {
        printf("\n");

        if (menu[i].bolumAdi == NULL)
        {
            continue; /*Isimsiz bolum atlanir,bir sonrakine gecilir.*/
        }
        printf("%s\n", menu[i].bolumAdi);
        if (menu[i].yemekSayisi == 0) //(menu[i].yemekSayisi <= 0 || menu[i].yemekler == NULL) buna uygun ornek yap çokme oluyor duruma gore ekle.
        {
            printf("Yemek yok.\n");
            continue; /*Yemek bulunmayan bolum atlanir ve bir sonraki bolume gecilir.*/
        }
        int minIndex = 0; /*minFiyat'li elemanin index no'sunu tutmak icin olusturulmustur.*/
        float minFiyat = menu[i].yemekler[0].fiyat;
        for (int j = 0; j < menu[i].yemekSayisi; j++)
        {

            if (menu[i].yemekler[j].fiyat < minFiyat)
            {
                minFiyat = menu[i].yemekler[j].fiyat;
                minIndex = j;
            }
        }
        printf("En ucuz yemek: %s - %.2f TL\n", menu[i].yemekler[minIndex].yemekAdi, minFiyat);
        printf("\n");
    }
} // Eşit fiyat gelirse nolur BAK

void FiyatArttir(MenuBolumu *menu, int bolumSayisi, unsigned short bolumKodu, float yuzde)
{
    if (menu == NULL || bolumSayisi <= 0)
    {
        return;
    }
    int bulundu = 0;
    for (int i = 0; i < bolumSayisi; i++)
    {
        if (menu[i].bolumKodu == bolumKodu)
        {
            for (int j = 0; j < menu[i].yemekSayisi; j++)
            {
                menu[i].yemekler[j].fiyat *= ((yuzde + 100.0f) / 100.0f);
                bulundu = 1;
            }
            break;
        }
    }
    if (bulundu == 0)
    {
        printf("Ilgili bolum bulunamadi.");
    }
}
void DiziyiDosyayaYaz(const MenuBolumu *menu, int bolumSayisi)
{
    FILE *bolumlerDosyasi;
    FILE *yemeklerDosyasi;

    bolumlerDosyasi = fopen("bolumler.txt", "w");
    if (bolumlerDosyasi != NULL)
    {
        fprintf(bolumlerDosyasi, "bolumAdi;bolumKodu\n");
        for (int i = 0; i < bolumSayisi; i++)
        {
            fprintf(bolumlerDosyasi, "%s;%hu\n", menu[i].bolumAdi, menu[i].bolumKodu);
        }
        fclose(bolumlerDosyasi);
    }

    yemeklerDosyasi = fopen("yemekler.txt", "w");
    if (yemeklerDosyasi != NULL)
    {
        fprintf(yemeklerDosyasi, "yemekAdi;malzeme;bolumKodu;fiyat;kalori\n");
        for (int j = 0; j < bolumSayisi; j++)
        {
            for (int k = 0; k < menu[j].yemekSayisi; k++)
            {
                fprintf(yemeklerDosyasi, "%s;", menu[j].yemekler[k].yemekAdi);
                for (int m = 0; m < menu[j].yemekler[k].malzemeSayisi; m++)
                {
                    if (m + 1 == menu[j].yemekler[k].malzemeSayisi)
                    {
                        fprintf(yemeklerDosyasi, "%s;", menu[j].yemekler[k].malzemeler[m]);
                        break;
                    }

                    fprintf(yemeklerDosyasi, "%s,", menu[j].yemekler[k].malzemeler[m]);
                }
                fprintf(yemeklerDosyasi, "%hu;%.2f;%d\n", menu[j].yemekler[k].bolumKodu, menu[j].yemekler[k].fiyat, menu[j].yemekler[k].kalori);
            }
        }
        fclose(yemeklerDosyasi);
    }
}
void DosyadanDiziyeAktar(MenuBolumu **menuPtr, int *bolumSayisiPtr)
{
    FILE *bolumlerDosyasi;
    FILE *yemeklerDosyasi;

    bolumlerDosyasi = fopen("bolumler.txt", "r");
    if (bolumlerDosyasi != NULL)
    {

        char satir[256];
        if (fgets(satir, sizeof(satir), bolumlerDosyasi) == NULL)
        {
            fclose(bolumlerDosyasi);
        }
        else
        {

            while (fgets(satir, sizeof(satir), bolumlerDosyasi) != NULL)
            {
                char *bolumAdiDosya = strtok(satir, ";");
                char *bolumKoduDosya = strtok(NULL, ";\r\n");
                if (bolumAdiDosya == NULL || bolumKoduDosya == NULL || bolumKoduDosya[0] == '\0')
                {
                    continue; /*Eksik veya bozuk satir atlanir.*/
                }
                unsigned short bolumKodu = (unsigned short)strtoul(bolumKoduDosya, NULL, 10); /*Dosyadan gelen metin halindeki bolumKoduDosya 10'luk tabanda sayıya çevrilir. */
                MenuBolumu *temp = realloc(*menuPtr, (size_t)(*bolumSayisiPtr + 1) * sizeof(MenuBolumu));
                if (temp == NULL)
                {
                    continue;
                }

                *menuPtr = temp;

                (*menuPtr)[*bolumSayisiPtr] = BolumOlustur(bolumAdiDosya, bolumKodu);
                (*bolumSayisiPtr)++;
            }
            fclose(bolumlerDosyasi);
        }
    }
    yemeklerDosyasi = fopen("yemekler.txt", "r");

    if (yemeklerDosyasi != NULL)
    {
        char satir[256];
        if (fgets(satir, sizeof(satir), yemeklerDosyasi) == NULL) /*Baslik satiri atlanir.*/
        {
            fclose(yemeklerDosyasi);
        }
        else
        {
            while (fgets(satir, sizeof(satir), yemeklerDosyasi) != NULL)
            {
                char *yemekAdiDosya = strtok(satir, ";");
                char *malzemeMetniDosya = strtok(NULL, ";");
                char *bolumKoduDosya = strtok(NULL, ";");
                char *fiyatDosya = strtok(NULL, ";");
                char *kaloriDosya = strtok(NULL, ";\r\n");
                if (yemekAdiDosya == NULL || malzemeMetniDosya == NULL || bolumKoduDosya == NULL || fiyatDosya == NULL || kaloriDosya == NULL || bolumKoduDosya[0] == '\0')
                {
                    continue;
                }
                unsigned short bolumKodu = (unsigned short)strtoul(bolumKoduDosya, NULL, 10); /*Dosyadan gelen metin halindeki bolumKoduDosya 10'luk tabanda sayıya çevrilir. */
                float fiyat = (float)strtof(fiyatDosya, NULL);
                int kalori = (int)strtoul(kaloriDosya, NULL, 10);
                Yemek yeniYemek = YemekOlustur(yemekAdiDosya, malzemeMetniDosya, bolumKodu, fiyat, kalori);
                int basariliMi = YemekEkle(*menuPtr, *bolumSayisiPtr, yeniYemek);
                if (basariliMi == 0)
                {
                    YemekDinamikAlanTemizle(&yeniYemek);
                }
            }
            fclose(yemeklerDosyasi);
        }
    }
}
