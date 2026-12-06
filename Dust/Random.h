#pragma once
namespace Random
{

	inline float Range(float min, float max)
	{
		return min + (max - min) * (rand() / (float)RAND_MAX);
	}
	
	inline Vec2 Direction()
	{
		return Vec2::FromAngle(Range(0.f, 2.f * PI));
	}
}