#include "pch.h"
#include "UpgradeLink.h"
#include "UpgradeScene.h"
#include "UpgradeNode.h"
#include "UpgradeData.h"
#include "GameManager.h"

void UpgradeLink::Render(HDC hdc)
{
	GameManager* gm = GET_SINGLE(GameManager);
	for (UpgradeNode* node : m_scene->GetNodes())
	{
		for (int i : UpgradeData::GetInfo(node->GetId()).prereqs)
		{
			UpgradeNode* from = m_scene->GetNode(i);
			bool owned = gm->GetUpgradeLevel(i) >= 1;
			GDISelector pen(hdc, owned ? PenType::LinkOn : PenType::LinkOff);
			Utils::DrawLine(hdc, from->GetPos(), node->GetPos());
		}
	}
}