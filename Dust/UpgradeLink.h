#pragma once
#include "Object.h"
class UpgradeScene;

class UpgradeLink : public Object
{
public:
	void Render(HDC hdc) override;
	void SetScene(UpgradeScene* scene) { m_scene = scene; }
private:
	UpgradeScene* m_scene = nullptr;
};