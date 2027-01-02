#pragma once

class Rocket
{
public:
    bool Launch();
    void Draw() const;
    float ElapsedSeconds() const;

private:
    bool launched_ = false;
    unsigned long long launchStartMs_ = 0;
};
