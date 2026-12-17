#pragma once
#include "Object.h"
class Scene;

class Wall : public Object
{
public:
	Wall();
	static void CreateScreenWalls(Scene* scene, float thick = 64.f);
	//void Render(HDC hdc) override;
};