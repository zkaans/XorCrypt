#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "crypto.h"

void print_usage(const char *program_name) {
    printf("Kullanim: %s <-e | -d> <giris_dosyasi> <cikis_dosyasi> <sifre>\n", program_name);
    printf("Secenekler:\n");
    printf("  -e    Dosyayi sifrele (Encrypt)\n");
    printf("  -d    Dosyayi desifrele (Decrypt) - XOR simetrik oldugu icin -e ile ayni islemi yapar\n");
    printf("\nOrnek:\n");
    printf("  %s -e gizli.txt sifreli.bin \"benimsifrem\"\n", program_name);
}

int main(int argc, char *argv[]) {
    // Toplam 5 argüman bekliyoruz: program_adi, mod, giris_dosyasi, cikis_dosyasi, sifre
    if (argc != 5) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *mode = argv[1];
    const char *input_file = argv[2];
    const char *output_file = argv[3];
    const char *key = argv[4];

    if (strcmp(mode, "-e") != 0 && strcmp(mode, "-d") != 0) {
        fprintf(stderr, "Hata: Gecersiz mod '%s'. Lutfen -e veya -d kullanin.\n", mode);
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    printf("Islem basladi: %s -> %s (Mod: %s)\n", input_file, output_file, mode);
    
    // İşlemi crypto.c içindeki fonksiyona devrediyoruz
    int result = xor_encrypt_decrypt_file(input_file, output_file, key);
    
    if (result == 0) {
        printf("Islem basariyla tamamlandi!\n");
        return EXIT_SUCCESS;
    } else {
        fprintf(stderr, "Islem sirasinda bir hata olustu.\n");
        return EXIT_FAILURE;
    }
}
