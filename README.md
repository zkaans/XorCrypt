# Dosya Şifreleme Sistemi (File Encryptor)

Bu proje, dosyaları basit bir XOR şifreleme algoritması kullanarak şifrelemeye ve deşifrelemeye yarayan bir sistemdir. Sistem, performanslı dosya işlemleri için C dili ile yazılmış bir çekirdek uygulama (`encryptor.exe`) ve bu uygulamayı daha kullanıcı dostu hale getiren Python tabanlı bir Grafiksel Kullanıcı Arayüzü'nden (`gui.py`) oluşmaktadır.

## Sistem Mimarisi ve Bileşenler

Sistem temelde 4 ana dosyadan oluşmaktadır:

### 1. `crypto.c` ve `crypto.h` (Şifreleme Çekirdeği)
Bu dosyalar şifreleme mantığının bulunduğu kısımdır. 
- `xor_encrypt_decrypt_file` adında bir fonksiyon içerir.
- **Çalışma Mantığı:** Dosyayı belleği şişirmemek adına 4096 baytlık (4KB) bloklar halinde (`BUFFER_SIZE`) okur. Okunan her bir bayt, kullanıcı tarafından sağlanan şifre (anahtar - key) metnindeki karakterlerle sırasıyla **XOR (Özel Veya)** işlemine sokulur. 
- XOR simetrik bir işlem olduğu için (`A XOR B = C`, `C XOR B = A`), şifreleme ve deşifreleme işlemleri için tamamen aynı fonksiyon kullanılır.

### 2. `main.c` (CLI - Komut Satırı Arayüzü)
C ile yazılan çekirdek algoritmanın komut satırından çalıştırılabilmesini sağlayan ana programdır.
- Dışarıdan 4 adet argüman alır: Mod (`-e` veya `-d`), Giriş Dosyası, Çıkış Dosyası ve Şifre (Anahtar).
- Aldığı bu argümanları `crypto.c` içindeki fonksiyona iletir ve işlemi başlatır.
- İşlem sonucuna göre başarılı/başarısız mesajı döndürür.

### 3. `build.bat` (Derleme Betiği)
C kodlarını derlemek için kullanılan basit bir Windows toplu iş dosyasıdır.
- Sistemde yüklü olan `gcc` (GNU Compiler Collection) derleyicisini kullanarak `main.c` ve `crypto.c` dosyalarını birleştirir ve `encryptor.exe` adlı çalıştırılabilir dosyayı oluşturur.

### 4. `gui.py` (Kullanıcı Arayüzü - GUI)
Kullanıcıların komut satırı ile uğraşmadan, pencereler üzerinden işlem yapabilmesini sağlayan Python uygulamasıdır. `tkinter` kütüphanesi ile geliştirilmiştir.
- Kullanıcıya dosya seçme ve şifre girme imkanı sunar.
- Çıkış dosyası ismini otomatik belirler:
  - Şifreleme modunda dosya sonuna `.enc` uzantısı ekler.
  - Deşifreleme modunda dosya sonundan `.enc` uzantısını kaldırır. Eğer orijinal dosya `.enc` ile bitmiyorsa sonuna `_decrypted` ekler.
- Arka planda `subprocess` modülünü kullanarak C ile derlenmiş olan `encryptor.exe` programını gerekli parametrelerle çalıştırır.

---

## Kurulum ve Kullanım

### Gereksinimler
- **C Derleyicisi:** C kodlarını derlemek için sisteminizde `gcc` (MinGW vs. aracılığıyla) kurulu ve sistem PATH'ine eklenmiş olmalıdır.
- **Python:** Arayüzü çalıştırmak için bilgisayarınızda Python 3.x sürümü yüklü olmalıdır.

### Adım 1: Derleme (Build)
Sistemi kullanmaya başlamadan önce C kodlarını derleyerek `.exe` dosyasını oluşturmalısınız.
1. Proje dizininde bulunan `build.bat` dosyasına çift tıklayın veya komut satırından `build.bat` yazarak çalıştırın.
2. İşlem başarılı olduğunda dizinde `encryptor.exe` dosyası oluşacaktır.

### Adım 2: Kullanım Seçenekleri

**Seçenek A: Grafik Arayüz (GUI) ile Kullanım (Önerilen)**
1. `python gui.py` komutuyla veya `gui.py` dosyasına çift tıklayarak arayüzü başlatın.
2. Açılan pencereden "Seç" butonuna tıklayarak işlem yapmak istediğiniz dosyayı seçin.
3. "Şifre (Anahtar)" kutucuğuna gizli şifrenizi girin.
4. Dosyayı şifrelemek için **Şifrele**, önceden şifrelenmiş bir dosyayı açmak için **Deşifrele** butonuna tıklayın.

**Seçenek B: Komut Satırı (CLI) ile Kullanım**
Eğer arayüz kullanmak istemezseniz doğrudan `encryptor.exe` üzerinden işlem yapabilirsiniz:
- **Şifreleme:**
  ```cmd
  encryptor.exe -e gizli_dosya.txt sifreli_dosya.enc "benim_gizli_sifrem"
  ```
- **Deşifreleme:**
  ```cmd
  encryptor.exe -d sifreli_dosya.enc orijinal_dosya_kopyasi.txt "benim_gizli_sifrem"
  ```

## Güvenlik Notu
Bu projede kullanılan basit **XOR şifreleme**, öğrenme, temel gizleme ve eğitim amaçlıdır. Gelişmiş kriptanaliz yöntemlerine karşı dirençli değildir. Kritik veya yüksek güvenlik gerektiren verileriniz için AES (Advanced Encryption Standard) gibi endüstri standartlarındaki şifreleme algoritmalarını kullanmanız önerilir.
