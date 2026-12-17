#pragma once
#include "pch.h"
#include "Random.h"

class ScreenShake
{
public:
	static void Add(float strength, float duration)
	{
		if (strength >= s_strength * (s_timer / std::max(s_duration, 0.0001f)))
		{
			s_strength = strength;
			s_duration = duration;
			s_timer = duration;
		}
	}
	static Vec2 GetOffset(float dt)
	{
		if (s_timer <= 0.f)
			return {};
		s_timer -= dt;
		float power = s_strength * std::max(s_timer / s_duration, 0.f);
		return { Random::Range(-power, power), Random::Range(-power, power) };
	}
private:
	inline static float s_strength = 0.f;
	inline static float s_duration = 0.f;
	inline static float s_timer = 0.f;
};