
#include <stdio.h>
#include <string.h>

void ReadInput(char text[], int size) {
    if (fgets(text, size, stdin) == NULL) {
        text[0] = '\0';
        return;
    }

    text[strcspn(text, "\n")] = '\0';
}

int main() {
    char text[100];

    printf("Masukkan teks: ");

    ReadInput(text, sizeof(text));

    if (text[0] == '\0') {
        printf("Input tidak boleh kosong!\n");
    } else {
        printf("Hasil input: %s\n", text);
    }

    return 0;
}
