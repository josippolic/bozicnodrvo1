#define _CRT_SECURE_NO_WARNINGS  // MORA BITI NA VRHU

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
void clear_screen() { system("cls"); }
void sleep_ms(int ms) { Sleep(ms); }
#else
#include <unistd.h>
void clear_screen() { system("clear"); }
void sleep_ms(int ms) { usleep(ms * 1000); }
#endif

int main(void) {
    int visina, sirina;

    printf("Unesi visinu bora: ");
    if (scanf("%d", &visina) != 1 || visina < 3) {
        printf("Neispravna visina.\n");
        return 1;
    }

    printf("Unesi sirinu bora: ");
    if (scanf("%d", &sirina) != 1 || sirina < 3) {
        printf("Neispravna sirina.\n");
        return 1;
    }

    // Po želji: širina da bude neparna radi centriranja
    if (sirina % 2 == 0) {
        sirina--;
    }

    srand((unsigned)time(NULL));

    const int broj_frejmova = 20;
    const int kasnjenje_ms = 200;

    for (int frame = 0; frame < broj_frejmova; frame++) {
        clear_screen();

        for (int red = 0; red < visina; red++) {

            int broj_znakova = 1 + 2 * red;
            if (broj_znakova > sirina) broj_znakova = sirina;

            int lijevi_razmak = (sirina - broj_znakova) / 2;

            for (int i = 0; i < lijevi_razmak; i++)
                putchar(' ');

            for (int k = 0; k < broj_znakova; k++) {
                if (red == 0 && k == broj_znakova / 2) {
                    putchar('*'); // zvijezda
                }
                else {
                    int je_lampica = (rand() % 100) < 15;
                    if (je_lampica) {
                        char lampice[] = { 'o', '+', '@' };
                        putchar(lampice[rand() % 3]);
                    }
                    else {
                        putchar('^');
                    }
                }
            }
            putchar('\n');
        }

        // Deblo
        for (int d = 0; d < 2; d++) {
            int lijevi_razmak = sirina / 2 - 1;
            for (int i = 0; i < lijevi_razmak; i++)
                putchar(' ');
            printf("|||\n");
        }

        sleep_ms(kasnjenje_ms);
    }

    return 0;
}
