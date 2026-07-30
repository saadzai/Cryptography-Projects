
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ===== COLORS =====
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define CYAN    "\033[1;36m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define RED     "\033[1;31m"
#define BLUE    "\033[1;34m"

// ===== Clear Screen =====
void clearScreen() {
    printf("\033[2J\033[1;1H");
}

// ===== Heading =====
void printHeading() {
    printf(CYAN BOLD);
    printf("========================================================\n");
    printf("            XOR FILE ENCRYPTION / DECRYPTION           \n");
    printf("========================================================\n" RESET);
}

// ===== Convert password → XOR key =====
int generateKey(char password[]) {
    int sum = 0;
    for (int i = 0; password[i] != '\0'; i++) {
        sum += password[i];
    }
    return sum % 256;
}

// ===== XOR Function (Encrypt + Decrypt) =====
// FIXED: Returns 1 on success, 0 on failure
int xorProcess(const char *input, const char *output, int key) {
    FILE *fin = fopen(input, "rb");
    if (!fin) {
        printf(RED " Error: Cannot open input file '%s'!\n" RESET, input);
        return 0;
    }

    FILE *fout = fopen(output, "wb");
    if (!fout) {
        printf(RED " Error: Cannot create output file '%s'!\n" RESET, output);
        fclose(fin);
        return 0;
    }

    int ch;
    while ((ch = fgetc(fin)) != EOF) {
        fputc(ch ^ key, fout);
    }

    fclose(fin);
    fclose(fout);
    return 1;
}

// ===== Clear input buffer =====
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// ===== MAIN PROGRAM =====
int main() {
    char inputFile[100], outputFile[100], password[100];
    int choice;

    while (1) {
        clearScreen();
        printHeading();

        printf(BLUE BOLD);
        printf(" [1] Encrypt File\n");
        printf(" [2] Decrypt File\n");
        printf(" [3] Exit Program\n" RESET);
        printf("--------------------------------------------------------\n");

        printf(YELLOW " Enter choice: " RESET);
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf(RED " Invalid input! Press Enter..." RESET);
            getchar();
            continue;
        }
        clearInputBuffer();  // FIXED: clear leftover newline

        if (choice == 3) {
            printf(GREEN "\n Exiting program... Goodbye!\n" RESET);
            break;
        }

        if (choice != 1 && choice != 2) {
            printf(RED " Invalid choice! Press Enter..." RESET);
            getchar();
            continue;
        }

        printf("\n" CYAN " Enter input file name: " RESET);
        scanf("%99s", inputFile);  // FIXED: limit input length

        printf(CYAN " Enter output file name: " RESET);
        scanf("%99s", outputFile);

        // FIXED: Check if same file
        if (strcmp(inputFile, outputFile) == 0) {
            printf(RED " Error: Input and output cannot be same file!\n" RESET);
            clearInputBuffer();
            printf(YELLOW " Press Enter to continue..." RESET);
            getchar();
            continue;
        }

        printf(CYAN " Enter password: " RESET);
        scanf("%99s", password);
        clearInputBuffer();

        int key = generateKey(password);

        // FIXED: Check return value
        if (xorProcess(inputFile, outputFile, key)) {
            if (choice == 1)
                printf(GREEN "\n File Encrypted Successfully!\n" RESET);
            else
                printf(GREEN "\n File Decrypted Successfully!\n" RESET);
        }

        printf(YELLOW "\n Press Enter to return to menu..." RESET);
        getchar();
    }

    return 0;
}
