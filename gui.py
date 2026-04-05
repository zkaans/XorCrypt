import tkinter as tk
from tkinter import filedialog, messagebox
import subprocess
import os

# Arka planda çalışacak C programımızın adı
ENCRYPTOR_EXE = "encryptor.exe"

def run_encryptor(mode):
    input_file = entry_input.get()
    key = entry_key.get()

    # Basit doğrulamalar (Boş alan var mı?)
    if not input_file or not key:
        messagebox.showerror("Hata", "Lütfen giriş dosyasını ve şifreyi belirtin.")
        return

    if not os.path.exists(ENCRYPTOR_EXE):
        messagebox.showerror("Hata", f"C programı '{ENCRYPTOR_EXE}' bulunamadı!\nÖnce build.bat ile derlediğinizden emin olun.")
        return

    # Çıkış dosyasını otomatik belirle
    if mode == "-e":
        # Şifrelemede sonuna .enc ekle
        output_file = input_file + ".enc"
    else: 
        # Deşifrelemede sonundaki .enc'yi kaldır
        if input_file.endswith(".enc"):
            output_file = input_file[:-4] # ".enc" kısmını at (4 karakter)
        else:
            # Eğer dosyanın uzantısı .enc değilse orijinal adın sonuna _decrypted ekle
            name, ext = os.path.splitext(input_file)
            output_file = f"{name}_decrypted{ext}"

    # subprocess modülü ile arka planda C programımızı çalıştırıyoruz
    command = [f".\\{ENCRYPTOR_EXE}", mode, input_file, output_file, key]
    
    try:
        # Programı çalıştırıp sonucunu bekle
        result = subprocess.run(command, capture_output=True, text=True, check=True)
        
        # Başarılı olursa
        islem_adi = "Şifreleme" if mode == "-e" else "Deşifreleme"
        messagebox.showinfo("Başarılı", f"{islem_adi} işlemi başarıyla tamamlandı!\n\nYeni Dosya:\n{os.path.basename(output_file)}")
        
    except subprocess.CalledProcessError as e:
        # Başarısız olursa
        messagebox.showerror("Hata", f"İşlem sırasında bir hata oluştu.\nDetay: {e.stderr}")

def browse_input():
    filename = filedialog.askopenfilename(title="İşlem Yapılacak Dosyayı Seçin")
    if filename:
        entry_input.delete(0, tk.END)
        entry_input.insert(0, filename)

# Ana Pencereyi (GUI) Oluşturma
root = tk.Tk()
root.title("Dosya Şifreleyici (Otomatik Çıkış)")
root.geometry("500x200")
root.resizable(False, False)

# Düzen (Grid Sistemi)
padding_options = {'padx': 10, 'pady': 10}

# 1. Giriş Dosyası Seçimi
tk.Label(root, text="Giriş Dosyası:").grid(row=0, column=0, sticky="w", **padding_options)
entry_input = tk.Entry(root, width=40)
entry_input.grid(row=0, column=1, **padding_options)
tk.Button(root, text="Seç", command=browse_input).grid(row=0, column=2, **padding_options)

# 2. Şifre (Anahtar) Girişi
tk.Label(root, text="Şifre (Anahtar):").grid(row=1, column=0, sticky="w", **padding_options)
entry_key = tk.Entry(root, width=40, show="*") # show="*" ile şifreyi gizle
entry_key.grid(row=1, column=1, **padding_options)

# 3. İşlem Butonları (Şifrele / Deşifrele)
button_frame = tk.Frame(root)
button_frame.grid(row=2, column=0, columnspan=3, pady=15)

btn_encrypt = tk.Button(button_frame, text="🔒 Şifrele", width=15, bg="lightgreen", command=lambda: run_encryptor("-e"))
btn_encrypt.pack(side="left", padx=10)

btn_decrypt = tk.Button(button_frame, text="🔓 Deşifrele", width=15, bg="lightblue", command=lambda: run_encryptor("-d"))
btn_decrypt.pack(side="right", padx=10)

# Uygulamayı Başlat
root.mainloop()
