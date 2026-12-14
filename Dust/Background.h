#pragma once
#include "Object.h"
class Texture;

class Background : public Object
{
public:
	void SetTexture(const wstring& key);
	void Render(HDC hdc) override;
private:
	Texture* m_tex = nullptr;
};

