#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MALZEME_SAYISI 8
#define C_SU 4186.0

/* Fonksiyon Prototipleri */
void tamponTemizle(void);
void tutanakBasligiYazdir(const char *muhendisAdi, const char *sicilNo, const char *deneyAdi);
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis);
void sonuclariYazdir(const char * const *malzemeler, const double *sonuclar, const char *birim, int hassasiyet);

void deney1_IsiMiktari(const char * const *malzemeler, const double *c, const char *muhendis, const char *sicil);
void deney2_SicaklikDegisimi(const char * const *malzemeler, const double *c, const char *muhendis, const char *sicil);
void deney3_KutleOlcumu(const char * const *malzemeler, const double *rho, const char *muhendis, const char *sicil);
void deney4_IsiSigasi(const char * const *malzemeler, const double *rho, const double *c, const char *muhendis, const char *sicil);
void deney5_BoycaUzama(const char * const *malzemeler, const double *alpha, const char *muhendis, const char *sicil);
void deney6_HacimceGenlesme(const char * const *malzemeler, const double *alpha, const char *muhendis, const char *sicil);
void deney7_IsiIletimi(const char * const *malzemeler, const double *k, const char *muhendis, const char *sicil);
void deney8_IsiticiSuresi(const char * const *malzemeler, const double *c, const char *muhendis, const char *sicil);
void deney9_IsilDenge(const char * const *malzemeler, const double *c, const char *muhendis, const char *sicil);

int main(void) {
    /* Bolum 2.0: Paralel Malzeme Dizileri (Indis sirasi korunmustur) */
    const char *malzemeler[MALZEME_SAYISI] = {
        "Aluminyum", "Bakir", "Demir", "Gumus",
        "Altin", "Kursun", "Titanyum", "Cam"
    };
    const double ozgulIsi[MALZEME_SAYISI] = {
        900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0
    };
    const double ozkutle[MALZEME_SAYISI] = {
        2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0
    };
    const double uzamaKatsayisi[MALZEME_SAYISI] = {
        23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6
    };
    const double isiIletkenligi[MALZEME_SAYISI] = {
        237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0
    };

    char muhendisAdi[100];
    char sicilNo[30];
    int secim = -1;
    int yapilanDeneySayisi = 0;

    printf("============================================================\n");
    printf("   MALZEME LABORATUVARI ISIL DENEY SIMULASYON SISTEMI\n");
    printf("============================================================\n");

    printf("Muhendis Adi Soyadi : ");
    if (fgets(muhendisAdi, sizeof(muhendisAdi), stdin) != NULL) {
        *(muhendisAdi + strcspn(muhendisAdi, "\n")) = '\0';
    }

    printf("Laboratuvar Sicil No: ");
    if (fgets(sicilNo, sizeof(sicilNo), stdin) != NULL) {
        *(sicilNo + strcspn(sicilNo, "\n")) = '\0';
    }

    while (1) {
        printf("\n------------------------------------------------------------\n");
        printf("DENEY MENUSU\n");
        printf("------------------------------------------------------------\n");
        printf("1. Isi Miktari Deneyi\n");
        printf("2. Sicaklik Degisimi Deneyi\n");
        printf("3. Kutle Olcum Deneyi\n");
        printf("4. Isi Sigasi Deneyi\n");
        printf("5. Boyca Uzama Deneyi\n");
        printf("6. Hacimce Genlesme Deneyi\n");
        printf("7. Isi Iletimi Deneyi\n");
        printf("8. Isitici Suresi Deneyi\n");
        printf("9. Isil Denge (Kalorimetre) Deneyi\n");
        printf("0. Cikis ve Oturum Ozeti\n");
        printf("------------------------------------------------------------\n");
        printf("Seciminiz (0-9): ");

        if (scanf("%d", &secim) != 1) {
            printf("[UYARI] Gecersiz giris! Lutfen 0 ile 9 arasinda bir tam sayi giriniz.\n");
            tamponTemizle();
            continue;
        }
        tamponTemizle();

        if (secim == 0) {
            printf("\n============================================================\n");
            printf("OTURUM OZETI\n");
            printf("Muhendis           : %s (Sicil: %s)\n", muhendisAdi, sicilNo);
            printf("Yapilan Deney Sayisi: %d\n", yapilanDeneySayisi);
            printf("Sistem kapatiliyor. Iyi calismalar dileriz.\n");
            printf("============================================================\n");
            break;
        }

        if (secim < 0 || secim > 9) {
            printf("[UYARI] Menu disi secim (%d)! Lutfen 0-9 araliginda secim yapiniz.\n", secim);
            continue;
        }

        switch (secim) {
            case 1:
                deney1_IsiMiktari(malzemeler, ozgulIsi, muhendisAdi, sicilNo);
                break;
            case 2:
                deney2_SicaklikDegisimi(malzemeler, ozgulIsi, muhendisAdi, sicilNo);
                break;
            case 3:
                deney3_KutleOlcumu(malzemeler, ozkutle, muhendisAdi, sicilNo);
                break;
            case 4:
                deney4_IsiSigasi(malzemeler, ozkutle, ozgulIsi, muhendisAdi, sicilNo);
                break;
            case 5:
                deney5_BoycaUzama(malzemeler, uzamaKatsayisi, muhendisAdi, sicilNo);
                break;
            case 6:
                deney6_HacimceGenlesme(malzemeler, uzamaKatsayisi, muhendisAdi, sicilNo);
                break;
            case 7:
                deney7_IsiIletimi(malzemeler, isiIletkenligi, muhendisAdi, sicilNo);
                break;
            case 8:
                deney8_IsiticiSuresi(malzemeler, ozgulIsi, muhendisAdi, sicilNo);
                break;
            case 9:
                deney9_IsilDenge(malzemeler, ozgulIsi, muhendisAdi, sicilNo);
                break;
        }
        yapilanDeneySayisi++;
    }

    return 0;
}

void tamponTemizle(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void tutanakBasligiYazdir(const char *muhendisAdi, const char *sicilNo, const char *deneyAdi) {
    printf("\n============================================================\n");
    printf("                      DENEY TUTANAGI\n");
    printf("============================================================\n");
    printf("Muhendis : %s\n", muhendisAdi);
    printf("Sicil No : %s\n", sicilNo);
    printf("Deney    : %s\n", deneyAdi);
    printf("------------------------------------------------------------\n");
}

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = 0;
    *minIndis = 0;
    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

void sonuclariYazdir(const char * const *malzemeler, const double *sonuclar, const char *birim, int hassasiyet) {
    int maxIdx = 0, minIdx = 0;
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-12s : %12.*f %s\n", *(malzemeler + i), hassasiyet, *(sonuclar + i), birim);
    }
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIdx, &minIdx);
    printf("------------------------------------------------------------\n");
    printf("En yuksek    : %s (%.*f %s)\n", *(malzemeler + maxIdx), hassasiyet, *(sonuclar + maxIdx), birim);
    printf("En dusuk     : %s (%.*f %s)\n", *(malzemeler + minIdx), hassasiyet, *(sonuclar + minIdx), birim);
    printf("============================================================\n");
}

/* 2.1. Isi Miktari Deneyi: Q = m * c * deltaT */
void deney1_IsiMiktari(const char * const *malzemeler, const double *c, const char *muhendis, const char *sicil) {
    double m, deltaT;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    printf("Cismin kutlesini giriniz (m, kg)          : ");
    scanf("%lf", &m);
    tamponTemizle();
    m = (m < 0.0) ? -m : m; /* Ternary operator ile mutlak deger */

    printf("Sicaklik degisimini giriniz (deltaT, C)  : ");
    scanf("%lf", &deltaT);
    tamponTemizle();

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = m * (*(c + i)) * deltaT;
    }

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 1 : Isi Miktari (m = %.2f kg, deltaT = %.2f C)", m, deltaT);
    tutanakBasligiYazdir(muhendis, sicil, baslik);
    sonuclariYazdir(malzemeler, sonuclar, "J", 2);

    if (deltaT < 0.0) {
        printf("Yorum        : deltaT negatif oldugu icin cisim cevreye isi verdi.\n");
    } else if (deltaT > 0.0) {
        printf("Yorum        : deltaT pozitif oldugu icin cisim cevreden isi aldi.\n");
    } else {
        printf("Yorum        : Sicaklik degisimi olmadigindan isi alisverisi gerceklesmedi.\n");
    }

    free(sonuclar);
}

/* 2.2. Sicaklik Degisimi Deneyi: deltaT = Q / (m * c) */
void deney2_SicaklikDegisimi(const char * const *malzemeler, const double *c, const char *muhendis, const char *sicil) {
    double Q, m;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    printf("Cisme verilen/alinan isiyi giriniz (Q, J): ");
    scanf("%lf", &Q);
    tamponTemizle();

    while (1) {
        printf("Cismin kutlesini giriniz (m, kg)         : ");
        scanf("%lf", &m);
        tamponTemizle();
        m = (m < 0.0) ? -m : m;
        if (m == 0.0) {
            printf("[UYARI] Kutle sifir olamaz (sifira bolme hatasi)! Yeniden giriniz.\n");
        } else {
            break;
        }
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = Q / (m * (*(c + i)));
    }

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 2 : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)", Q, m);
    tutanakBasligiYazdir(muhendis, sicil, baslik);
    sonuclariYazdir(malzemeler, sonuclar, "C", 2);
    printf("Yorum        : Ozgul isisi en dusuk olan Kursun en fazla isinirken, Aluminyum en az isinir.\n");

    free(sonuclar);
}

/* 2.3. Kutle Olcum Deneyi: m = rho * V */
void deney3_KutleOlcumu(const char * const *malzemeler, const double *rho, const char *muhendis, const char *sicil) {
    double V;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    printf("Numunenin hacmini giriniz (V, m^3): ");
    scanf("%lf", &V);
    tamponTemizle();
    V = (V < 0.0) ? -V : V;

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(rho + i)) * V;
    }

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 3 : Kutle Olcumu (V = %.2f m^3)", V);
    tutanakBasligiYazdir(muhendis, sicil, baslik);
    sonuclariYazdir(malzemeler, sonuclar, "kg", 2);
    printf("Yorum        : Esit hacimde ozkutlesi en buyuk olan Altin en agir numunedir.\n");

    free(sonuclar);
}

/* 2.4. Isi Sigasi Deneyi: C = rho * V * c */
void deney4_IsiSigasi(const char * const *malzemeler, const double *rho, const double *c, const char *muhendis, const char *sicil) {
    double V;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    printf("Numunenin hacmini giriniz (V, m^3): ");
    scanf("%lf", &V);
    tamponTemizle();
    V = (V < 0.0) ? -V : V;

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double kutle = (*(rho + i)) * V;
        *(sonuclar + i) = kutle * (*(c + i));
    }

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 4 : Isi Sigasi (V = %.2f m^3)", V);
    tutanakBasligiYazdir(muhendis, sicil, baslik);
    sonuclariYazdir(malzemeler, sonuclar, "J/K", 2);
    printf("Yorum        : Hacimsel isi kapasitesi (rho*c) en yuksek olan Bakir en fazla isi depolar.\n");

    free(sonuclar);
}

/* 2.5. Boyca Uzama Deneyi: deltaL (mm) = L0 * alpha * deltaT * 1000, L (m) = L0 + deltaL_m */
void deney5_BoycaUzama(const char * const *malzemeler, const double *alpha, const char *muhendis, const char *sicil) {
    double L0, deltaT;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    printf("Cubugun ilk boyunu giriniz (L0, m)       : ");
    scanf("%lf", &L0);
    tamponTemizle();
    L0 = (L0 < 0.0) ? -L0 : L0;

    printf("Sicaklik degisimini giriniz (deltaT, C)  : ");
    scanf("%lf", &deltaT);
    tamponTemizle();

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 5 : Boyca Uzama (L0 = %.2f m, deltaT = %.2f C)", L0, deltaT);
    tutanakBasligiYazdir(muhendis, sicil, baslik);

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double deltaL_m = L0 * (*(alpha + i)) * deltaT;
        double L_son = L0 + deltaL_m;
        *(sonuclar + i) = deltaL_m * 1000.0; /* Diziye mm cinsinden yazilir */
        printf("%-12s : deltaL = %8.2f mm | L_son = %10.6f m\n",
               *(malzemeler + i), *(sonuclar + i), L_son);
    }

    int maxIdx = 0, minIdx = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIdx, &minIdx);
    printf("------------------------------------------------------------\n");
    printf("En yuksek    : %s (%.2f mm)\n", *(malzemeler + maxIdx), *(sonuclar + maxIdx));
    printf("En dusuk     : %s (%.2f mm)\n", *(malzemeler + minIdx), *(sonuclar + minIdx));
    printf("============================================================\n");
    printf("Yorum        : Uzama katsayisi yuksek olan Kursun ve Aluminyum boyutsal olarak daha hassastir.\n");

    free(sonuclar);
}

/* 2.6. Hacimce Genlesme Deneyi: deltaV (cm^3) = V0 * (3 * alpha) * deltaT * 1e6 */
void deney6_HacimceGenlesme(const char * const *malzemeler, const double *alpha, const char *muhendis, const char *sicil) {
    double V0, deltaT;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    printf("Cismin ilk hacmini giriniz (V0, m^3)     : ");
    scanf("%lf", &V0);
    tamponTemizle();
    V0 = (V0 < 0.0) ? -V0 : V0;

    printf("Sicaklik degisimini giriniz (deltaT, C)  : ");
    scanf("%lf", &deltaT);
    tamponTemizle();

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double deltaV_m3 = V0 * (3.0 * (*(alpha + i))) * deltaT;
        *(sonuclar + i) = deltaV_m3 * 1000000.0; /* m^3 -> cm^3 donusumu */
    }

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 6 : Hacimce Genlesme (V0 = %.2f m^3, deltaT = %.2f C)", V0, deltaT);
    tutanakBasligiYazdir(muhendis, sicil, baslik);
    sonuclariYazdir(malzemeler, sonuclar, "cm^3", 2);
    printf("Yorum        : Izotrop katilarda hacimsel genlesme boyca genlesmenin uc kati hizla gerceklesir.\n");

    free(sonuclar);
}

/* 2.7. Isi Iletimi Deneyi: P = k * A * (T1 - T2) / d */
void deney7_IsiIletimi(const char * const *malzemeler, const double *k, const char *muhendis, const char *sicil) {
    double A, d, T1, T2;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    printf("Levhanin yuzey alanini giriniz (A, m^2)  : ");
    scanf("%lf", &A);
    tamponTemizle();
    A = (A < 0.0) ? -A : A;

    while (1) {
        printf("Levhanin kalinligini giriniz (d, m)      : ");
        scanf("%lf", &d);
        tamponTemizle();
        d = (d < 0.0) ? -d : d;
        if (d == 0.0) {
            printf("[UYARI] Kalinlik sifir olamaz (sifira bolme hatasi)! Yeniden giriniz.\n");
        } else {
            break;
        }
    }

    printf("Sicak tarafin sicakligini giriniz (T1, C): ");
    scanf("%lf", &T1);
    tamponTemizle();

    printf("Soguk tarafin sicakligini giriniz (T2, C): ");
    scanf("%lf", &T2);
    tamponTemizle();

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = ((*(k + i)) * A * (T1 - T2)) / d;
    }

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 7 : Isi Iletimi (A = %.2f m^2, d = %.2f m, T1 = %.2f C, T2 = %.2f C)", A, d, T1, T2);
    tutanakBasligiYazdir(muhendis, sicil, baslik);
    sonuclariYazdir(malzemeler, sonuclar, "W", 2);
    printf("Yorum        : Gumus ve Bakir mukemmel isi iletkeni iken Cam iyi bir isi yalitkanidir.\n");

    free(sonuclar);
}

/* 2.8. Isitici Suresi Deneyi: t = (m * c * deltaT) / P */
void deney8_IsiticiSuresi(const char * const *malzemeler, const double *c, const char *muhendis, const char *sicil) {
    double m, deltaT, P;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    printf("Cismin kutlesini giriniz (m, kg)             : ");
    scanf("%lf", &m);
    tamponTemizle();
    m = (m < 0.0) ? -m : m;

    while (1) {
        printf("Istenen sicaklik artisini giriniz (deltaT, C): ");
        scanf("%lf", &deltaT);
        tamponTemizle();
        if (deltaT < 0.0) {
            printf("[UYARI] Isitici sogutma yapamaz (deltaT < 0)! Pozitif veya sifir giriniz.\n");
        } else {
            break;
        }
    }

    while (1) {
        printf("Isiticinin gucunu giriniz (P, W)             : ");
        scanf("%lf", &P);
        tamponTemizle();
        P = (P < 0.0) ? -P : P;
        if (P == 0.0) {
            printf("[UYARI] Isitici gucu sifir olamaz (sifira bolme hatasi)! Yeniden giriniz.\n");
        } else {
            break;
        }
    }

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 8 : Isitici Suresi (m = %.2f kg, deltaT = %.2f C, P = %.2f W)", m, deltaT, P);
    tutanakBasligiYazdir(muhendis, sicil, baslik);

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double sure = (m * (*(c + i)) * deltaT) / P;
        *(sonuclar + i) = sure;
        int dakika = (int)(sure / 60.0);
        double saniye = sure - (dakika * 60.0);
        printf("%-12s : %10.2f s (%d dk : %05.2f sn)\n",
               *(malzemeler + i), sure, dakika, saniye);
    }

    int maxIdx = 0, minIdx = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIdx, &minIdx);
    printf("------------------------------------------------------------\n");
    printf("En yuksek    : %s (%.2f s)\n", *(malzemeler + maxIdx), *(sonuclar + maxIdx));
    printf("En dusuk     : %s (%.2f s)\n", *(malzemeler + minIdx), *(sonuclar + minIdx));
    printf("============================================================\n");
    printf("Yorum        : Aluminyumun isitilmasi en uzun surerken, Kursun en kisa surede hedef sicakliga ulasir.\n");

    free(sonuclar);
}

/* 2.9. Isil Denge (Kalorimetre) Deneyi */
void deney9_IsilDenge(const char * const *malzemeler, const double *c, const char *muhendis, const char *sicil) {
    double m1, T1, m2, T2;
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    while (1) {
        printf("Malzeme kutlesini giriniz (m1, kg): ");
        scanf("%lf", &m1);
        tamponTemizle();
        m1 = (m1 < 0.0) ? -m1 : m1;

        printf("Suyun kutlesini giriniz (m2, kg)  : ");
        scanf("%lf", &m2);
        tamponTemizle();
        m2 = (m2 < 0.0) ? -m2 : m2;

        if (m1 == 0.0 && m2 == 0.0) {
            printf("[UYARI] m1 ve m2 ayni anda sifir olamaz (payda sifir hatasi)! Yeniden giriniz.\n");
        } else {
            break;
        }
    }

    printf("Malzemenin ilk sicakligi (T1, C)  : ");
    scanf("%lf", &T1);
    tamponTemizle();

    printf("Suyun ilk sicakligi (T2, C)       : ");
    scanf("%lf", &T2);
    tamponTemizle();

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double pay = (m1 * (*(c + i)) * T1) + (m2 * C_SU * T2);
        double payda = (m1 * (*(c + i))) + (m2 * C_SU);
        *(sonuclar + i) = pay / payda;
    }

    char baslik[120];
    snprintf(baslik, sizeof(baslik), "Deney 9 : Isil Denge (m1=%.2f kg, T1=%.2f C | m2=%.2f kg, T2=%.2f C)", m1, T1, m2, T2);
    tutanakBasligiYazdir(muhendis, sicil, baslik);
    sonuclariYazdir(malzemeler, sonuclar, "C", 2);

    if (T1 > T2) {
        printf("Yorum        : Malzeme isi verdi, su isi aldi. Yuksek ozgul isili su denge sicakligini kendine yakin tutar.\n");
    } else if (T1 < T2) {
        printf("Yorum        : Su isi verdi, malzeme isi aldi.\n");
    } else {
        printf("Yorum        : Isi alisverisi olmadi (T1 = T2).\n");
    }

    free(sonuclar);
}
