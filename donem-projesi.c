#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MALZEME_SAYISI 8
#define c_su 4186.0


void IsiMiktariDeneyi1(const char **malzemeler, const double *ozgulIsi,
                      const double *m, const double *deltaT,
                      const char *muhendis, const char *sicil);

void SicaklikDegisimiDeneyi2(const char **malzemeler, const double *ozgulIsi,
                            const double *Q, const double *m,
                            const char *muhendis, const char *sicil);

void  KutleOlcumDeneyi3(const char **malzemeler, const double *ozkutle,const double *V,
                       const char *muhendis, const char *sicil);

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis);

void isiSigasiDeneyi4(const char **malzemeler,const double *ozkutle,const double *ozgulIsi,
                      const double *V,const char *muhendis, const char *sicil);

void boycaUzamaDeneyi5(const char **malzemeler,const double *boycaUzamaKatsayisi,
                       const double *L0, const double *deltaT,const char *muhendis, const char *sicil);

void hacimceGenlesmeDeneyi6(const char **malzemeler, const double *boycaUzamaKatsayisi,
                            const double *V0, const double *deltaT,
                            const char *muhendis, const char *sicil);
void isiIletimiDeneyi7(const char **malzemeler, const double *isiIletkenligi,
                       const double *A, const double *d,
                       const double *T1, const double *T2,
                       const char *muhendis, const char *sicil);

void isiticiSuresiDeneyi8(const char **malzemeler, const double *ozgulIsi,
                          const double *m, const double *deltaT, const double *P,
                          const char *muhendis, const char *sicil);

void isilDengeDeneyi9(const char **malzemeler, const double *ozgulIsi,
                      const double *m1, const double *T1,
                      const double *m2, const double *T2,
                      const char *muhendis, const char *sicil);

double pozitifDeger(const char *mesaj, int sifirYasak);

void tutanakYaz(const char *muhendis, const char *sicil, int deneyNo, const char *deneyAdi);

void tutanakSonlandir(const char **malzemeler, double *sonuclar, const char *birim);


int main()
    {
const char *malzemeler[MALZEME_SAYISI] = {"Aluminyum", "Bakir", "Demir", "Gumus","Altin", "Kursun", "Titanyum", "Cam"};

double ozgulIsi[MALZEME_SAYISI] = {900, 385, 450, 235, 129, 128, 523, 840};

double ozkutle[MALZEME_SAYISI]={2700,8960,7870,10490,19300,11340,4510,2500};

double boycaUzamaKatsayisi[MALZEME_SAYISI]={23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};

double isiIletkenligi[MALZEME_SAYISI]={237,401,80,429,318,35,22,1.0};

char muhendisinAdi[100];
char sicilNumarasi[50];

printf("Muhendisin Adi Soyadi: ");
fgets(muhendisinAdi, sizeof(muhendisinAdi), stdin);
*(muhendisinAdi + strcspn(muhendisinAdi, "\n")) = '\0';
printf("Laboratuvar Sicil Numarasi: ");
fgets(sicilNumarasi, sizeof(sicilNumarasi), stdin);
*(sicilNumarasi + strcspn(sicilNumarasi, "\n")) = '\0';

int secim;
int deneySayisi=0;

do {
    printf("\n--------MENU--------\n");
    printf("1. Isi Miktari Deneyi\n");
    printf("2. Sicaklik Degisimi Deneyi\n");
    printf("3. Kutle Olcum Deneyi\n");
    printf("4. Isi Sigasi Deneyi\n");
    printf("5. Boyca Uzama Deneyi\n");
    printf("6. Hacimce Genlesme Deneyi\n");
    printf("7. Isi Iletimi Deneyi\n");
    printf("8. Isitci Suresi Deneyi\n");
    printf("9. Isil Denge (Kalorimetre) Deneyi\n");
    printf("0. Cikis\n");
    printf("0-9 sayi giriniz: ");
    scanf("%d",&secim);

    switch (secim) {
            case 1:
                {
                double m = pozitifDeger("Cismin kutlesi (kg): ", 0);
                double deltaT;
                printf("Sicaklik degisimi(C): ");
                scanf("%lf",&deltaT);
                IsiMiktariDeneyi1(malzemeler, ozgulIsi, &m, &deltaT, muhendisinAdi, sicilNumarasi);
                deneySayisi++;
                break;
                }
            case 2:
                {
                 double Q;
                 printf("Cisme verilen Q(J): ");
                 scanf("%lf", &Q);
                 double m = pozitifDeger("Cismin kutlesi m (kg): ", 1);
                 SicaklikDegisimiDeneyi2(malzemeler, ozgulIsi, &Q, &m, muhendisinAdi, sicilNumarasi);
                 deneySayisi++;
                 break;
                }
            case 3:
                {
                double V = pozitifDeger("Numunenin hacmi V (m^3): ", 0);
                KutleOlcumDeneyi3(malzemeler,ozkutle,&V,muhendisinAdi,sicilNumarasi);
                deneySayisi++;
                break;

                }
            case 4:
                {
                double V = pozitifDeger("Numunenin hacmi V (m^3): ", 0);
                isiSigasiDeneyi4(malzemeler,ozkutle,ozgulIsi,&V,muhendisinAdi,sicilNumarasi);
                deneySayisi++;
                break;
                }

            case 5:
                {
                double L0, deltaT;
                printf("Cubugun ilk boyu L0 (m): ");
                scanf("%lf", &L0);
                L0 = (L0 < 0) ? -L0 : L0;
                printf("Sicaklik degisimi dT (C): ");
                scanf("%lf", &deltaT);
                boycaUzamaDeneyi5(malzemeler, boycaUzamaKatsayisi, &L0, &deltaT, muhendisinAdi, sicilNumarasi);
                deneySayisi++;
                break;
                }
            case 6:
                {
                double V0 = pozitifDeger("Cismin ilk hacmi V0 (m^3): ", 0);
                double deltaT;
                printf("Sicaklik degisimi dT (C): ");
                scanf("%lf", &deltaT);
                hacimceGenlesmeDeneyi6(malzemeler, boycaUzamaKatsayisi, &V0, &deltaT, muhendisinAdi, sicilNumarasi);
                deneySayisi++;
                break;
                }
            case 7:
                {
                double A = pozitifDeger("Levhanin alani A (m^2): ", 0);
                double d = pozitifDeger("Levhanin kalinligi d (m): ", 1);
                double T1, T2;
                printf("Sicak tarafin sicakligi T1 (C): ");
                scanf("%lf", &T1);
                printf("Soguk tarafin sicakligi T2 (C): ");
                scanf("%lf", &T2);
                isiIletimiDeneyi7(malzemeler, isiIletkenligi, &A, &d, &T1, &T2, muhendisinAdi, sicilNumarasi);
                deneySayisi++;
                break;
                }
            case 8:
                {
                double m = pozitifDeger("Cismin kutlesi m (kg): ", 0);
                double deltaT;
                do {
                    printf("Istenen sicaklik artisi dT (C): ");
                    scanf("%lf", &deltaT);
                    if (deltaT < 0) {
                        printf("Uyari: Isitici sogutma yapamaz, dT negatif olamaz! Yeniden giriniz.\n");
                }
                } while (deltaT < 0);
                double P = pozitifDeger("Isiticinin gucu P (W): ", 1);
                isiticiSuresiDeneyi8(malzemeler, ozgulIsi, &m, &deltaT, &P, muhendisinAdi, sicilNumarasi);
                deneySayisi++;
                break;
                }
            case 9:
                {
                double m1, T1, m2, T2;
            do {
                m1 = pozitifDeger("Malzeme kutlesi m1 (kg): ", 0);
                m2 = pozitifDeger("Suyun kutlesi m2 (kg): ", 0);
                if (m1 == 0 && m2 == 0) {
                    printf("Uyari: m1 ve m2 birlikte sifir olamaz! Lutfen yeniden giriniz.\n");
                }
            } while (m1 == 0 && m2 == 0);
                printf("Malzemenin ilk sicakligi T1 (C): ");
                scanf("%lf", &T1);
                printf("Suyun ilk sicakligi T2 (C): ");
                scanf("%lf", &T2);
                isilDengeDeneyi9(malzemeler, ozgulIsi, &m1, &T1, &m2, &T2, muhendisinAdi, sicilNumarasi);
                deneySayisi++;
                break;
                }
            case 0:
                printf("\n========== OTURUM OZETI ==========\n");
                printf("Muhendis      : %s (Sicil: %s)\n", muhendisinAdi, sicilNumarasi);
                printf("Yapilan Deney : %d\n", deneySayisi);
                printf("Iyi calismalar dilerim!\n");
                break;
            default:
                printf("Hatali secim! Lutfen 0 ile 9 arasinda bir sayi giriniz.\n");
        }


}
while(secim!=0);



return 0;
}

void tutanakYaz(const char *muhendis, const char *sicil, int deneyNo, const char *deneyAdi) {
    printf("\n+----------------------------------------------+\n");
    printf("|       BTU MALZEME LAB - DENEY TUTANAGI       |\n");
    printf("+----------------------------------------------+\n");
    printf(" Muhendis : %s (Sicil: %s)\n", muhendis, sicil);
    printf(" Deney %d  : %s\n", deneyNo, deneyAdi);
    printf("------------------------------------------------\n");
}

void tutanakSonlandir(const char **malzemeler, double *sonuclar, const char *birim) {
    int maxIndis, minIndis;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);

    printf("------------------------------------------------\n");
    printf(" En yuksek : %s (%.2f %s)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis), birim);
    printf(" En dusuk  : %s (%.2f %s)\n", *(malzemeler + minIndis), *(sonuclar + minIndis), birim);
    printf("+----------------------------------------------+\n");

    free(sonuclar);
}


double pozitifDeger(const char *mesaj, int sifirYasak) {
    double deger;
    do {
        printf("%s", mesaj);
        scanf("%lf", &deger);
        deger = (deger < 0) ? -deger : deger;
        if (sifirYasak && deger == 0) {
            printf("Uyari: Bu deger sifir olamaz! Lutfen yeniden giriniz.\n");
        }
    } while (sifirYasak && deger == 0);
    return deger;
}

void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis){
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

void IsiMiktariDeneyi1(const char **malzemeler, const double *ozgulIsi,
                       const double *m, const double *deltaT,
                       const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    tutanakYaz(muhendis, sicil, 1, "Isi Miktari");
    printf(" Girdiler : m = %.2f kg, dT = %.2f C\n", *m, *deltaT);
    printf("------------------------------------------------\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*m) * (*(ozgulIsi + i)) * (*deltaT);
        printf("%-10s : Q = %.2f J\n", *(malzemeler + i), *(sonuclar + i));
    }

    printf("------------------------------------\n");
    if (*deltaT < 0) {
        printf("Yorum      : Sicaklik dustugu icin cisim isi verdi.\n");
    } else if (*deltaT > 0) {
        printf("Yorum      : Sicaklik arttigi icin cisim isi aldi.\n");
    } else {
        printf("Yorum      : Sicaklik degisimi olmadigi icin isi alisverisi yok.\n");
    }

    tutanakSonlandir(malzemeler,sonuclar,"J");
}

void SicaklikDegisimiDeneyi2(const char **malzemeler, const double *ozgulIsi,
                             const double *Q, const double *m,
                             const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }
    tutanakYaz(muhendis, sicil, 2, "Sicaklik Degisimi");
    printf(" Girdiler : Q = %.2f J, m = %.2f kg\n", *Q, *m);
    printf("------------------------------------------------\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*Q) / ((*m) * (*(ozgulIsi + i)));
        printf("%-10s : dT = %.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }

    printf("------------------------------------\n");
    if (*Q > 0) {
        printf("Yorum      : Cisim isi aldigi icin sicakligi artti.\n");
    } else if (*Q < 0) {
        printf("Yorum      : Cisim isi verdigi icin sicakligi dustu.\n");
    } else {
        printf("Yorum      : Isi alisverisi olmadigi icin sicaklik degismedi.\n");
    }

    tutanakSonlandir(malzemeler, sonuclar, "C");
}

void KutleOlcumDeneyi3(const char **malzemeler, const double *ozkutle,
                       const double *V, const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    tutanakYaz(muhendis, sicil, 3, "Kutle Olcum");
    printf(" Girdiler : V = %.2f m^3\n", *V);
    printf("------------------------------------------------\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(ozkutle + i)) * (*V);
        printf("%-10s : m = %.2f kg\n", *(malzemeler + i), *(sonuclar + i));
    }

    printf("------------------------------------\n");
    printf("Yorum      : Ayni hacimde ozkutlesi buyuk olan malzeme daha agir cikar.\n");

    tutanakSonlandir(malzemeler, sonuclar, "kg");
}

void isiSigasiDeneyi4(const char **malzemeler,const double *ozkutle,const double *ozgulIsi,
                      const double *V,const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }
    tutanakYaz(muhendis, sicil, 4, "Isi Sigasi");
    printf(" Girdiler : V = %.2f m^3\n", *V);
    printf("------------------------------------------------\n");

     for (int i = 0; i < MALZEME_SAYISI; i++) {
        double kutle = (*(ozkutle + i)) * (*V);
        *(sonuclar + i) = kutle * (*(ozgulIsi + i));
        printf("%-10s : C = %.2f J/K\n", *(malzemeler + i), *(sonuclar + i));
    }
    printf("------------------------------------\n");
    printf("Yorum      : Isi sigasi buyuk olan malzemenin sicakligini 1 Kelvin artirmak daha zordur.\n");
    tutanakSonlandir(malzemeler, sonuclar, "J/K");
    }

void boycaUzamaDeneyi5(const char **malzemeler, const double *boycaUzamaKatsayisi,
                       const double *L0, const double *deltaT,
                       const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    tutanakYaz(muhendis, sicil, 5, "Boyca Uzama");
    printf(" Girdiler : L0 = %.2f m, dT = %.2f C\n", *L0, *deltaT);
    printf("------------------------------------------------\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double dL_m = (*L0) * (*(boycaUzamaKatsayisi + i)) * (*deltaT);
        double dL_mm = dL_m * 1000.0;
        double L_son = (*L0) + dL_m;

        *(sonuclar + i) = dL_mm;
        printf("%-10s : dL = %.2f mm | L = %.6f m\n", *(malzemeler + i), dL_mm, L_son);
    }

    printf("------------------------------------\n");
    if (*deltaT > 0) {
        printf("Yorum      : Sicaklik artisiyla malzemeler uzadi; en cok uzayan Kursun, en az Titanyumdur.\n");
    } else if (*deltaT < 0) {
        printf("Yorum      : Sicaklik dustugu icin malzemelerde buzulme (kisalma) olustu.\n");
    } else {
        printf("Yorum      : Sicaklik degisimi olmadigi icin boy degismedi.\n");
    }
    tutanakSonlandir(malzemeler, sonuclar, "mm");
}

void hacimceGenlesmeDeneyi6(const char **malzemeler, const double *boycaUzamaKatsayisi,
                            const double *V0, const double *deltaT,
                            const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    tutanakYaz(muhendis, sicil, 6, "Hacimce Genlesme");
    printf(" Girdiler : V0 = %.2f m^3, dT = %.2f C\n", *V0, *deltaT);
    printf("------------------------------------------------\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*V0) * (3.0 * (*(boycaUzamaKatsayisi + i))) * (*deltaT) * 1e6;
        printf("%-10s : dV = %.2f cm^3\n", *(malzemeler + i), *(sonuclar + i));
    }

    printf("------------------------------------\n");
    if (*deltaT > 0) {
        printf("Yorum      : Sicaklik artisiyla hacim genlesti (3*alpha katsayisi).\n");
    } else if (*deltaT < 0) {
        printf("Yorum      : Soguma nedeniyle hacimce buzulme gerceklesti.\n");
    } else {
        printf("Yorum      : Sicaklik degisimi sifir, hacim degismedi.\n");
    }

    tutanakSonlandir(malzemeler, sonuclar, "cm^3");
}

void isiIletimiDeneyi7(const char **malzemeler, const double *isiIletkenligi,
                       const double *A, const double *d,
                       const double *T1, const double *T2,
                       const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }


    tutanakYaz(muhendis, sicil, 7, "Isi Iletimi");
    printf(" Girdiler : A = %.2f m^2, d = %.2f m, T1 = %.2f C, T2 = %.2f C\n", *A, *d, *T1, *T2);
    printf("------------------------------------------------\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(isiIletkenligi + i)) * (*A) * ((*T1) - (*T2)) / (*d);
        printf("%-10s : P = %.2f W\n", *(malzemeler + i), *(sonuclar + i));
    }

    printf("------------------------------------\n");
    if (*T1 > *T2) {
        printf("Yorum      : Isi T1'den T2'ye akar; en iyi iletken Gumus, en iyi yalitkan Camdir.\n");
    } else if (*T1 < *T2) {
        printf("Yorum      : T2 > T1 oldugu icin isi ters yonde (T2'den T1'e) akar.\n");
    } else {
        printf("Yorum      : Sicaklik farki olmadigi icin isi iletimi gerceklesmedi.\n");
    }

    tutanakSonlandir(malzemeler, sonuclar, "W");
}

void isiticiSuresiDeneyi8(const char **malzemeler, const double *ozgulIsi,
                          const double *m, const double *deltaT, const double *P,
                          const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }
   tutanakYaz(muhendis, sicil, 8, "Isitici Suresi");
    printf(" Girdiler : m = %.2f kg, dT = %.2f C, P = %.2f W\n", *m, *deltaT, *P);
    printf("------------------------------------------------\n");
    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double t = ((*m) * (*(ozgulIsi + i)) * (*deltaT)) / (*P);
        *(sonuclar + i) = t;

        int toplamSn = (int)(t + 0.5);
        int dk = toplamSn / 60;
        int sn = toplamSn % 60;
        printf("%-10s : t = %.2f s (%02d dk : %02d sn)\n", *(malzemeler + i), t, dk, sn);
    }

    printf("------------------------------------\n");
    printf("Yorum      : Ozgul isisi buyuk olan malzemenin isinma suresi daha uzundur.\n");

    tutanakSonlandir(malzemeler, sonuclar, "s");
}

void isilDengeDeneyi9(const char **malzemeler, const double *ozgulIsi,
                      const double *m1, const double *T1,
                      const double *m2, const double *T2,
                      const char *muhendis, const char *sicil) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    tutanakYaz(muhendis, sicil, 9, "Isil Denge");
    printf(" Girdiler : m1 = %.2f kg, T1 = %.2f C | m2 = %.2f kg, T2 = %.2f C\n", *m1, *T1, *m2, *T2);
    printf("------------------------------------------------\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double pay = (*m1) * (*(ozgulIsi + i)) * (*T1) + (*m2) * c_su * (*T2);
        double payda = (*m1) * (*(ozgulIsi + i)) + (*m2) * c_su;
        *(sonuclar + i) = pay / payda;
        printf("%-10s : T_son = %.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }

    printf("------------------------------------\n");
    if (*T1 > *T2) {
        printf("Yorum      : Malzeme isi verdi, su isi aldi.\n");
    } else if (*T1 < *T2) {
        printf("Yorum      : Su isi verdi, malzeme isi aldi.\n");
    } else {
        printf("Yorum      : Isi alisverisi olmadi.\n");
    }

    tutanakSonlandir(malzemeler, sonuclar, "C");
}








