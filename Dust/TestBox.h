#pragma once
#include "Object.h"

//테스트용 네모(벽)
class TestBox : 
	public Object
{
public:
	TestBox();
	void Render(HDC hdc) override;
};
