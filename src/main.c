#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include "Passerkort.h"
#include "Kortlista.h"
#include "door.h"
#include "safeinput.h"

#define KORTFIL "data/kortregister.txt"

static void skriv_meny(void) {
    printf("\n=== Passagesystem - Huvudmeny (max 5 tecken) ===\n");
    printf("1. Oppna dorren pa distans\n");
    printf("2. Lista samtliga kort\n");
    printf("3. Lagg till ett nytt kort\n");
    printf("4. Andra behorighet for befintligt kort\n");
    printf("5. Simulera en kortskanning\n");
    printf("6. Avsluta programmet\n");
}

static int hantera_lagg_till_kort(Kortlista *lista) {
    char kortnummer[KORTNUMMER_MAX];
    int behorighet_val = 0;
    int status;

    printf("Ange kortnummer (1-5 tecken, A-Z/a-z/0-9): ");
    status = las_rad(kortnummer, sizeof(kortnummer));
    if (status == -1) {
        return -1;
    }
    if (status == 0) {
        printf("Ogiltig eller for lang inmatning (max 5 tecken).\n");
        return 0;
    }

    if (!giltigt_kortnummer(kortnummer)) {
        printf("Ogiltigt kortnummer. Maste vara 1-5 tecken (A-Z, a-z, 0-9).\n");
        return 0;
    }

    printf("Behorighet (0 = Ingen, 1 = Aktiv): ");
    status = las_heltal(&behorighet_val);
    if (status == -1) {
        return -1;
    }
    if (status == 0 ||
        (behorighet_val != BEHORIGHET_INGEN && behorighet_val != BEHORIGHET_AKTIV)) {
        printf("Ogiltig behorighet. Kortet lades inte till.\n");
        return 0;
    }

    Behorighet beh = (behorighet_val == BEHORIGHET_AKTIV)
                         ? BEHORIGHET_AKTIV
                         : BEHORIGHET_INGEN;

    LaggTillResultat resultat = lagg_till_kort(lista, kortnummer, beh);

    switch (resultat) {
        case LAGG_TILL_OK:
            printf("Kort '%s' tillagt (%s).\n", kortnummer, behorighet_till_text(beh));
            if (!spara_kort(lista)) {
                fprintf(stderr, "Varning: Kortregistret kunde inte sparas till %s.\n", KORTFIL);
            }
            break;

        case LAGG_TILL_FINNS_REDAN:
            printf("Kort '%s' finns redan registrerat.\n", kortnummer);
            break;

        case LAGG_TILL_MINNESFEL:
            printf("Kunde inte lagga till kort '%s' (saknar ledigt minne).\n", kortnummer);
            break;

        case LAGG_TILL_OGILTIGT:
        default:
            printf("Kunde inte lagga till kort '%s' (ogiltig data).\n", kortnummer);
            break;
    }

    return 1;
}

static int hantera_andra_behorighet(Kortlista *lista) {
    char kortnummer[KORTNUMMER_MAX];
    int status;

    printf("Ange kortnummer for att andra behorighet: ");
    status = las_rad(kortnummer, sizeof(kortnummer));
    if (status == -1) {
        return -1;
    }
    if (status == 0) {
        printf("Ogiltig eller for lang inmatning (max 5 tecken).\n");
        return 0;
    }

    if (!giltigt_kortnummer(kortnummer)) {
        printf("Ogiltigt kortnummer. Maste vara 1-5 tecken (A-Z, a-z, 0-9).\n");
        return 0;
    }

    if (andra_behorighet(lista, kortnummer)) {
        printf("Behorigheten for kort '%s' har andrats.\n", kortnummer);
        if (!spara_kort(lista)) {
            fprintf(stderr, "Varning: Kortregistret kunde inte sparas till %s.\n", KORTFIL);
        }
    } else {
        printf("Kunde inte andra behorighet (kortet hittades inte).\n");
    }

    return 1;
}

static int hantera_kortskanning(const Kortlista *lista) {
    char testkort[KORTNUMMER_MAX];
    int status;

    printf("Ange kortnummer att testa vid dorren: ");
    status = las_rad(testkort, sizeof(testkort));
    if (status == -1) {
        return -1;
    }
    if (status == 0) {
        printf("Statuslampa: ROD - ogiltig eller for lang inmatning (max 5 tecken).\n");
        return 0;
    }

    PassageResultat resultat = kontrollera_passage(lista->kort, lista->antal, testkort);

    switch (resultat) {
        case PASSAGE_BEVILJAD:
            printf("Statuslampa: GRON - passage beviljad for kort %s.\n", testkort);
            break;
        case PASSAGE_NEKAD_INAKTIV:
            printf("Statuslampa: ROD - passage nekad: kort %s har ingen aktiv behorighet.\n", testkort);
            break;
        case PASSAGE_NEKAD_EJ_REGISTRERAT:
            printf("Statuslampa: ROD - passage nekad: kortnummer %s ar okant (inte registrerat).\n",
                   testkort);
            break;
        case PASSAGE_NEKAD_OGILTIG_INMATNING:
        default:
            printf("Statuslampa: ROD - passage nekad: inget kortnummer angivet.\n");
            break;
    }

    return 1;
}

int main(void) {
    Kortlista lista;
    int val = 0;
    int kor = 1;

    if (!init_kortlista(&lista, KORTFIL)) {
        fprintf(stderr, "Kunde inte initiera kortlistan.\n");
        return EXIT_FAILURE;
    }

    if (!ladda_kort(&lista)) {
        fprintf(stderr, "Varning: Kunde inte lasa in hela kortregistret fran %s.\n", KORTFIL);
    }

    while (kor) {
        int input_status;
        skriv_meny();
        input_status = las_heltal(&val);
        if (input_status == -1) {
            printf("\nSlut pa indata (EOF). Avslutar.\n");
            kor = 0;
            continue;
        }
        if (input_status == 0) {
            printf("Ogiltigt val. Ange en siffra mellan 1 och 6.\n");
            continue;
        }

        switch (val) {
            case 1:
                oppna_dorr_pa_distans();
                break;

            case 2:
                visa_kort(&lista);
                break;

            case 3:
                if (hantera_lagg_till_kort(&lista) == -1) {
                    printf("\nSlut pa indata (EOF). Avslutar.\n");
                    kor = 0;
                }
                break;

            case 4:
                if (hantera_andra_behorighet(&lista) == -1) {
                    printf("\nSlut pa indata (EOF). Avslutar.\n");
                    kor = 0;
                }
                break;

            case 5:
                if (hantera_kortskanning(&lista) == -1) {
                    printf("\nSlut pa indata (EOF). Avslutar.\n");
                    kor = 0;
                }
                break;

            case 6:
                if (!spara_kort(&lista)) {
                    fprintf(stderr, "Varning: Kortregistret kunde inte sparas till %s.\n", KORTFIL);
                }
                kor = 0;
                break;

            default:
                printf("Ogiltigt val. Ange en siffra mellan 1 och 6.\n");
                break;
        }
    }

    frigor_kortlista(&lista);
    printf("Programmet avslutat.\n");
    return EXIT_SUCCESS;
}