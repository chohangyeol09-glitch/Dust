#include "pch.h"
#include "Wall.h"
#include "BoxCollider.h"
#include "Scene.h"

Wall::Wall()
{
	AddComponent<BoxCollider>();
}

void Wall::CreateScreenWalls(Scene* scene, float thick)
{
	const float w = (float)WINDOW_WIDTH;
	const float h = (float)WINDOW_HEIGHT;
	const float half = thick / 2.f;
	const Vec2 positions[] = {
		{ w / 2.f, -half }, { w / 2.f, h + half },
		{ -half, h / 2.f }, { w + half, h / 2.f } };
	const Vec2 sizes[] = {
		{ w + thick * 2.f, thick }, { w + thick * 2.f, thick },
		{ thick, h + thick * 2.f }, { thick, h + thick * 2.f } };

	for (int i = 0; i < 4; ++i)
	{
		Wall* wall = scene->AddObject<Wall>(Layer::Wall);
		wall->SetPos(positions[i]);
		wall->SetSize(sizes[i]);
	}
}

/*void Wall::Render(HDC hdc)
{
	GDISelector brush(hdc, BrushType::Wall);
	Utils::DrawRect(hdc, GetPos(), GetSize());
}*/