/*
@file
Proje1.c

@description
Bu dosyada, projede istenen ilgili fonksiyonlar ve kendi eklediğim
yardımcı fonksiyonlar yer almaktadır. Bu bölüm projenin istenen işlemlerinin yürütüldüğü kısımdır.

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
    if (ad == NULL || ad[0] == '\0') /*Gelen ad'ın NULL mı veya boş mu kontrolü yapılır.*/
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

    b.bolumAdi = (char *)malloc((size + 1) * sizeof(char)); /*+1 kelimenin sonundaki '\0' karakteri için.*/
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

void BolumuSifirla(MenuBolumu *b) /*Bu yardımcı fonksiyon eğer malloc ile heap'te alan ayrılamamışsa ilgili struct'ı sıfırlayıp o şekilde döndürmek için yazılmıştır.*/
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

    if (ad == NULL || ad[0] == '\0')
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

    y.yemekAdi = (char *)malloc((size + 1) * sizeof(char));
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
        y.malzemeler = NULL; /*Bu satır ile malzemeMetni boş gelirse bile o yemeğin malzemeler dizisinin işaretçisi NULL
                                yapılır ki,rastgele çöp bir adres gösterilmesin.*/
    }
    else
    {

        int virgulSayisi = 0;

        const char *metin = strchr(malzemeMetni, ','); /*Bu fonksiyon parametre olarak gelen malzemeMetni'ndeki virgülle ayrılan malzemeleri aramak için kullanılmıştır.*/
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

        char malzemeMetniKopya[strlen(malzemeMetni) + 1];
        strcpy(malzemeMetniKopya, malzemeMetni); /*Orijinal metni korumak için stack üzerinden malzemeMetni'nin kopyası oluşturulmuştur.*/

        char *malzeme = strtok(malzemeMetniKopya, ","); /*strtok() fonksiyonuna parçalanan kelimenin başlangıç adresi verilir. */
        int i = 0;

        while (malzeme != NULL)
        {
            char *seciliMalzeme = (char *)malloc(strlen(malzeme) + 1); /*+1 sondaki \0 karakteri için. Her malzeme için heap'te ayrı bir alan açmamız gerektiği için while içerisinde.*/
            if (seciliMalzeme == NULL)
            {
                printf("Hata! Bellek ayirilamadi.\n");
                for (int j = 0; j < i; j++) /*Eğer ki malloc başarısız olursa başarıyla ayrılmış önceki malzemeler serbest bırakılır.*/
                {
                    free(y.malzemeler[j]);
                }
                free(y.malzemeler); /*Sonra da malzemeler serbest bırakılır.*/
                free(y.yemekAdi);

                YemekSifirla(&y);
                return y;
            }
            strcpy(seciliMalzeme, malzeme);
            y.malzemeler[i] = seciliMalzeme;
            i++;
            malzeme = strtok(NULL, ","); /*Sonraki parçaya geçmek için ilk parametre NULL verilir.*/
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
    if (menu == NULL || yeni.yemekAdi == NULL) /*Sıfırlanmış bir yemek eklenemesin diye bu kontrol eklenmiştir.*/
    {
        printf("Gelen menu veya yemek bilgisi bos!\n");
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
                    printf("Hata! Ilgili alan artirilamadi.\n");
                    YemekDinamikAlanTemizle(&yeni);
                    return 0;
                }
                menu[i].kapasite = yeniKapasite;
                menu[i].yemekler = yeniYemekler;
            }

            menu[i].yemekler[(menu[i].yemekSayisi)] = yeni;
            menu[i].yemekSayisi++;
            return 1;
        }
    }
    printf("Hata! Ilgili bolum bulunamadi!\n");
    YemekDinamikAlanTemizle(&yeni);
    return 0;
}

void YemekDinamikAlanTemizle(Yemek *y) /*Tek bir yemeğin içindeki dinamik alanları temizler (yemekAdi ve malzemeler)*/
{
    if (y == NULL)
    {
        return;
    }
    if (y->malzemeler != NULL)
    {
        for (int i = 0; i < y->malzemeSayisi; i++)
        {

            free(y->malzemeler[i]);
        }
        free(y->malzemeler);
    }
    free(y->yemekAdi);
    YemekSifirla(y); /*Dangling pointer hatasının önlenmesi için alanlar serbest bırakıldıktan sonra işaretçiler de sıfırlanmıştır.*/
}

void BolumDinamikAlanTemizle(MenuBolumu *b) /*Tek bir bölümün içindeki dinamik alanları temizler (yemekler ve bolumAdi)*/
{
    if (b == NULL)
    {
        return;
    }
    if (b->yemekler != NULL)
    {
        for (int i = 0; i < b->yemekSayisi; i++)
        {
            YemekDinamikAlanTemizle(&b->yemekler[i]);
        }
        free(b->yemekler);
    }
    free(b->bolumAdi);
    BolumuSifirla(b); /*Dangling pointer hatasının önlenmesi için alanlar serbest bırakıldıktan sonra işaretçiler de sıfırlanmıştır.*/
}

void YemekBilgileriniYazdir(const Yemek *y)
{
    if (y == NULL)
    {
        return;
    }
    if (y->yemekAdi == NULL)
    {
        printf("Adsiz,%hu,%.2f,%d", y->bolumKodu, y->fiyat, y->kalori); /* Yemek adi NULL ise varsayilan olarak "Adsiz" yazdirilir. */
    }
    else
    {
        printf("%s,%hu,%.2f,%d", y->yemekAdi, y->bolumKodu, y->fiyat, y->kalori);
    }

    if (y->malzemeSayisi > 0)
    {

        for (int i = 0; i < y->malzemeSayisi; i++)
        {

            printf(",%s", y->malzemeler[i]);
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
    if (b->bolumAdi == NULL)
    {
        printf("Adsiz,%hu,%d,%d\n", b->bolumKodu, b->yemekSayisi, b->kapasite);
    }
    else
    {
        printf("%s,%hu,%d,%d\n", b->bolumAdi, b->bolumKodu, b->yemekSayisi, b->kapasite);
    }
}

void TumMenuyuYazdir(const MenuBolumu *menu, int bolumSayisi)
{
    if (menu == NULL || bolumSayisi <= 0)
    {
        printf("Menu hicbir bolum icermemektedir!\n");
        return;
    }

    printf("%30s\n", "--- MENU ---");

    for (int i = 0; i < bolumSayisi; i++)
    {
        printf("\n");
        if (menu[i].bolumAdi == NULL)
        {
            printf("Adsiz Bolum\n");
        }
        else
        {
            printf("%s\n", menu[i].bolumAdi);
        }

        if (menu[i].yemekSayisi == 0)
        {
            printf("Bu bolumde yemek bilgisi bulunmamaktadir.\n");
            continue;
        }
        if (menu[i].yemekler != NULL)
        {
            for (int j = 0; j < menu[i].yemekSayisi; j++)
            {
                if (menu[i].yemekler[j].yemekAdi == NULL)
                {
                    printf("- Adsiz");
                }
                else
                {
                    printf("- %s", menu[i].yemekler[j].yemekAdi);
                }

                printf("\n");
            }
        }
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
                if (menu[i].yemekler[j].malzemeler != NULL)
                {

                    for (int k = 0; k < menu[i].yemekler[j].malzemeSayisi; k++)
                    {
                        if (menu[i].yemekler[j].malzemeler[k] != NULL && strcmp(menu[i].yemekler[j].malzemeler[k], malzeme) == 0)
                        {
                            if (menu[i].yemekler[j].yemekAdi != NULL)
                            {
                                printf("%s - %s\n", menu[i].bolumAdi, menu[i].yemekler[j].yemekAdi);
                            }
                            else
                            {
                                printf("%s - Adsiz\n", menu[i].bolumAdi);
                            }
                            bulundu = 1;
                            break; /*Aynı yemekte aynı malzeme birden fazla geçiyorsa eğer, terminalde aynı çıktıyı birden fazla kez görmemek adına break anahtar kelimesi ile k döngüsünden çıkılır.*/
                        }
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
    if (menu == NULL || bolumSayisi <= 0)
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
            printf("Adsiz Bolum\n");
        }
        else
        {
            printf("%s\n", menu[i].bolumAdi);
        }
        if (menu[i].yemekSayisi <= 0 || menu[i].yemekler == NULL) /*Yemek yoksa veya yemekler dizisi NULL ise çökmeyi önlemek için yazılmıştır.*/
        {
            printf("Yemek yok.\n");
            continue; /*Yemek bulunmayan bölüm atlanır ve bir sonraki bölüme geçilir.*/
        }
        float minFiyat = menu[i].yemekler[0].fiyat;
        for (int j = 0; j < menu[i].yemekSayisi; j++)
        {

            if (menu[i].yemekler[j].fiyat < minFiyat)
            {
                minFiyat = menu[i].yemekler[j].fiyat;
            }
        }
        int *esMinFiyatlilar = (int *)malloc(menu[i].yemekSayisi * sizeof(int)); /*En ucuz fiyatlı b,rden fazla yemek olması ihtimaline karşı
                                                                                malloc ile bu yemekleri tutacak bir alan ayrılmıştır.*/
        if (esMinFiyatlilar == NULL)
        {
            continue;
        }
        int adet = 0;
        for (int j = 0; j < menu[i].yemekSayisi; j++)
        {
            if (menu[i].yemekler[j].fiyat == minFiyat) /*Hesaplanan minFiyat ile dizideki bütün yemeklerin fiyatları karşılaştırılır.*/
            {
                esMinFiyatlilar[adet] = j; /*Eş fiyatlı olanlar tespit edilince indeks numaraları esMinFiyatlilar içerisinde tutulur.*/
                adet++;
            }
        }
        if (adet == 1)
        {
            int indeks = esMinFiyatlilar[0];
            printf("En ucuz yemek: %s - %.2f TL\n", menu[i].yemekler[indeks].yemekAdi, minFiyat);
        }
        else
        {
            printf("En ucuz yemekler: %.2f TL\n", minFiyat);
            for (int k = 0; k < adet; k++)
            {
                int indeks = esMinFiyatlilar[k];
                printf("- %s\n", menu[i].yemekler[indeks].yemekAdi);
            }
        }
        free(esMinFiyatlilar);
    }
}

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
            bulundu = 1;
            if (menu[i].yemekler != NULL)
            {

                for (int j = 0; j < menu[i].yemekSayisi; j++)
                {
                    menu[i].yemekler[j].fiyat *= ((yuzde + 100.0f) / 100.0f);
                }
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
    if (menu == NULL || bolumSayisi <= 0)
    {
        return;
    }

    FILE *bolumlerDosyasi = fopen("bolumler.txt", "w");
    if (bolumlerDosyasi != NULL)
    {
        fprintf(bolumlerDosyasi, "bolumAdi;bolumKodu\n");
        for (int i = 0; i < bolumSayisi; i++)
        {
            fprintf(bolumlerDosyasi, "%s;%hu\n", menu[i].bolumAdi, menu[i].bolumKodu);
        }
        fclose(bolumlerDosyasi);
    }

    FILE *yemeklerDosyasi = fopen("yemekler.txt", "w");
    if (yemeklerDosyasi != NULL)
    {
        fprintf(yemeklerDosyasi, "yemekAdi;malzeme;bolumKodu;fiyat;kalori\n");
        for (int j = 0; j < bolumSayisi; j++)
        {
            for (int k = 0; k < menu[j].yemekSayisi; k++)
            {
                fprintf(yemeklerDosyasi, "%s;", menu[j].yemekler[k].yemekAdi);
                if (menu[j].yemekler[k].malzemeSayisi == 0) /*Eğer ki ilgili yemeğin malzemesi hiç yoksa ';' ayıracının yemekler.txt dosyasında kaybolmaması için ikinci ';' eklenir. */
                {
                    fprintf(yemeklerDosyasi, ";");
                }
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
    if (menuPtr == NULL || bolumSayisiPtr == NULL)
    {
        return;
    }

    FILE *bolumlerDosyasi = fopen("bolumler.txt", "r");
    if (bolumlerDosyasi != NULL)
    {

        char satir[1024];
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
    FILE *yemeklerDosyasi = fopen("yemekler.txt", "r");

    if (yemeklerDosyasi != NULL)
    {
        char satir[1024];
        if (fgets(satir, sizeof(satir), yemeklerDosyasi) == NULL) /*Baslik satiri atlanir.*/
        {
            fclose(yemeklerDosyasi);
        }
        else
        {
            while (fgets(satir, sizeof(satir), yemeklerDosyasi) != NULL)
            {
                if (satir[0] == '\0')
                { /*İlgili satır boş ise eğer atlanır.*/
                    continue;
                }
                char *alanlar[5]; /*yemekler.txt dosyasından 5 değişken geleceği için 5 elemanlı bir dizi tanımlanmıştır.*/
                int alanSayisi = 0;
                char *satirPtr = satir;           /*Dosyadan gelen ilgili satır bir işaretçiye atanmıştır.*/
                alanlar[alanSayisi++] = satirPtr; /*İlk alanın başlangıç adresini alanlar[0]'a yazıp sayacı 1 yapar (post-increment).*/
                while (*satirPtr != '\0' && alanSayisi < 5)
                {
                    if (*satirPtr == ';')
                    {
                        *satirPtr = '\0';
                        alanlar[alanSayisi++] = satirPtr + 1;
                    }
                    satirPtr++;
                }
                if (alanSayisi < 5)
                {
                    continue;
                }
                char *yemekAdiDosya = alanlar[0];
                char *malzemeMetniDosya = alanlar[1];
                char *bolumKoduDosya = alanlar[2];
                char *fiyatDosya = alanlar[3];
                char *kaloriDosya = alanlar[4];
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
void BellekIadeEt(MenuBolumu *menu, int bolumSayisi) /*Heap'te dinamik olarak oluşturulmuş bir MenuBolumu * dizisinin tamamını temizler ve en sonunda free(menu) ile dizinin kendisini de iade eder.*/
{
    if (menu == NULL || bolumSayisi <= 0)
    {
        return;
    }
    for (int i = 0; i < bolumSayisi; i++)
    {
        BolumDinamikAlanTemizle(&menu[i]);
    }

    free(menu);
}