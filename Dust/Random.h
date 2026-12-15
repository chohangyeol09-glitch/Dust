#pragma once
namespace Random
{

	inline float Range(float min, float max)
	{
		return min + (max - min) * (rand() / (float)RAND_MAX);
	}

	inline int RangeInt(int min, int max)
	{
		if (max <= min)
			return min;
		return min + rand() % (max - min);
	}
	
	inline Vec2 Direction()
	{
		return Vec2::FromAngle(Range(0.f, 2.f * PI));
	}
}