#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <gl/gl.h>
#include <gl/glu.h>

#include "UnderwaterEffects.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <vector>

namespace
{
	constexpr float Pi = 3.14159265358979323846f;
	constexpr float TwoPi = 2.0f * Pi;
	constexpr std::size_t MaximumBubbleCount = 4096;
	constexpr std::size_t MaximumRayCount = 64;
	constexpr std::size_t MaximumDepthPixels = 16u * 1024u * 1024u;

	struct Vector3
	{
		float x;
		float y;
		float z;
	};

	float Clamp(float value, float minimum, float maximum)
	{
		return std::max(minimum, std::min(value, maximum));
	}

	float FiniteOr(float value, float fallback)
	{
		return std::isfinite(value) ? value : fallback;
	}

	float ClampFinite(float value, float minimum, float maximum, float fallback)
	{
		return Clamp(FiniteOr(value, fallback), minimum, maximum);
	}

	Vector3 Add(const Vector3& left, const Vector3& right)
	{
		return { left.x + right.x, left.y + right.y, left.z + right.z };
	}

	Vector3 Subtract(const Vector3& left, const Vector3& right)
	{
		return { left.x - right.x, left.y - right.y, left.z - right.z };
	}

	Vector3 Multiply(const Vector3& value, float scale)
	{
		return { value.x * scale, value.y * scale, value.z * scale };
	}

	Vector3 Cross(const Vector3& left, const Vector3& right)
	{
		return {
			left.y * right.z - left.z * right.y,
			left.z * right.x - left.x * right.z,
			left.x * right.y - left.y * right.x
		};
	}

	float LengthSquared(const Vector3& value)
	{
		return value.x * value.x + value.y * value.y + value.z * value.z;
	}

	Vector3 Normalize(const Vector3& value, const Vector3& fallback = { 0.0f, 1.0f, 0.0f })
	{
		const float lengthSquared = LengthSquared(value);
		if (lengthSquared <= 1.0e-12f || !std::isfinite(lengthSquared))
			return fallback;

		const float inverseLength = 1.0f / std::sqrt(lengthSquared);
		return Multiply(value, inverseLength);
	}

	bool IsFinite(const UnderwaterEffects::Camera& camera)
	{
		return std::isfinite(camera.x) && std::isfinite(camera.y) && std::isfinite(camera.z);
	}

	UnderwaterEffects::Color SanitizeColor(const UnderwaterEffects::Color& color)
	{
		return {
			ClampFinite(color.red, 0.0f, 1.0f, 1.0f),
			ClampFinite(color.green, 0.0f, 1.0f, 1.0f),
			ClampFinite(color.blue, 0.0f, 1.0f, 1.0f)
		};
	}

	UnderwaterEffects::Settings SanitizeSettings(UnderwaterEffects::Settings settings)
	{
		settings.bubbleCount = std::min(settings.bubbleCount, MaximumBubbleCount);
		settings.minimumBubbleRadius = ClampFinite(settings.minimumBubbleRadius, 0.005f, 5.0f, 0.035f);
		settings.maximumBubbleRadius = ClampFinite(settings.maximumBubbleRadius, 0.005f, 5.0f, 0.11f);
		if (settings.maximumBubbleRadius < settings.minimumBubbleRadius)
			std::swap(settings.maximumBubbleRadius, settings.minimumBubbleRadius);

		settings.minimumBubbleRiseSpeed = ClampFinite(settings.minimumBubbleRiseSpeed, 0.0f, 100.0f, 0.35f);
		settings.maximumBubbleRiseSpeed = ClampFinite(settings.maximumBubbleRiseSpeed, 0.0f, 100.0f, 1.0f);
		if (settings.maximumBubbleRiseSpeed < settings.minimumBubbleRiseSpeed)
			std::swap(settings.maximumBubbleRiseSpeed, settings.minimumBubbleRiseSpeed);

		settings.bubbleMovementIntensity = ClampFinite(settings.bubbleMovementIntensity, 0.0f, 10.0f, 0.16f);
		settings.bubbleDepth = ClampFinite(settings.bubbleDepth, 0.25f, 1000.0f, 10.0f);
		settings.bubbleAreaRadius = ClampFinite(settings.bubbleAreaRadius, 0.0f, 1000.0f, 10.0f);
		settings.waterSurfaceY = FiniteOr(settings.waterSurfaceY, 0.75f);
		settings.bubbleColor = SanitizeColor(settings.bubbleColor);
		settings.bubbleOpacity = ClampFinite(settings.bubbleOpacity, 0.0f, 1.0f, 0.16f);

		settings.causticsIntensity = ClampFinite(settings.causticsIntensity, 0.0f, 1.0f, 0.16f);
		settings.causticsAnimationSpeed = ClampFinite(settings.causticsAnimationSpeed, 0.0f, 20.0f, 0.45f);
		settings.causticsScale = ClampFinite(settings.causticsScale, 0.05f, 20.0f, 1.15f);
		settings.causticsColor = SanitizeColor(settings.causticsColor);

		settings.waterColor = SanitizeColor(settings.waterColor);
		settings.waterTintIntensity = ClampFinite(settings.waterTintIntensity, 0.0f, 1.0f, 0.10f);
		settings.fogColor = SanitizeColor(settings.fogColor);
		settings.fogDensity = ClampFinite(settings.fogDensity, 0.0f, 1.0f, 0.028f);
		settings.fogIntensity = ClampFinite(settings.fogIntensity, 0.0f, 1.0f, 0.38f);

		settings.sunRayColor = SanitizeColor(settings.sunRayColor);
		settings.sunDirectionX = FiniteOr(settings.sunDirectionX, -0.12f);
		settings.sunDirectionY = FiniteOr(settings.sunDirectionY, -1.0f);
		settings.sunDirectionZ = FiniteOr(settings.sunDirectionZ, 0.08f);
		Vector3 sunDirection = Normalize({
			settings.sunDirectionX, settings.sunDirectionY, settings.sunDirectionZ
		});
		if (sunDirection.y >= -0.01f)
			sunDirection = { 0.0f, -1.0f, 0.0f };
		settings.sunDirectionX = sunDirection.x;
		settings.sunDirectionY = sunDirection.y;
		settings.sunDirectionZ = sunDirection.z;
		settings.sunRayIntensity = ClampFinite(settings.sunRayIntensity, 0.0f, 1.0f, 0.16f);
		settings.sunRayWidth = ClampFinite(settings.sunRayWidth, 0.01f, 10.0f, 0.72f);
		settings.sunRayAnimationSpeed = ClampFinite(settings.sunRayAnimationSpeed, 0.0f, 20.0f, 0.35f);
		settings.sunRayLength = ClampFinite(settings.sunRayLength, 0.1f, 1000.0f, 16.0f);
		settings.sunRayAreaRadius = ClampFinite(settings.sunRayAreaRadius, 0.0f, 1000.0f, 10.0f);
		settings.sunRayCount = std::min(settings.sunRayCount, MaximumRayCount);

		settings.distortionIntensity = ClampFinite(settings.distortionIntensity, 0.0f, 8.0f, 0.9f);
		settings.causticsGridColumns = static_cast<int>(ClampFinite(
			static_cast<float>(settings.causticsGridColumns), 8.0f, 512.0f, 128.0f));
		settings.causticsGridRows = static_cast<int>(ClampFinite(
			static_cast<float>(settings.causticsGridRows), 8.0f, 288.0f, 72.0f));
		settings.screenGridColumns = static_cast<int>(ClampFinite(
			static_cast<float>(settings.screenGridColumns), 8.0f, 256.0f, 80.0f));
		settings.screenGridRows = static_cast<int>(ClampFinite(
			static_cast<float>(settings.screenGridRows), 8.0f, 144.0f, 45.0f));
		return settings;
	}

	std::uint32_t HashCell(int x, int y, std::uint32_t seed)
	{
		std::uint32_t hash = static_cast<std::uint32_t>(x) * 0x8DA6B343u;
		hash ^= static_cast<std::uint32_t>(y) * 0xD8163841u;
		hash ^= seed + 0x9E3779B9u;
		hash ^= hash >> 16;
		hash *= 0x7FEB352Du;
		hash ^= hash >> 15;
		hash *= 0x846CA68Bu;
		hash ^= hash >> 16;
		return hash;
	}

	float HashUnit(std::uint32_t value)
	{
		return static_cast<float>(value & 0x00FFFFFFu) / 16777215.0f;
	}

	float HashUnit(int x, int y, std::uint32_t seed)
	{
		return HashUnit(HashCell(x, y, seed));
	}

	float SmoothStep(float edge0, float edge1, float value)
	{
		const float amount = Clamp((value - edge0) / (edge1 - edge0), 0.0f, 1.0f);
		return amount * amount * (3.0f - 2.0f * amount);
	}

	float ValueNoise(float x, float y, std::uint32_t seed)
	{
		const float floorX = std::floor(x);
		const float floorY = std::floor(y);
		const int cellX = static_cast<int>(floorX);
		const int cellY = static_cast<int>(floorY);
		const float fractionX = x - floorX;
		const float fractionY = y - floorY;
		const float smoothX = fractionX * fractionX * (3.0f - 2.0f * fractionX);
		const float smoothY = fractionY * fractionY * (3.0f - 2.0f * fractionY);
		const float lowerLeft = HashUnit(cellX, cellY, seed);
		const float lowerRight = HashUnit(cellX + 1, cellY, seed);
		const float upperLeft = HashUnit(cellX, cellY + 1, seed);
		const float upperRight = HashUnit(cellX + 1, cellY + 1, seed);
		const float lower = lowerLeft + (lowerRight - lowerLeft) * smoothX;
		const float upper = upperLeft + (upperRight - upperLeft) * smoothX;
		return lower + (upper - lower) * smoothY;
	}

	bool InvertMatrix(const GLdouble source[16], GLdouble inverse[16])
	{
		GLdouble augmented[4][8]{};
		for (int row = 0; row < 4; ++row)
		{
			for (int column = 0; column < 4; ++column)
				augmented[row][column] = source[column * 4 + row];
			augmented[row][row + 4] = 1.0;
		}

		for (int column = 0; column < 4; ++column)
		{
			int pivotRow = column;
			for (int row = column + 1; row < 4; ++row)
			{
				if (std::fabs(augmented[row][column]) >
					std::fabs(augmented[pivotRow][column]))
				{
					pivotRow = row;
				}
			}

			const GLdouble pivot = augmented[pivotRow][column];
			if (std::fabs(pivot) < 1.0e-12)
				return false;

			if (pivotRow != column)
			{
				for (int entry = 0; entry < 8; ++entry)
					std::swap(augmented[pivotRow][entry], augmented[column][entry]);
			}

			const GLdouble divisor = augmented[column][column];
			for (int entry = 0; entry < 8; ++entry)
				augmented[column][entry] /= divisor;

			for (int row = 0; row < 4; ++row)
			{
				if (row == column)
					continue;

				const GLdouble factor = augmented[row][column];
				for (int entry = 0; entry < 8; ++entry)
					augmented[row][entry] -= factor * augmented[column][entry];
			}
		}

		for (int row = 0; row < 4; ++row)
		{
			for (int column = 0; column < 4; ++column)
				inverse[column * 4 + row] = augmented[row][column + 4];
		}
		return true;
	}

	void MultiplyMatrices(const GLdouble left[16], const GLdouble right[16], GLdouble result[16])
	{
		for (int column = 0; column < 4; ++column)
		{
			for (int row = 0; row < 4; ++row)
			{
				result[column * 4 + row] = 0.0;
				for (int index = 0; index < 4; ++index)
					result[column * 4 + row] += left[index * 4 + row] * right[column * 4 + index];
			}
		}
	}

	bool UnprojectDepthSample(const GLdouble inverseMvp[16], int pixelX, int pixelY,
		float depth, int width, int height, Vector3& worldPosition)
	{
		// Convert window depth to normalized device coordinates, then back-project to world space.
		const GLdouble ndcX = 2.0 * (static_cast<GLdouble>(pixelX) + 0.5) / width - 1.0;
		const GLdouble ndcY = 2.0 * (static_cast<GLdouble>(pixelY) + 0.5) / height - 1.0;
		const GLdouble ndcZ = 2.0 * static_cast<GLdouble>(depth) - 1.0;

		const GLdouble worldX = inverseMvp[0] * ndcX + inverseMvp[4] * ndcY +
			inverseMvp[8] * ndcZ + inverseMvp[12];
		const GLdouble worldY = inverseMvp[1] * ndcX + inverseMvp[5] * ndcY +
			inverseMvp[9] * ndcZ + inverseMvp[13];
		const GLdouble worldZ = inverseMvp[2] * ndcX + inverseMvp[6] * ndcY +
			inverseMvp[10] * ndcZ + inverseMvp[14];
		const GLdouble worldW = inverseMvp[3] * ndcX + inverseMvp[7] * ndcY +
			inverseMvp[11] * ndcZ + inverseMvp[15];

		if (std::fabs(worldW) < 1.0e-12 || !std::isfinite(worldW))
			return false;

		worldPosition = {
			static_cast<float>(worldX / worldW),
			static_cast<float>(worldY / worldW),
			static_cast<float>(worldZ / worldW)
		};
		return std::isfinite(worldPosition.x) && std::isfinite(worldPosition.y) &&
			std::isfinite(worldPosition.z);
	}

	int NextPowerOfTwo(int value)
	{
		if (value <= 0)
			return 0;

		int result = 1;
		while (result < value && result <= std::numeric_limits<int>::max() / 2)
			result *= 2;
		return result >= value ? result : 0;
	}

	void BeginScreenPass(const GLint viewport[4], GLint& previousMatrixMode)
	{
		glGetIntegerv(GL_MATRIX_MODE, &previousMatrixMode);
		glPushAttrib(GL_ALL_ATTRIB_BITS);

		glMatrixMode(GL_PROJECTION);
		glPushMatrix();
		glLoadIdentity();
		glOrtho(0.0, viewport[2], 0.0, viewport[3], -1.0, 1.0);

		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();
		glLoadIdentity();

		glDisable(GL_DEPTH_TEST);
		glDisable(GL_LIGHTING);
		glDisable(GL_TEXTURE_2D);
		glDisable(GL_FOG);
		glDisable(GL_ALPHA_TEST);
		glDisable(GL_SCISSOR_TEST);
		glDisable(GL_STENCIL_TEST);
		glDepthMask(GL_FALSE);
		glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	}

	void EndScreenPass(GLint previousMatrixMode)
	{
		glMatrixMode(GL_MODELVIEW);
		glPopMatrix();
		glMatrixMode(GL_PROJECTION);
		glPopMatrix();
		glMatrixMode(previousMatrixMode);
		glPopAttrib();
	}
}

struct UnderwaterEffects::Impl
{
	struct Bubble
	{
		Vector3 position{};
		Vector3 velocity{};
		float radius = 0.05f;
		float phase = 0.0f;
		float turbulenceAmplitude = 0.0f;
		float turbulenceFrequency = 1.0f;
		bool initialized = false;
	};

	struct ScreenSample
	{
		float x = 0.0f;
		float y = 0.0f;
		float causticsAlpha = 0.0f;
		float tintAlpha = 0.0f;
		float fogAlpha = 0.0f;
	};

	enum class ScreenField
	{
		Caustics,
		Tint,
		Fog
	};

	explicit Impl(const Settings& initialSettings)
		: settings(SanitizeSettings(initialSettings))
	{
	}

	Settings settings;
	std::vector<Bubble> bubbles;
	std::vector<GLfloat> depthBuffer;
	std::vector<ScreenSample> screenSamples;
	std::vector<ScreenSample> causticsSamples;
	std::size_t sampleColumns = 0;
	std::size_t sampleRows = 0;
	std::size_t causticsColumns = 0;
	std::size_t causticsRows = 0;
	GLUquadric* bubbleQuadric = nullptr;
	GLuint sceneCopyTexture = 0;
	int sceneTextureWidth = 0;
	int sceneTextureHeight = 0;
	bool initialized = false;
	bool hasCamera = false;
	Camera lastCamera{};
	HGLRC ownerContext = nullptr;
	std::string errorMessage;
	float elapsedSeconds = 0.0f;
	std::uint32_t randomState = 0x9E3779B9u;
	std::uint64_t lastUpdateFrame = std::numeric_limits<std::uint64_t>::max();

	float randomUnit()
	{
		randomState ^= randomState << 13;
		randomState ^= randomState >> 17;
		randomState ^= randomState << 5;
		return static_cast<float>(randomState & 0x00FFFFFFu) / 16777215.0f;
	}

	float randomRange(float minimum, float maximum)
	{
		return minimum + (maximum - minimum) * randomUnit();
	}

	void spawnBubble(Bubble& bubble, const Camera& camera)
	{
		bubble.position = {
			camera.x + randomRange(-settings.bubbleAreaRadius, settings.bubbleAreaRadius),
			settings.waterSurfaceY - randomRange(0.35f, settings.bubbleDepth),
			camera.z + randomRange(-settings.bubbleAreaRadius, settings.bubbleAreaRadius)
		};
		bubble.velocity = {
			randomRange(-1.0f, 1.0f) * settings.bubbleMovementIntensity * 0.25f,
			randomRange(settings.minimumBubbleRiseSpeed, settings.maximumBubbleRiseSpeed),
			randomRange(-1.0f, 1.0f) * settings.bubbleMovementIntensity * 0.25f
		};
		bubble.radius = randomRange(settings.minimumBubbleRadius, settings.maximumBubbleRadius);
		bubble.phase = randomRange(0.0f, TwoPi);
		bubble.turbulenceAmplitude = settings.bubbleMovementIntensity * randomRange(0.25f, 1.0f);
		bubble.turbulenceFrequency = randomRange(0.65f, 1.8f);
		bubble.initialized = true;
	}

	void advance(const Camera& camera, float deltaTime)
	{
		elapsedSeconds += deltaTime;
		lastCamera = camera;
		hasCamera = true;

		if (bubbles.size() != settings.bubbleCount)
			bubbles.resize(settings.bubbleCount);

		const float maximumHorizontalDistance = std::max(settings.bubbleAreaRadius * 2.0f, 0.5f);
		const float maximumHorizontalDistanceSquared = maximumHorizontalDistance * maximumHorizontalDistance;
		for (Bubble& bubble : bubbles)
		{
			if (!bubble.initialized)
			{
				spawnBubble(bubble, camera);
				continue;
			}

			bubble.phase = std::fmod(bubble.phase + bubble.turbulenceFrequency * deltaTime, TwoPi);
			bubble.position.x += (bubble.velocity.x +
				std::sinf(bubble.phase) * bubble.turbulenceAmplitude) * deltaTime;
			bubble.position.y += bubble.velocity.y * deltaTime;
			bubble.position.z += (bubble.velocity.z +
				std::cosf(bubble.phase * 0.83f) * bubble.turbulenceAmplitude) * deltaTime;

			const float offsetX = bubble.position.x - camera.x;
			const float offsetZ = bubble.position.z - camera.z;
			if (bubble.position.y + bubble.radius >= settings.waterSurfaceY ||
				offsetX * offsetX + offsetZ * offsetZ > maximumHorizontalDistanceSquared)
			{
				spawnBubble(bubble, camera);
			}
		}
	}

	Vector3 sunDirection() const
	{
		return Normalize({
			settings.sunDirectionX, settings.sunDirectionY, settings.sunDirectionZ
		}, { 0.0f, -1.0f, 0.0f });
	}

	float causticsAt(const Vector3& worldPosition, const Vector3& lightDirection) const
	{
		const float distanceToSurface = settings.waterSurfaceY - worldPosition.y;
		if (distanceToSurface < 0.0f)
			return 0.0f;

		// Project the surface point back along the light vector so a pattern remains world-locked.
		const float surfaceProjection = distanceToSurface / lightDirection.y;
		const float projectedX = worldPosition.x + lightDirection.x * surfaceProjection;
		const float projectedZ = worldPosition.z + lightDirection.z * surfaceProjection;
		const float phaseTime = elapsedSeconds * settings.causticsAnimationSpeed;
		const float cellScale = settings.causticsScale * 0.20f;
		float patternX = projectedX * cellScale + phaseTime * 0.025f;
		float patternZ = projectedZ * cellScale - phaseTime * 0.018f;
		const float warpX = ValueNoise(patternX * 0.72f + phaseTime * 0.01f,
			patternZ * 0.72f - phaseTime * 0.008f, 0xA341316Cu);
		const float warpZ = ValueNoise(patternX * 0.72f + 7.3f - phaseTime * 0.008f,
			patternZ * 0.72f + 3.1f + phaseTime * 0.01f, 0xC8013EA4u);
		patternX += (warpX - 0.5f) * 0.38f;
		patternZ += (warpZ - 0.5f) * 0.38f;

		const int cellX = static_cast<int>(std::floor(patternX));
		const int cellZ = static_cast<int>(std::floor(patternZ));
		float nearestDistanceSquared = std::numeric_limits<float>::max();
		float secondDistanceSquared = std::numeric_limits<float>::max();
		int nearestX = 0;
		int nearestZ = 0;
		int secondX = 0;
		int secondZ = 0;
		for (int offsetZ = -1; offsetZ <= 1; ++offsetZ)
		{
			for (int offsetX = -1; offsetX <= 1; ++offsetX)
			{
				const int siteX = cellX + offsetX;
				const int siteZ = cellZ + offsetZ;
				const float featureX = static_cast<float>(siteX) + 0.5f +
					(HashUnit(siteX, siteZ, 0xB5297A4Du) - 0.5f) * 0.76f;
				const float featureZ = static_cast<float>(siteZ) + 0.5f +
					(HashUnit(siteX, siteZ, 0x68E31DA4u) - 0.5f) * 0.76f;
				const float dx = patternX - featureX;
				const float dz = patternZ - featureZ;
				const float distanceSquared = dx * dx + dz * dz;

				if (distanceSquared < nearestDistanceSquared)
				{
					secondDistanceSquared = nearestDistanceSquared;
					secondX = nearestX;
					secondZ = nearestZ;
					nearestDistanceSquared = distanceSquared;
					nearestX = siteX;
					nearestZ = siteZ;
				}
				else if (distanceSquared < secondDistanceSquared)
				{
					secondDistanceSquared = distanceSquared;
					secondX = siteX;
					secondZ = siteZ;
				}
			}
		}

		// The gap between the closest two jittered sites describes irregular cell edges.
		const float edgeDistance = std::sqrt(secondDistanceSquared) -
			std::sqrt(nearestDistanceSquared);
		const std::uint32_t firstSiteHash = HashCell(nearestX, nearestZ, 0x1B56C4E9u);
		const std::uint32_t secondSiteHash = HashCell(secondX, secondZ, 0x1B56C4E9u);
		const std::uint32_t lowHash = std::min(firstSiteHash, secondSiteHash);
		const std::uint32_t highHash = std::max(firstSiteHash, secondSiteHash);
		const std::uint32_t pairHash = lowHash ^ ((highHash << 13) | (highHash >> 19));
		const float edgeRandom = HashUnit(pairHash);
		const float widthNoise = ValueNoise(patternX * 1.6f + phaseTime * 0.012f,
			patternZ * 1.6f - phaseTime * 0.009f, 0x02E5BE93u);
		const float width = (0.025f + 0.105f * widthNoise) *
			(0.65f + 0.75f * edgeRandom);
		const float edge = 1.0f - SmoothStep(width * 0.4f,
			width * (1.45f + widthNoise), edgeDistance);
		const float glow = 0.18f * (1.0f - SmoothStep(width * 1.5f,
			width * 3.2f, edgeDistance));
		const float localBrightness = 0.52f + 0.48f * ValueNoise(
			patternX * 2.1f + phaseTime * 0.016f,
			patternZ * 2.1f - phaseTime * 0.013f, 0x967A889Bu);
		const float brightness = (0.42f + 0.58f * edgeRandom) * localBrightness;
		const float depthFade = std::exp(-distanceToSurface * 0.035f);
		return Clamp((edge + glow) * brightness * depthFade, 0.0f, 1.0f);
	}

	void buildSampleGrid(const Camera& camera, const GLdouble inverseMvp[16],
		int width, int height, bool causticsGrid)
	{
		std::vector<ScreenSample>& samples = causticsGrid ? causticsSamples : screenSamples;
		std::size_t& columns = causticsGrid ? causticsColumns : sampleColumns;
		std::size_t& rows = causticsGrid ? causticsRows : sampleRows;
		const int requestedColumns = causticsGrid
			? settings.causticsGridColumns
			: settings.screenGridColumns;
		const int requestedRows = causticsGrid
			? settings.causticsGridRows
			: settings.screenGridRows;
		columns = static_cast<std::size_t>(std::min(width, requestedColumns));
		rows = static_cast<std::size_t>(std::min(height, requestedRows));
		samples.resize((columns + 1) * (rows + 1));

		const std::size_t pixelWidth = static_cast<std::size_t>(width);
		const Vector3 lightDirection = causticsGrid ? sunDirection() : Vector3{};
		for (std::size_t row = 0; row <= rows; ++row)
		{
			const float screenY = static_cast<float>(row) * height / static_cast<float>(rows);
			const int pixelY = std::min(height - 1, static_cast<int>(screenY));
			for (std::size_t column = 0; column <= columns; ++column)
			{
				const float screenX = static_cast<float>(column) * width / static_cast<float>(columns);
				const int pixelX = std::min(width - 1, static_cast<int>(screenX));
				ScreenSample& sample = samples[row * (columns + 1) + column];
				sample.x = screenX;
				sample.y = screenY;
				sample.causticsAlpha = 0.0f;
				sample.tintAlpha = 0.0f;
				sample.fogAlpha = 0.0f;

				const float depth = depthBuffer[static_cast<std::size_t>(pixelY) * pixelWidth +
					static_cast<std::size_t>(pixelX)];
				if (!std::isfinite(depth) || depth >= 0.999999f)
					continue;

				Vector3 worldPosition{};
				if (!UnprojectDepthSample(inverseMvp, pixelX, pixelY, depth,
					width, height, worldPosition) || worldPosition.y > settings.waterSurfaceY)
				{
					continue;
				}

				if (causticsGrid)
				{
					sample.causticsAlpha = settings.causticsIntensity *
						causticsAt(worldPosition, lightDirection);
					continue;
				}

				const float distanceToCamera = std::sqrt(
					(worldPosition.x - camera.x) * (worldPosition.x - camera.x) +
					(worldPosition.y - camera.y) * (worldPosition.y - camera.y) +
					(worldPosition.z - camera.z) * (worldPosition.z - camera.z));
				sample.tintAlpha = settings.waterTintIntensity;
				// Beer-Lambert transmittance gives distance-based visibility without shaders.
				sample.fogAlpha = settings.fogIntensity *
					(1.0f - std::exp(-settings.fogDensity * distanceToCamera));
			}
		}
	}

	bool buildScreenSamples(const Camera& camera, const GLint viewport[4])
	{
		const int width = viewport[2];
		const int height = viewport[3];
		if (width <= 0 || height <= 0 || viewport[0] < 0 || viewport[1] < 0)
			return false;

		const std::size_t pixelWidth = static_cast<std::size_t>(width);
		const std::size_t pixelHeight = static_cast<std::size_t>(height);
		if (pixelWidth > MaximumDepthPixels / pixelHeight)
			return false;
		depthBuffer.resize(pixelWidth * pixelHeight);

		GLdouble projection[16];
		GLdouble modelView[16];
		GLdouble mvp[16];
		GLdouble inverseMvp[16];
		glGetDoublev(GL_PROJECTION_MATRIX, projection);
		glGetDoublev(GL_MODELVIEW_MATRIX, modelView);
		MultiplyMatrices(projection, modelView, mvp);
		if (!InvertMatrix(mvp, inverseMvp))
			return false;

		// Fog and caustics are depth-aware post effects because this API runs after the scene.
		GLint previousReadBuffer = GL_BACK;
		glGetIntegerv(GL_READ_BUFFER, &previousReadBuffer);
		glReadBuffer(GL_BACK);
		glReadPixels(viewport[0], viewport[1], width, height,
			GL_DEPTH_COMPONENT, GL_FLOAT, depthBuffer.data());
		glReadBuffer(static_cast<GLenum>(previousReadBuffer));

		if (settings.causticsIntensity > 0.0f)
		{
			buildSampleGrid(camera, inverseMvp, width, height, true);
		}
		if (settings.waterTintIntensity > 0.0f ||
			(settings.fogDensity > 0.0f && settings.fogIntensity > 0.0f))
		{
			buildSampleGrid(camera, inverseMvp, width, height, false);
		}
		return true;
	}

	float alphaFor(const ScreenSample& sample, ScreenField field) const
	{
		switch (field)
		{
		case ScreenField::Caustics: return sample.causticsAlpha;
		case ScreenField::Tint: return sample.tintAlpha;
		case ScreenField::Fog: return sample.fogAlpha;
		}
		return 0.0f;
	}

	void drawGridOverlay(const GLint viewport[4], const Color& color,
		ScreenField field, GLenum destinationBlendFactor)
	{
		const bool causticsField = field == ScreenField::Caustics;
		const std::vector<ScreenSample>& samples = causticsField ? causticsSamples : screenSamples;
		const std::size_t columns = causticsField ? causticsColumns : sampleColumns;
		const std::size_t rows = causticsField ? causticsRows : sampleRows;
		if (samples.empty() || columns == 0 || rows == 0)
			return;

		GLint previousMatrixMode = GL_MODELVIEW;
		BeginScreenPass(viewport, previousMatrixMode);
		glDisable(GL_TEXTURE_2D);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, destinationBlendFactor);
		glShadeModel(GL_SMOOTH);

		for (std::size_t row = 0; row < rows; ++row)
		{
			glBegin(GL_QUAD_STRIP);
			for (std::size_t column = 0; column <= columns; ++column)
			{
				const ScreenSample& lower = samples[row * (columns + 1) + column];
				const ScreenSample& upper = samples[(row + 1) * (columns + 1) + column];
				glColor4f(color.red, color.green, color.blue, alphaFor(lower, field));
				glVertex2f(lower.x, lower.y);
				glColor4f(color.red, color.green, color.blue, alphaFor(upper, field));
				glVertex2f(upper.x, upper.y);
			}
			glEnd();
		}

		EndScreenPass(previousMatrixMode);
	}

	void drawWorldCaustics(const GLint viewport[4])
	{
		if (settings.causticsIntensity > 0.0f)
		{
			drawGridOverlay(viewport, settings.causticsColor,
				ScreenField::Caustics, GL_ONE);
		}
	}

	void drawAtmosphere(const GLint viewport[4])
	{
		if (settings.waterTintIntensity > 0.0f)
		{
			drawGridOverlay(viewport, settings.waterColor,
				ScreenField::Tint, GL_ONE_MINUS_SRC_ALPHA);
		}
		if (settings.fogIntensity > 0.0f && settings.fogDensity > 0.0f)
		{
			drawGridOverlay(viewport, settings.fogColor,
				ScreenField::Fog, GL_ONE_MINUS_SRC_ALPHA);
		}
	}

	void drawRaySheet(const Vector3& start, const Vector3& direction, const Vector3& side,
		float baseWidth, float length, float intensity, float phase)
	{
		// Alpha-graded intersecting sheets approximate a soft beam volume in the fixed pipeline.
		constexpr float offsets[] = { -1.0f, -0.68f, -0.34f, 0.0f, 0.34f, 0.68f, 1.0f };
		constexpr float profile[] = { 0.0f, 0.10f, 0.34f, 0.55f, 0.34f, 0.10f, 0.0f };

		glBegin(GL_QUAD_STRIP);
		for (std::size_t strip = 0; strip < sizeof(offsets) / sizeof(offsets[0]); ++strip)
		{
			for (int end = 0; end < 2; ++end)
			{
				const float distanceFraction = static_cast<float>(end);
				const Vector3 center = Add(start, Multiply(direction, length * distanceFraction));
				const float animatedWidth = baseWidth * (0.82f + 0.55f * distanceFraction) *
					(1.0f + 0.10f * std::sinf(elapsedSeconds * settings.sunRayAnimationSpeed + phase));
				const float longitudinalFade = 0.52f + 0.48f *
					std::sinf((0.12f + distanceFraction * 0.78f) * Pi);
				const float flicker = 0.84f + 0.16f * std::sinf(
					elapsedSeconds * settings.sunRayAnimationSpeed * 1.7f + phase + distanceFraction * 2.0f);
				const Vector3 vertex = Add(center, Multiply(side, offsets[strip] * animatedWidth));
				const float alpha = Clamp(intensity * profile[strip] * longitudinalFade * flicker,
					0.0f, 1.0f);
				glColor4f(settings.sunRayColor.red, settings.sunRayColor.green,
					settings.sunRayColor.blue, alpha);
				glVertex3f(vertex.x, vertex.y, vertex.z);
			}
		}
		glEnd();
	}

	void drawSunRays(const Camera& camera)
	{
		if (settings.sunRayCount == 0 || settings.sunRayIntensity <= 0.0f)
			return;

		GLint previousMatrixMode = GL_MODELVIEW;
		glGetIntegerv(GL_MATRIX_MODE, &previousMatrixMode);
		glPushAttrib(GL_ALL_ATTRIB_BITS);
		glMatrixMode(GL_MODELVIEW);
		glDisable(GL_TEXTURE_2D);
		glDisable(GL_LIGHTING);
		glDisable(GL_FOG);
		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LEQUAL);
		glDepthMask(GL_FALSE);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE);
		glDisable(GL_CULL_FACE);
		glShadeModel(GL_SMOOTH);

		GLfloat modelView[16];
		glGetFloatv(GL_MODELVIEW_MATRIX, modelView);
		const Vector3 cameraForward = Normalize({ -modelView[2], -modelView[6], -modelView[10] },
			{ 0.0f, 0.0f, -1.0f });
		const Vector3 direction = sunDirection();
		Vector3 side = Normalize(Cross(direction, cameraForward), { 1.0f, 0.0f, 0.0f });
		if (std::fabs(LengthSquared(Cross(direction, cameraForward))) < 1.0e-5f)
			side = Normalize(Cross(direction, { 0.0f, 0.0f, 1.0f }), { 1.0f, 0.0f, 0.0f });
		const Vector3 secondSide = Normalize(Cross(direction, side), { 0.0f, 0.0f, 1.0f });

		constexpr float GoldenAngle = 2.39996323f;
		for (std::size_t index = 0; index < settings.sunRayCount; ++index)
		{
			const float fraction = (static_cast<float>(index) + 0.5f) /
				static_cast<float>(settings.sunRayCount);
			const float radialDistance = settings.sunRayAreaRadius * std::sqrt(fraction);
			const float angle = static_cast<float>(index) * GoldenAngle +
				elapsedSeconds * settings.sunRayAnimationSpeed * 0.12f;
			const Vector3 origin{
				camera.x + std::cos(angle) * radialDistance +
					0.14f * std::sinf(elapsedSeconds * settings.sunRayAnimationSpeed + angle),
				settings.waterSurfaceY,
				camera.z + std::sinf(angle) * radialDistance +
					0.14f * std::cosf(elapsedSeconds * settings.sunRayAnimationSpeed + angle)
			};
			const float individualWidth = settings.sunRayWidth *
				(0.78f + 0.35f * std::sinf(static_cast<float>(index) * 1.73f));
			const float individualIntensity = settings.sunRayIntensity * 0.55f;
			const float phase = static_cast<float>(index) * 1.37f;

			drawRaySheet(origin, direction, side, individualWidth,
				settings.sunRayLength, individualIntensity, phase);
			drawRaySheet(origin, direction, secondSide, individualWidth * 0.8f,
				settings.sunRayLength, individualIntensity * 0.48f, phase + 0.7f);
		}

		glMatrixMode(previousMatrixMode);
		glPopAttrib();
	}

	void drawBubbleHighlight(const Bubble& bubble, const Vector3& right,
		const Vector3& up, const Vector3& towardCamera)
	{
		const Vector3 center = Add(
			Add(bubble.position, Multiply(towardCamera, bubble.radius * 0.82f)),
			Add(Multiply(right, -bubble.radius * 0.24f), Multiply(up, bubble.radius * 0.30f)));
		const float highlightRadius = bubble.radius * 0.16f;

		glDisable(GL_CULL_FACE);
		glColor4f(1.0f, 1.0f, 1.0f, Clamp(settings.bubbleOpacity * 1.7f, 0.0f, 0.6f));
		glBegin(GL_TRIANGLE_FAN);
		glVertex3f(center.x, center.y, center.z);
		for (int slice = 0; slice <= 12; ++slice)
		{
			const float angle = TwoPi * static_cast<float>(slice) / 12.0f;
			const Vector3 point = Add(center, Add(
				Multiply(right, std::cos(angle) * highlightRadius),
				Multiply(up, std::sin(angle) * highlightRadius * 1.45f)));
			glVertex3f(point.x, point.y, point.z);
		}
		glEnd();
		glEnable(GL_CULL_FACE);
	}

	void drawBubbles(const Camera& camera)
	{
		if (bubbles.empty() || bubbleQuadric == nullptr || settings.bubbleOpacity <= 0.0f)
			return;

		std::sort(bubbles.begin(), bubbles.end(), [&camera](const Bubble& left, const Bubble& right)
		{
			const float leftX = left.position.x - camera.x;
			const float leftY = left.position.y - camera.y;
			const float leftZ = left.position.z - camera.z;
			const float rightX = right.position.x - camera.x;
			const float rightY = right.position.y - camera.y;
			const float rightZ = right.position.z - camera.z;
			return leftX * leftX + leftY * leftY + leftZ * leftZ >
				rightX * rightX + rightY * rightY + rightZ * rightZ;
		});

		GLint previousMatrixMode = GL_MODELVIEW;
		glGetIntegerv(GL_MATRIX_MODE, &previousMatrixMode);
		glPushAttrib(GL_ALL_ATTRIB_BITS);
		glMatrixMode(GL_MODELVIEW);
		glDisable(GL_TEXTURE_2D);
		glDisable(GL_LIGHTING);
		glDisable(GL_FOG);
		glEnable(GL_DEPTH_TEST);
		glDepthFunc(GL_LEQUAL);
		glDepthMask(GL_FALSE);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glEnable(GL_CULL_FACE);
		glCullFace(GL_BACK);
		glFrontFace(GL_CCW);

		GLfloat modelView[16];
		glGetFloatv(GL_MODELVIEW_MATRIX, modelView);
		const Vector3 right = Normalize({ modelView[0], modelView[4], modelView[8] },
			{ 1.0f, 0.0f, 0.0f });
		const Vector3 up = Normalize({ modelView[1], modelView[5], modelView[9] },
			{ 0.0f, 1.0f, 0.0f });
		const Vector3 towardCamera = Normalize({ modelView[2], modelView[6], modelView[10] },
			{ 0.0f, 0.0f, 1.0f });

		for (const Bubble& bubble : bubbles)
		{
			glPushMatrix();
			glTranslatef(bubble.position.x, bubble.position.y, bubble.position.z);
			glColor4f(settings.bubbleColor.red, settings.bubbleColor.green,
				settings.bubbleColor.blue, settings.bubbleOpacity);
			gluSphere(bubbleQuadric, bubble.radius, 12, 8);
			glPopMatrix();
			drawBubbleHighlight(bubble, right, up, towardCamera);
		}

		glMatrixMode(previousMatrixMode);
		glPopAttrib();
	}

	bool ensureSceneTexture(int width, int height)
	{
		if (sceneCopyTexture == 0)
			glGenTextures(1, &sceneCopyTexture);
		if (sceneCopyTexture == 0)
			return false;

		const int requiredWidth = NextPowerOfTwo(width);
		const int requiredHeight = NextPowerOfTwo(height);
		GLint maximumTextureSize = 0;
		glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maximumTextureSize);
		if (requiredWidth <= 0 || requiredHeight <= 0 ||
			requiredWidth > maximumTextureSize || requiredHeight > maximumTextureSize)
		{
			errorMessage = "The viewport exceeds the supported Legacy OpenGL texture size; distortion was skipped.";
			return false;
		}

		if (sceneTextureWidth != requiredWidth || sceneTextureHeight != requiredHeight)
		{
			GLint previousTexture = 0;
			glGetIntegerv(GL_TEXTURE_BINDING_2D, &previousTexture);
			glBindTexture(GL_TEXTURE_2D, sceneCopyTexture);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, requiredWidth, requiredHeight,
				0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
			glBindTexture(GL_TEXTURE_2D, static_cast<GLuint>(previousTexture));
			sceneTextureWidth = requiredWidth;
			sceneTextureHeight = requiredHeight;
		}
		return true;
	}

	void drawDistortion(const GLint viewport[4])
	{
		const int width = viewport[2];
		const int height = viewport[3];
		if (settings.distortionIntensity <= 0.0f || width <= 0 || height <= 0 ||
			viewport[0] < 0 || viewport[1] < 0)
		{
			return;
		}

		GLint previousMatrixMode = GL_MODELVIEW;
		GLint previousReadBuffer = GL_BACK;
		glGetIntegerv(GL_MATRIX_MODE, &previousMatrixMode);
		glGetIntegerv(GL_READ_BUFFER, &previousReadBuffer);
		glPushAttrib(GL_ALL_ATTRIB_BITS);

		if (!ensureSceneTexture(width, height))
		{
			glPopAttrib();
			return;
		}

		GLint previousTexture = 0;
		glGetIntegerv(GL_TEXTURE_BINDING_2D, &previousTexture);
		glBindTexture(GL_TEXTURE_2D, sceneCopyTexture);
		glReadBuffer(GL_BACK);
		// Copy the completed back buffer, then redraw it using CPU-warped texture coordinates.
		glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0,
			viewport[0], viewport[1], width, height);
		glReadBuffer(static_cast<GLenum>(previousReadBuffer));

		glMatrixMode(GL_MODELVIEW);
		glPushMatrix();
		glLoadIdentity();
		glMatrixMode(GL_PROJECTION);
		glPushMatrix();
		glLoadIdentity();
		glOrtho(0.0, width, 0.0, height, -1.0, 1.0);
		glMatrixMode(GL_TEXTURE);
		glPushMatrix();
		glLoadIdentity();
		glMatrixMode(GL_MODELVIEW);

		glDisable(GL_DEPTH_TEST);
		glDisable(GL_LIGHTING);
		glDisable(GL_FOG);
		glDisable(GL_BLEND);
		glDisable(GL_ALPHA_TEST);
		glDisable(GL_SCISSOR_TEST);
		glDisable(GL_STENCIL_TEST);
		glDisable(GL_COLOR_LOGIC_OP);
		glEnable(GL_TEXTURE_2D);
		glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
		glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
		glDepthMask(GL_FALSE);
		glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

		const float minimumU = 0.5f / static_cast<float>(sceneTextureWidth);
		const float minimumV = 0.5f / static_cast<float>(sceneTextureHeight);
		const float maximumU = (static_cast<float>(width) - 0.5f) /
			static_cast<float>(sceneTextureWidth);
		const float maximumV = (static_cast<float>(height) - 0.5f) /
			static_cast<float>(sceneTextureHeight);
		constexpr int GridColumns = 40;
		constexpr int GridRows = 24;

		for (int row = 0; row < GridRows; ++row)
		{
			glBegin(GL_QUAD_STRIP);
			for (int column = 0; column <= GridColumns; ++column)
			{
				for (int rowOffset = 0; rowOffset <= 1; ++rowOffset)
				{
					const float x = static_cast<float>(column) * width / GridColumns;
					const float y = static_cast<float>(row + rowOffset) * height / GridRows;
					const float normalizedX = x / static_cast<float>(width);
					const float normalizedY = y / static_cast<float>(height);
					const float baseU = minimumU + normalizedX * (maximumU - minimumU);
					const float baseV = minimumV + normalizedY * (maximumV - minimumV);
					const float waveU = std::sinf(y * 0.035f + elapsedSeconds * 1.15f) +
						0.45f * std::cosf((x + y) * 0.021f - elapsedSeconds * 0.72f);
					const float waveV = std::cosf(x * 0.031f - elapsedSeconds * 0.91f) +
						0.45f * std::sinf((y - x) * 0.017f + elapsedSeconds * 0.63f);
					const float u = Clamp(baseU + waveU * settings.distortionIntensity /
						static_cast<float>(sceneTextureWidth), minimumU, maximumU);
					const float v = Clamp(baseV + waveV * settings.distortionIntensity /
						static_cast<float>(sceneTextureHeight), minimumV, maximumV);
					glTexCoord2f(u, v);
					glVertex2f(x, y);
				}
			}
			glEnd();
		}

		glMatrixMode(GL_TEXTURE);
		glPopMatrix();
		glMatrixMode(GL_MODELVIEW);
		glPopMatrix();
		glMatrixMode(GL_PROJECTION);
		glPopMatrix();
		glMatrixMode(previousMatrixMode);
		glBindTexture(GL_TEXTURE_2D, static_cast<GLuint>(previousTexture));
		glPopAttrib();
	}
};

UnderwaterEffects::UnderwaterEffects()
	: UnderwaterEffects(Settings{})
{
}

UnderwaterEffects::UnderwaterEffects(const Settings& settings)
	: impl_(std::make_unique<Impl>(settings))
{
}

UnderwaterEffects::~UnderwaterEffects()
{
	cleanup();
}

bool UnderwaterEffects::initialize()
{
	if (!impl_)
		return false;
	if (impl_->initialized)
		return true;

	const HGLRC currentContext = wglGetCurrentContext();
	if (currentContext == nullptr)
	{
		impl_->errorMessage = "UnderwaterEffects::initialize requires a current OpenGL context.";
		return false;
	}

	impl_->bubbleQuadric = gluNewQuadric();
	if (impl_->bubbleQuadric == nullptr)
	{
		impl_->errorMessage = "GLU could not allocate the bubble sphere quadric.";
		return false;
	}
	gluQuadricDrawStyle(impl_->bubbleQuadric, GLU_FILL);
	gluQuadricNormals(impl_->bubbleQuadric, GLU_SMOOTH);
	gluQuadricOrientation(impl_->bubbleQuadric, GLU_OUTSIDE);
	gluQuadricTexture(impl_->bubbleQuadric, GL_FALSE);

	impl_->bubbles.resize(impl_->settings.bubbleCount);
	impl_->ownerContext = currentContext;
	impl_->lastUpdateFrame = std::numeric_limits<std::uint64_t>::max();
	impl_->initialized = true;
	impl_->errorMessage.clear();
	return true;
}

void UnderwaterEffects::setSettings(const Settings& settings)
{
	if (!impl_)
		return;

	impl_->settings = SanitizeSettings(settings);
	if (impl_->initialized && impl_->bubbles.size() != impl_->settings.bubbleCount)
	{
		const std::size_t oldCount = impl_->bubbles.size();
		impl_->bubbles.resize(impl_->settings.bubbleCount);
		if (impl_->hasCamera && impl_->bubbles.size() > oldCount)
		{
			for (std::size_t index = oldCount; index < impl_->bubbles.size(); ++index)
				impl_->spawnBubble(impl_->bubbles[index], impl_->lastCamera);
		}
	}

	for (Impl::Bubble& bubble : impl_->bubbles)
	{
		if (!bubble.initialized)
			continue;
		bubble.radius = Clamp(bubble.radius, impl_->settings.minimumBubbleRadius,
			impl_->settings.maximumBubbleRadius);
		bubble.velocity.y = Clamp(bubble.velocity.y, impl_->settings.minimumBubbleRiseSpeed,
			impl_->settings.maximumBubbleRiseSpeed);
	}
}

const UnderwaterEffects::Settings& UnderwaterEffects::settings() const noexcept
{
	return impl_->settings;
}

bool UnderwaterEffects::isInitialized() const noexcept
{
	return impl_ && impl_->initialized;
}

const std::string& UnderwaterEffects::lastError() const noexcept
{
	return impl_->errorMessage;
}

void UnderwaterEffects::render(const Camera& camera, float deltaTime, std::uint64_t frameId)
{
	if (!impl_ || !impl_->initialized)
		return;
	if (wglGetCurrentContext() != impl_->ownerContext)
	{
		impl_->errorMessage = "UnderwaterEffects::render must use the OpenGL context that initialized it.";
		return;
	}
	if (!IsFinite(camera))
	{
		impl_->errorMessage = "UnderwaterEffects::render received a non-finite camera position.";
		return;
	}

	if (frameId != impl_->lastUpdateFrame)
	{
		const float safeDeltaTime = ClampFinite(deltaTime, 0.0f, 0.1f, 0.0f);
		impl_->advance(camera, safeDeltaTime);
		impl_->lastUpdateFrame = frameId;
	}

	if (camera.y >= impl_->settings.waterSurfaceY)
		return;

	GLint viewport[4]{};
	glGetIntegerv(GL_VIEWPORT, viewport);
	if (viewport[2] <= 0 || viewport[3] <= 0)
		return;

	const bool needsDepthSamples = impl_->settings.causticsIntensity > 0.0f ||
		impl_->settings.waterTintIntensity > 0.0f ||
		(impl_->settings.fogDensity > 0.0f && impl_->settings.fogIntensity > 0.0f);
	if (needsDepthSamples && impl_->buildScreenSamples(camera, viewport))
	{
		impl_->drawWorldCaustics(viewport);
		impl_->drawAtmosphere(viewport);
	}

	impl_->drawSunRays(camera);
	impl_->drawBubbles(camera);
	impl_->drawDistortion(viewport);
}

void UnderwaterEffects::cleanup()
{
	if (!impl_)
		return;

	if (impl_->sceneCopyTexture != 0 && impl_->ownerContext != nullptr &&
		wglGetCurrentContext() == impl_->ownerContext)
	{
		GLint previousTexture = 0;
		glGetIntegerv(GL_TEXTURE_BINDING_2D, &previousTexture);
		glDeleteTextures(1, &impl_->sceneCopyTexture);
		if (static_cast<GLuint>(previousTexture) != impl_->sceneCopyTexture)
			glBindTexture(GL_TEXTURE_2D, static_cast<GLuint>(previousTexture));
	}
	if (impl_->bubbleQuadric != nullptr)
	{
		gluDeleteQuadric(impl_->bubbleQuadric);
		impl_->bubbleQuadric = nullptr;
	}

	impl_->sceneCopyTexture = 0;
	impl_->sceneTextureWidth = 0;
	impl_->sceneTextureHeight = 0;
	impl_->ownerContext = nullptr;
	impl_->initialized = false;
	impl_->hasCamera = false;
	impl_->lastUpdateFrame = std::numeric_limits<std::uint64_t>::max();
	impl_->bubbles.clear();
	impl_->depthBuffer.clear();
	impl_->screenSamples.clear();
	impl_->causticsSamples.clear();
	impl_->sampleColumns = 0;
	impl_->sampleRows = 0;
	impl_->causticsColumns = 0;
	impl_->causticsRows = 0;
}
