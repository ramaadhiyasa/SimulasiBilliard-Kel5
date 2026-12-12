#ifndef UI_H
#define UI_H

#include <SFML/Graphics.hpp>
#include <string>

// Tema dan alat bantu gambar bersama untuk GameMenu dan HUD (UI v3, Minggu 14).
// Seluruh elemen digambar dengan primitif SFML; font Inter dimuat dari assets/.
namespace UI {

// ---- Font ------------------------------------------------------------
const sf::Font& regular();   // Inter Regular (cadangan: Segoe UI / Arial / DejaVu)
const sf::Font& bold();      // Inter Bold    (cadangan: Segoe UI Bold / Arial Bold)

// ---- Palet warna -----------------------------------------------------
namespace Palette {
    sf::Color bgDeep();        // latar paling gelap
    sf::Color panel();         // isi kartu / panel
    sf::Color panelHover();    // isi tombol saat disorot
    sf::Color border();        // garis tepi netral
    sf::Color gold();          // aksen utama
    sf::Color goldSoft();      // aksen emas redup
    sf::Color textMain();      // teks utama
    sf::Color textMuted();     // teks sekunder
    sf::Color good();          // hijau (aman / aktif)
    sf::Color warn();          // kuning-jingga
    sf::Color danger();        // merah (foul)
}

// ---- Bentuk dan teks -------------------------------------------------
// Persegi panjang bersudut membulat (radius r) sebagai ConvexShape.
sf::ConvexShape roundedRect(float x, float y, float w, float h, float r,
                            const sf::Color& fill);

// Teks siap pakai (font, ukuran, warna) dengan titik tengah di (cx, cy).
sf::Text textCentered(const std::string& s, bool useBold, unsigned size,
                      const sf::Color& color, float cx, float cy);
// Teks dengan sudut kiri-tengah di (x, cy), vertikal dipusatkan pada cy.
sf::Text textLeft(const std::string& s, bool useBold, unsigned size,
                  const sf::Color& color, float x, float cy);
// Teks dengan sisi kanan di x, vertikal dipusatkan pada cy.
sf::Text textRight(const std::string& s, bool useBold, unsigned size,
                   const sf::Color& color, float x, float cy);

// Warna bola 0..9 (0 = putih).
sf::Color ballColor(int number);

// Gambar bola (nomor 0..9; bola 9 bermotif pita) sebagai ikon dekoratif / indikator.
void drawBallIcon(sf::RenderTarget& t, int number, float cx, float cy, float r);

}

#endif
