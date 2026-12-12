#ifndef RULEMANAGER_H
#define RULEMANAGER_H

#include <string>
#include "Player.h"
#include "Ball.h"

enum ShotResult {
    SHOT_CONTINUE,    // ada bola masuk secara sah tanpa foul: pemain yang sama lanjut
    SHOT_NO_POCKET,   // tidak ada bola masuk dan tidak foul: giliran lawan
    SHOT_FOUL,        // terjadi foul bola 9: giliran lawan + Ball in Hand
    SHOT_GAME_OVER    // permainan selesai (bola 9 masuk sah / 3 foul berturut-turut)
};

// Jenis pelanggaran (foul) sesuai peraturan Bola 9 (9-Ball)
enum FoulType {
    FOUL_NONE,
    FOUL_SCRATCH,             // bola putih masuk ke lubang
    FOUL_NO_HIT,              // bola putih tidak menyentuh bola bernomor mana pun
    FOUL_WRONG_BALL_FIRST,    // bola putih pertama kali menyentuh bola selain nomor terkecil
    FOUL_NO_RAIL,             // tidak ada bola masuk & tidak ada bola menyentuh dinding setelah kontak
    FOUL_THREE_CONSECUTIVE    // 3 foul berturut-turut: pemain langsung kalah
};

// Aturan Bola 9: target bola terkecil, deteksi foul, giliran, skor, dan pemenang.
class RuleManager {
public:
    RuleManager();

    void startMatch(Player* p);                 // p = array 2 Player milik Game
    void beginShot();                           // catat target bola terkecil sebelum pukulan dimulai
    void registerFirstHit(int ballNumber);      // laporkan bola bernomor pertama yang disentuh
    void registerRailHitAfterContact();         // laporkan adanya pantulan dinding setelah kontak
    void registerPocketed(const Ball& b);       // laporkan bola yang masuk lubang
    ShotResult evaluateShot();
    void nextTurn();
    void resetShotData();

    int getLowestBallNumber() const;            // nomor bola terkecil yang masih ada di meja (1..9)
    FoulType getLastFoul() const;
    std::string getFoulDescription() const;
    bool needsRespotNineBall() const;           // true jika bola 9 masuk saat foul dan harus dikembalikan
    int getConsecutiveFouls(int playerIndex) const;
    const std::string& getWinReason() const;

    const Player& getCurrentPlayer() const;
    int getCurrentIndex() const;
    bool isGameOver() const;
    const Player& getWinner() const;

private:
    Player* players;
    int currentIndex;
    int winnerIndex;
    int pocketedThisShot;
    int remainingBalls;
    bool ballOnTable[10];           // indeks 1..9 menandakan bola masih berada di meja
    int targetBallAtShotStart;      // bola target sah saat pukulan dilepaskan
    int firstHitBall;               // bola bernomor pertama yang disentuh (-1 jika tidak ada)
    bool railHitAfterContact;       // true jika ada bola menyentuh dinding setelah kontak pertama
    bool cueBallPocketed;
    bool nineBallPocketedThisShot;
    bool respotNineBall;
    FoulType lastFoul;
    int consecutiveFouls[2];
    bool gameOver;
    std::string winReason;
};

#endif
