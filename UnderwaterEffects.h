#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>

class UnderwaterEffects final
{
public:
    struct Camera
    {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
    };

    struct Color
    {
        float red = 1.0f;
        float green = 1.0f;
        float blue = 1.0f;
    };

    struct Settings
    {
        std::size_t bubbleCount = 96;
        float minimumBubbleRadius = 0.035f;
        float maximumBubbleRadius = 0.11f;
        float minimumBubbleRiseSpeed = 0.35f;
        float maximumBubbleRiseSpeed = 1.0f;
        float bubbleMovementIntensity = 0.16f;
        float bubbleDepth = 10.0f;
        float bubbleAreaRadius = 10.0f;
        float waterSurfaceY = 0.75f; // The existing player starts at y=0; adjust to the actual waterline.
        Color bubbleColor{ 0.68f, 0.88f, 1.0f };
        float bubbleOpacity = 0.16f;

        float causticsIntensity = 0.16f;
        float causticsAnimationSpeed = 0.45f;
        float causticsScale = 1.15f; // Higher values make the irregular caustic cells smaller.
        Color causticsColor{ 0.55f, 0.88f, 1.0f };

        Color waterColor{ 0.07f, 0.32f, 0.42f };
        float waterTintIntensity = 0.10f;
        Color fogColor{ 0.10f, 0.35f, 0.43f };
        float fogDensity = 0.028f;
        float fogIntensity = 0.38f;

        Color sunRayColor{ 0.78f, 0.93f, 1.0f };
        float sunDirectionX = -0.12f;
        float sunDirectionY = -1.0f;
        float sunDirectionZ = 0.08f;
        float sunRayIntensity = 0.16f;
        float sunRayWidth = 0.72f;
        float sunRayAnimationSpeed = 0.35f;
        float sunRayLength = 16.0f;
        float sunRayAreaRadius = 10.0f;
        std::size_t sunRayCount = 7;

        float distortionIntensity = 0.9f;
        int causticsGridColumns = 128;
        int causticsGridRows = 72;
        int screenGridColumns = 80;
        int screenGridRows = 45;
    };

    UnderwaterEffects();
    explicit UnderwaterEffects(const Settings& settings);
    ~UnderwaterEffects();

    UnderwaterEffects(const UnderwaterEffects&) = delete;
    UnderwaterEffects& operator=(const UnderwaterEffects&) = delete;

    bool initialize();
    void setSettings(const Settings& settings);
    const Settings& settings() const noexcept;
    bool isInitialized() const noexcept;
    const std::string& lastError() const noexcept;

    // Reusing frameId renders again without advancing the simulation a second time.
    void render(const Camera& camera, float deltaTime, std::uint64_t frameId);

    // Call while the OpenGL context that initialized this instance is current.
    void cleanup();

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};
