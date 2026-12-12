#ifndef CUE_H
#define CUE_H

#include <SFML/Graphics.hpp>
#include <vector>
#include "Ball.h"
#include "Table.h"

// Stik dan indikator bidik bola putih:
// mouse menjadi sudut bidik; klik lalu tarik mouse ke belakang (menjauhi arah bidik)
// menentukan kekuatan, lepas klik untuk menembak.
class Cue {
public:
    Cue();

    void setTarget(Ball* b);                    // bola putih (asosiasi, tidak dimiliki)
    void aim(const sf::Vector2f& mousePos);
    void startCharging(const sf::Vector2f& mousePos);   // mulai menarik stik (sudut dikunci)
    void updatePull(const sf::Vector2f& mousePos);      // perbarui kekuatan dari jarak tarik
    sf::Vector2f shoot();                       // kecepatan awal; (0,0) jika dibatalkan
    void setVisible(bool v);
    void cancel();
    float getPowerRatio() const;
    bool isCharging() const;
    float getAngle() const;
    float getMinPowerRatio() const;             // batas kekuatan minimum (0..1) untuk power meter
    void setGuideEnabled(bool on);              // garis bantu bidik (opsi F-13)

    // Menggambar indikator arah bola putih (raycast, ghost ball, pantulan) dan stik
    void draw(sf::RenderWindow& w,
              const std::vector<Ball>& balls,
              const Table& table,
              int targetBallNumber);

private:
    void drawAimIndicator(sf::RenderWindow& w,
                          const sf::Vector2f& pos,
                          float radius,
                          const sf::Vector2f& dir,
                          const std::vector<Ball>& balls,
                          const Table& table,
                          int targetBallNumber) const;
    void drawDottedLine(sf::RenderWindow& w,
                        const sf::Vector2f& start,
                        const sf::Vector2f& end,
                        const sf::Color& color,
                        float spacing,
                        float dotRadius,
                        float minAlphaRatio) const;
    void drawArrow(sf::RenderWindow& w,
                   const sf::Vector2f& start,
                   const sf::Vector2f& dir,
                   float length,
                   const sf::Color& color) const;
    void drawStick(sf::RenderWindow& w,
                   const sf::Vector2f& pos,
                   float radius,
                   const sf::Vector2f& dir) const;

    float angle;        // radian
    float power;
    float minPower;
    float maxPower;
    float pullDistMax;      // jarak tarik mouse (piksel) untuk kekuatan maksimum
    sf::Vector2f pullAnchor;
    bool charging;
    bool visible;
    bool guideEnabled;
    Ball* target;
};

#endif
