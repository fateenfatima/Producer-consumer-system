// main.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "method_headers.h"
// cross-platform clear
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// center text (approx)
void centerText(const char *text) {
    const int width = 80;
    int len = (int)strlen(text);
    int pad = (width - len) / 2;
    if (pad < 0) pad = 0;
    for (int i = 0; i < pad; ++i) putchar(' ');
    puts(text);
}

int main(void) {
    int choice;
    while (1) {
        clearScreen();
        centerText("==========================================");
        centerText(" Producer - Consumer Problem (Main Menu) ");
        centerText("==========================================");
        putchar('\n');

        printf("\t\t\t1. Simple Counter\n");
        printf("\t\t\t2. Buffer(array) without lock\n");
        printf("\t\t\t3. Mutex Only \n");
        printf("\t\t\t4. Mutex with Semaphore\n");
        printf("\t\t\t5. Binary Semaphore\n");
        printf("\t\t\t6. Monitor Solution\n");
        printf("\t\t\t7. Exit\n");

        printf("\n");
        centerText("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            // flush stdin
            int c; while ((c = getchar()) != '\n' && c != EOF) {}
            continue;
        }
        clearScreen();

        switch (choice) {
            case 1:
                centerText("1. Simple Counter");
                method1();
                break;
            case 2:
                centerText("2. Buffer(array) without lock");
                method2();
                break;
            case 3:
                centerText("3. Mutex Only ");
                method3();
                break;
            case 4:
                centerText("4. Mutex with Semaphore");
                method4();
                break;
            case 5:
                centerText("5. Binary Semaphore");
                method6();
                break;
            case 6:
                centerText("6. Monitor Solution: using mutex & condition variable");
                method7();
                break;
            case 7:
                centerText("Exiting Program...");
                return 0;
            default:
                centerText("Invalid choice! Try again.");
        }
        //printf("\nPress Enter to return to menu...");
        getchar(); // consume leftover newline from scanf
        getchar(); // wait for Enter
    }
    return 0;
}