/*
 * 1-topshiriq, 6-variant, 2-masala (pointerlar)
 * Satrni indekssiz, char *p bilan '\0' gacha yurib hisoblaymiz;
 * hisoblagichlar funksiyadan pointerlar orqali qaytariladi.
 *
 * Kompilyatsiya: gcc -Wall -Wextra -o masala2 masala2.c
 */
#include <stdio.h>
#include <string.h>

#define MAX 100

/* Natijalar 5 ta pointer orqali chaqiruvchining o'zgaruvchilariga yoziladi.
 * Satr elementlariga [] bilan emas, faqat *p bilan murojaat qilinadi. */
void sanash(const char *s, int *unli, int *undosh, int *raqam,
            int *bosh, int *boshqa)
{
    const char *p;
    char c;

    *unli = *undosh = *raqam = *bosh = *boshqa = 0;

    for (p = s; *p != '\0'; p++) {          /* pointer '\0' gacha yuradi */
        c = *p;
        if (c >= 'A' && c <= 'Z')
            c = c - 'A' + 'a';              /* kichik harfga */

        if (c >= 'a' && c <= 'z') {
            if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u')
                (*unli)++;                  /* *unli++ emas! qavs shart */
            else
                (*undosh)++;
        } else if (c >= '0' && c <= '9') {
            (*raqam)++;
        } else if (c == ' ') {
            (*bosh)++;
        } else {
            (*boshqa)++;                    /* apostrof va boshqalar */
        }
    }
}

/* Satr uzunligi pointerlar ayirmasi bilan: oxirgi manzil - boshlang'ich */
size_t uzunlik(const char *s)
{
    const char *p = s;
    while (*p)
        p++;
    return (size_t)(p - s);
}

/* fgets bilan o'qish: 1 - yaxshi, 0 - bo'sh, -1 - uzun, -2 - EOF */
int satr_oqi(char *s, int hajm)
{
    int c;
    char *oxir;

    if (fgets(s, hajm, stdin) == NULL)
        return -2;
    oxir = strchr(s, '\n');
    if (oxir != NULL) {
        *oxir = '\0';
    } else if (uzunlik(s) == (size_t)hajm - 1) {
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        return -1;
    }
    return *s != '\0';
}

int main(void)
{
    char s[MAX + 2];
    int unli, undosh, raqam, bosh, boshqa;
    int holat;

    printf("Satr kiriting (ko'pi bilan %d ta belgi): ", MAX);
    holat = satr_oqi(s, sizeof(s));
    if (holat == -2) { printf("Xato: hech narsa kiritilmadi!\n"); return 1; }
    if (holat == -1) { printf("Xato: satr %d belgidan uzun!\n", MAX); return 1; }
    if (holat == 0)  { printf("Xato: bo'sh satr kiritildi!\n");   return 1; }

    sanash(s, &unli, &undosh, &raqam, &bosh, &boshqa);

    printf("Satr boshi manzili:        s     = %p\n", (void *)s);
    printf("Oxirgi belgi ('\\0') manzili: s + %zu = %p\n",
           uzunlik(s), (void *)(s + uzunlik(s)));
    printf("Hisoblagich manzili:      &unli  = %p\n", (void *)&unli);
    printf("Hisoblagich manzili:      &undosh= %p\n", (void *)&undosh);
    printf("Uzunlik (pointerlar ayirmasi): %zu\n", uzunlik(s));
    printf("Unlilar: %d, undoshlar: %d, raqamlar: %d, bo'shliqlar: %d, boshqa: %d\n",
           unli, undosh, raqam, bosh, boshqa);
    return 0;
}
