#include <stdio.h>
#include <string.h>

void ReadInput(char text[], int size) {
    fgets(text, size, stdin);

    text[strcspn(text, "\n")] = '\0';
}

int main() {
    char text[100];

    printf("Masukkan teks: ");
    ReadInput(text, sizeof(text));

    printf("Hasil input: %s\n", text);

    return 0;
}