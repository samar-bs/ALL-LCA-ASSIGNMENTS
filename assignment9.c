#include <stdio.h>

int main(void) {
    char source_name[256];
    char dest_name[256];
    FILE *src_file = NULL;
    FILE *dest_file = NULL;
    int ch;

    printf("Enter source file name: ");
    if (scanf("%255s", source_name) != 1) {
        fprintf(stderr, "Invalid source file name.\n");
        return 1;
    }

    printf("Enter destination file name: ");
    if (scanf("%255s", dest_name) != 1) {
        fprintf(stderr, "Invalid destination file name.\n");
        return 1;
    }

    src_file = fopen(source_name, "rb");
    if (src_file == NULL) {
        perror("Error opening source file");
        return 1;
    }

    dest_file = fopen(dest_name, "wb");
    if (dest_file == NULL) {
        perror("Error opening destination file");
        fclose(src_file);
        return 1;
    }

    while ((ch = fgetc(src_file)) != EOF) {
        if (fputc(ch, dest_file) == EOF) {
            perror("Error writing to destination file");
            fclose(src_file);
            fclose(dest_file);
            return 1;
        }
    }

    if (ferror(src_file)) {
        perror("Error reading from source file");
        fclose(src_file);
        fclose(dest_file);
        return 1;
    }

    printf("Contents copied from '%s' to '%s' successfully.\n", source_name, dest_name);

    fclose(src_file);
    fclose(dest_file);
    return 0;
}
