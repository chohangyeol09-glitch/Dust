#include "pch.h"
#include "UpgradeLink.h"
#include "UpgradeScene.h"
#include "UpgradeNode.h"
#include "UpgradeData.h"
#include "GameManager.h"

void UpgradeLink::Render(HDC hdc)
{
	if (m_scene == nullptr)
		return;
	GameManager* gm = GET_SINGLE(GameManager);
	for (UpgradeNode* node : m_scene->GetNodes())
	{
		for (int i : UpgradeData::GetUpgradeInfo(node->GetId()).prereqs)
		{
			UpgradeNode* from = m_scene->GetNode(i);
			if (from == nullptr)
				continue;
			bool owned = gm->GetUpgradeLevel(i) >= 1;
			GDISelector pen(hdc, owned ? PenType::LinkOn : PenType::LinkOff);
			Utils::DrawLine(hdc, from->GetPos(), node->GetPos());
		}
	}
}