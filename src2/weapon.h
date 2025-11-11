#ifndef HUNT_WEAPON_H
#define HUNT_WEAPON_H

class room;

// Base weapon class
class weapon {
public:
    virtual ~weapon() = default;
    virtual void use(room *target) = 0;  // pure virtual function
};

// -------------------- Dagger --------------------
class Dagger : public weapon {
private:
    bool used = false;  // Can only be used once
public:
    void use(room *target) override;
    bool isUsed() const { return used; }
};

// -------------------- Bow --------------------
class Bow : public weapon {
private:
    static int arrows;  // Shared arrow count among all bows
public:
    Bow() = default;    // Player starts with arrows, so we don’t auto-increment
    void use(room *target) override;

    // Utility methods
    static int getArrowCount() { return arrows; }
    static void addArrows(int n = 1) { arrows += n; }
    static bool hasArrows() { return arrows > 0; }
    static void consumeArrow() { if (arrows > 0) --arrows; }
};

#endif // HUNT_WEAPON_H
