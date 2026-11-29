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

static void TestYemegiTemizle(Yemek *y)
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
        y->malzemeler = NULL;
    }
    free(y->yemekAdi);
    y->yemekAdi = NULL;
    y->malzemeSayisi = 0;
}

int main(void)
{
    printf("=== Test 1: Malzemeli yemek ===\n");
    Yemek y1 = YemekOlustur("Menemen", "domates,biber,yumurta", 2, 150.0f, 320);
    YemekBilgileriniYazdir(&y1);

    printf("\n=== Test 2: Malzemesiz yemek (\"\") ===\n");
    Yemek y2 = YemekOlustur("Ayran", "", 4, 30.0f, 60);
    YemekBilgileriniYazdir(&y2);

    printf("\n=== Test 3: NULL pointer kontrolu ===\n");
    YemekBilgileriniYazdir(NULL);

    TestYemegiTemizle(&y1);
    TestYemegiTemizle(&y2);

    return 0;
}