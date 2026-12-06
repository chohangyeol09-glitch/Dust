#include "pch.h"
#include "Wall.h"
#include "BoxCollider.h"

Wall::Wall()
{
	AddComponent<BoxCollider>();
}

/*void Wall::Render(HDC hdc)
{
	GDISelector brush(hdc, BrushType::Wall);
	Utils::DrawRect(hdc, GetPos(), GetSize());
}*/