#include "pch.h"
#include "TestBox.h"
#include "BoxCollider.h"

TestBox::TestBox()
{
	AddComponent<BoxCollider>();
}

void TestBox::Render(HDC hdc)
{
	HBRUSH oldBrush = (HBRUSH)::SelectObject(hdc, ::GetStockObject(LTGRAY_BRUSH));
	Utils::DrawRect(hdc, GetPos(), GetSize());
	::SelectObject(hdc, oldBrush);
}
