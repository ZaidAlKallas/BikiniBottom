#pragma once

class Rocket
{
public:
    void Launch();
    void Draw() const;
    float ElapsedSeconds() const;

private:
    bool launched_ = false;
    unsigned long long launchStartMs_ = 0;
};
