#ifndef SETTINGS_H
#define SETTINGS_H

// Pengaturan permainan (F-13). Dimiliki Game, diubah lewat GameMenu (layar Opsi).
struct Settings {
    int volume;        // 0 - 100 (kelipatan 10), 0 = senyap
    bool aimGuide;     // garis bantu bidik aktif / nonaktif

    Settings() : volume(70), aimGuide(true) {}
};

#endif
