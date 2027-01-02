#pragma once

#include <cstddef>
#include <vector>

struct Waypoint
{
    float x;
    float z;
};

class Character
{
public:
    Character(std::vector<Waypoint> waypoints,
        float groundY,
        float radius,
        float walkSpeed,
        float walkAnimSpeed);
    virtual ~Character() = default;

    void Update(float deltaTime);
    void Draw() const;
    void ResolveCollision(float& playerX, float& playerZ,
        float playerCamY, float playerRadius) const;

protected:
    virtual void DrawModel(float swing) const = 0;

private:
    std::vector<Waypoint> waypoints_;
    std::size_t currentWaypoint_ = 0;

    float x_ = 0.0f;
    float z_ = 0.0f;
    float groundY_ = 0.0f;
    float radius_ = 0.30f;
    float yawDeg_ = 0.0f;
    float walkSpeed_ = 1.0f;
    float walkPhase_ = 0.0f;
    float walkAnimSpeed_ = 6.0f;
};

class SpongeBob final : public Character
{
public:
    SpongeBob();

protected:
    void DrawModel(float swing) const override;
};

class Squidward final : public Character
{
public:
    Squidward();

protected:
    void DrawModel(float swing) const override;
};

class MrKrabs final : public Character
{
public:
    MrKrabs();

protected:
    void DrawModel(float swing) const override;
};

class Patrick final : public Character
{
public:
    Patrick();

protected:
    void DrawModel(float swing) const override;
};

class Plankton final : public Character
{
public:
    Plankton();

protected:
    void DrawModel(float swing) const override;
};

class CharacterManager
{
public:
    void Update(float deltaTime);
    void Draw() const;
    void ResolvePlayerCollision(float& playerX, float& playerZ,
        float playerCamY, float playerRadius) const;

private:
    SpongeBob spongeBob_;
    Squidward squidward_;
    MrKrabs mrKrabs_;
    Patrick patrick_;
    Plankton plankton_;
};