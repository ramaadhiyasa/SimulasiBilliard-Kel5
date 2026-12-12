#ifndef PHYSICS_H
#define PHYSICS_H

#include <vector>
#include "Ball.h"
#include "Table.h"

// Kejadian tumbukan untuk efek suara (F-12). Dikosongkan oleh Game tiap frame.
enum PhysicsEventType { EVENT_BALL_HIT, EVENT_RAIL_HIT };

struct PhysicsEvent {
    PhysicsEventType type;
    float strength;   // kecepatan tumbukan sepanjang normal (piksel/detik)
};

// Gerak, gesekan, tabrakan, dan pelacakan kontak fisik per pukulan.
// Semua konstanta fisika ada di class ini.
class Physics {
public:
    Physics();

    void updateMotion(std::vector<Ball>& balls, const Table& table, float dt);
    void applyFriction(Ball& b, float dt) const;
    bool checkCollision(const Ball& a, const Ball& b) const;
    bool resolveBallCollision(Ball& a, Ball& b);
    bool resolveWallCollision(Ball& b, WallSide side, const Table& t);
    bool allBallsStopped(const std::vector<Ball>& balls) const;
    void stopSlowBalls(std::vector<Ball>& balls) const;

    // Pelacakan kontak fisik untuk evaluasi aturan bola 9 di RuleManager
    void resetShotTracking();
    int getFirstBallHit() const;
    bool hasRailHitAfterContact() const;

    // Kejadian tumbukan sejak terakhir dikosongkan (untuk efek suara)
    const std::vector<PhysicsEvent>& getEvents() const;
    void clearEvents();

private:
    int computeSubSteps(const std::vector<Ball>& balls, float dt) const;
    void enforceWalls(Ball& b, const Table& table);

    float rollingFriction;   // perlambatan konstan kain meja (piksel/detik^2)
    float linearDrag;        // hambatan halus proporsional kecepatan (1/detik)
    float restitutionBall;   // koefisien pantulan antar bola (0,96)
    float restitutionWall;   // koefisien pantulan dinding/cushion (0,82)
    float wallTangentialLoss;// pengurangan kecepatan tangensial saat menyentuh cushion
    float stopSpeed;         // ambang batas kecepatan bola dianggap berhenti
    int minSubSteps;
    int maxSubSteps;
    int solverIterations;

    // State pelacakan kontak untuk satu pukulan
    int firstBallHit;
    bool railHitAfterContact;
    std::vector<PhysicsEvent> events;
};

#endif
