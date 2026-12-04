/*
 * 1-topshiriq, 6-variant, 1-masala (C asoslari)
 * Satrdagi unli (a, e, i, o, u), undosh harflar, raqamlar va bo'shliqlar
 * sonini aniqlash. Faqat lotin alifbosi hisobga olinadi; o' va g' dagi
 * apostrof harf hisoblanmaydi (u "boshqa belgi" bo'ladi).
 *
 * Kompilyatsiya: gcc -Wall -Wextra -o masala1 masala1.c
 */
#include <stdio.h>
#include <string.h>

#define MAX 100                     /* satrning eng katta uzunligi */

/* Harf unli ekanligini tekshiradi (katta-kichik farqi yo'q) */
int unlimi(char c)
{
    if (c >= 'A' && c <= 'Z')
        c = c - 'A' + 'a';          /* kichik harfga o'tkazamiz */
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

/* Lotin harfimi */
int harfmi(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

/* Satrni oddiy indeks bilan aylanib, hisoblagichlarni massivga yozadi:
 * natija[0] - unlilar, [1] - undoshlar, [2] - raqamlar,
 * [3] - bo'shliqlar, [4] - boshqa belgilar */
void sanash(const char s[], int natija[5])
{
    int i;
    for (i = 0; i < 5; i++)
        natija[i] = 0;

    for (i = 0; s[i] != '\0'; i++) {
        if (harfmi(s[i])) {
            if (unlimi(s[i]))
                natija[0]++;
            else
                natija[1]++;
        } else if (s[i] >= '0' && s[i] <= '9') {
            natija[2]++;
        } else if (s[i] == ' ') {
            natija[3]++;
        } else {
            natija[4]++;            /* apostrof, tinish belgilari va h.k. */
        }
    }
}

/* Satrni fgets bilan o'qiydi. 1 - muvaffaqiyat, 0 - bo'sh satr,
 * -1 - juda uzun satr, -2 - EOF. */
int satr_oqi(char s[], int hajm)
{
    int c;
    size_t len;

    if (fgets(s, hajm, stdin) == NULL)
        return -2;
    len = strlen(s);
    if (len > 0 && s[len - 1] == '\n') {
        s[len - 1] = '\0';          /* oxiridagi '\n' ni olib tashlaymiz */
        len--;
    } else if (len == (size_t)hajm - 1) {
        /* '\n' sig'madi: satr chegaradan uzun. Qoldig'ini tashlab yuboramiz */
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        return -1;
    }
    return len > 0 ? 1 : 0;
}

int main(void)
{
    char s[MAX + 2];                /* MAX ta belgi + '\n' + '\0' */
    int natija[5];
    int holat;

    printf("Satr kiriting (ko'pi bilan %d ta belgi): ", MAX);
    holat = satr_oqi(s, sizeof(s));

    if (holat == -2) {
        printf("Xato: hech narsa kiritilmadi!\n");
        return 1;
    }
    if (holat == -1) {
        printf("Xato: satr %d belgidan uzun!\n", MAX);
        return 1;
    }
    if (holat == 0) {
        printf("Xato: bo'sh satr kiritildi!\n");
        return 1;
    }

    sanash(s, natija);

    printf("Satr: \"%s\" (uzunligi %zu)\n", s, strlen(s));
    printf("Unlilar:          %d\n", natija[0]);
    printf("Undoshlar:        %d\n", natija[1]);
    printf("Raqamlar:         %d\n", natija[2]);
    printf("Bo'shliqlar:      %d\n", natija[3]);
    printf("Boshqa belgilar:  %d\n", natija[4]);
    return 0;
}
