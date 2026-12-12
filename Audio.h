#ifndef AUDIO_H
#define AUDIO_H

#include <SFML/Audio.hpp>

enum SoundId {
    SND_CUE,      // pukulan stik
    SND_BALL,     // bola menabrak bola
    SND_RAIL,     // bola memantul di dinding
    SND_POCKET,   // bola masuk lubang
    SND_CLICK,    // klik menu
    SND_COUNT
};

// Efek suara permainan (F-12). Aman dipakai tanpa berkas .wav: bila suara
// tidak ditemukan, permainan tetap berjalan tanpa suara.
class AudioManager {
public:
    AudioManager();

    int loadAll();                          // jumlah berkas yang berhasil dimuat
    void setVolume(int percent);            // 0 - 100 (volume global)
    void play(SoundId id, float gain);      // gain 0..1 (kekuatan suara)
    void update(float dt);                  // mengurangi jeda antar-suara

private:
    static const int VOICES = 16;

    sf::SoundBuffer buffers[SND_COUNT];
    bool loaded[SND_COUNT];
    float cooldown[SND_COUNT];
    sf::Sound voices[VOICES];
    int nextVoice;
};

#endif
