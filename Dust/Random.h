#pragma once
namespace Random
{
	inline std::mt19937& Engine()
	{
		static std::mt19937 engine{ std::random_device{}() };
		return engine;
	}
	inline float Range(float min, float max)
	{
		std::uniform_real_distribution<float> dist(min, max);
		return dist(Engine());
	}
	inline Vec2 Direction()
	{
		return Vec2::FromAngle(Range(0.f, 2.f * PI));
	}
}