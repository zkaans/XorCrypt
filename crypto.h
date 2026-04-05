#ifndef CRYPTO_H
#define CRYPTO_H

#include <stddef.h>

// Dosyayı verilen anahtarla (key) XOR yöntemi kullanarak şifreler veya deşifreler.
// Başarı durumunda 0, hata durumunda 0'dan farklı bir değer döner.
int xor_encrypt_decrypt_file(const char *input_path, const char *output_path, const char *key);

#endif // CRYPTO_H
