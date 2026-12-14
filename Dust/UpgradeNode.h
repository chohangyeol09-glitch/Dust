#pragma once
#include "Button.h"
class UpgradeScene;

class UpgradeNode : public Button
{
public:
	void Init(UpgradeScene* scene, int id, Vec2 worldPos);
	void Update() override;
	void Render(HDC hdc) override;
	
	int GetId() const { return m_id; }
	bool IsHovered() const;
private:
	UpgradeScene* m_scene = nullptr;
	int m_id = -1;
	Vec2 m_worldPos;
};
	
