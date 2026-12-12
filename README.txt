SimulasiBilliard - Minggu 14 (Kelompok 5 DPBO)

Cara build (Dev-C++, SFML 2.4.2, GCC 4.9.2 TDM):
1. Buka SimulasiBilliardMinggu14.dev.
2. Project Options > Parameters > Linker, urutan: -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system
   (sfml-audio WAJIB ditambahkan untuk F-12).
3. Compile & Run. Folder assets/ dan semua file .dll harus berada di samping .exe.

Berkas baru: Audio.h/.cpp (F-12), Settings.h (F-13), UI.h/.cpp (tema & font).
Berkas berubah: GameMenu (Opsi F-13, Cara Bermain F-14, UI v3), HUD (UI v3), Game, Physics (event suara), Cue (opsi garis bidik).

----------------------------------------------------------------
Cara menjalankan (tanpa build ulang):
1. Download repo ini (Code > Download ZIP), lalu ekstrak.
2. Jalankan SimulasiBilliardMinggu14.exe (Windows 64-bit).
   File .dll dan folder assets harus tetap berada di samping .exe.

Kontrol:
- Gerakkan mouse untuk membidik.
- Klik kiri lalu tarik mouse ke belakang untuk mengatur kekuatan, lepas untuk memukul.
- Klik kanan membatalkan pukulan, ESC untuk jeda.
