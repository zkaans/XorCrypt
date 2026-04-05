#include "crypto.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 4096

int xor_encrypt_decrypt_file(const char *input_path, const char *output_path, const char *key) {
    if (!input_path || !output_path || !key) {
        fprintf(stderr, "Hata: Gecersiz argumanlar.\n");
        return -1;
    }

    size_t key_len = strlen(key);
    if (key_len == 0) {
        fprintf(stderr, "Hata: Sifre (anahtar) bos olamaz.\n");
        return -1;
    }

    FILE *in_file = fopen(input_path, "rb");
    if (!in_file) {
        perror("Giris dosyasi acilamadi");
        return -1;
    }

    FILE *out_file = fopen(output_path, "wb");
    if (!out_file) {
        perror("Cikis dosyasi acilamadi");
        fclose(in_file);
        return -1;
    }

    unsigned char buffer[BUFFER_SIZE];
    size_t bytes_read;
    size_t key_index = 0;

    // Dosyayı parça parça oku, belleği tüketmeden işlem yap
    while ((bytes_read = fread(buffer, 1, BUFFER_SIZE, in_file)) > 0) {
        // Her byte'ı XOR işlemine sok
        for (size_t i = 0; i < bytes_read; ++i) {
            buffer[i] ^= key[key_index % key_len];
            key_index++; // Anahtarda ilerle, dosya boyutu anahtardan büyük olsa da tekrar baştan başlar (% key_len)
        }
        
        // İşlenmiş parçayı çıkış dosyasına yaz
        size_t bytes_written = fwrite(buffer, 1, bytes_read, out_file);
        if (bytes_written != bytes_read) {
            perror("Cikis dosyasina yazilirken hata olustu");
            fclose(in_file);
            fclose(out_file);
            return -1;
        }
    }

    // Okuma sırasında hata oluştu mu kontrol et
    if (ferror(in_file)) {
        perror("Giris dosyasi okunurken hata olustu");
        fclose(in_file);
        fclose(out_file);
        return -1;
    }

    fclose(in_file);
    fclose(out_file);
    return 0;
}
