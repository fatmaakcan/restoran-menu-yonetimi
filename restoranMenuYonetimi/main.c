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
    const char *testMalzemeler = "domates,biber,sogan";

    Yemek testYemek = YemekOlustur("Menemen", testMalzemeler, 20, 150.0f, 320);
    YemekBilgileriniYazdir(&testYemek);

    YemekDinamikAlanTemizle(&testYemek);
    return 0;
}