# OS_T1_V06_Baxtiyorov — 1-topshiriq, 6-variant

C tili asoslari, kompilyatsiya bosqichlari va pointerlar.

## A qism — Hello World 4 bosqichda

```bash
gcc -E hello.c -o hello.i   # 1. preprotsessor
gcc -S hello.i -o hello.s   # 2. kompilyatsiya: assembler kodi
gcc -c hello.s -o hello.o   # 3. assemblerlash: obyekt fayl
gcc hello.o -o hello        # 4. linking: bajariluvchi fayl
./hello
```

## B qism

**1-masala** (`masala1.c`) — satrdagi unli, undosh harflar, raqamlar va bo'shliqlar sonini aniqlash (indeks bilan).

**2-masala** (`masala2.c`) — xuddi shu hisob, lekin satr indekssiz `char *p` bilan `'\0'` gacha aylaniladi,
hisoblagichlar funksiyadan pointerlar orqali qaytadi.

```bash
gcc -Wall -Wextra -o masala1 masala1.c
./masala1

gcc -Wall -Wextra -o masala2 masala2.c
./masala2
```
