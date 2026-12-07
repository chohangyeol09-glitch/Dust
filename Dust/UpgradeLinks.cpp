#include "pch.h"
#include "UpgradeLinks.h"
#include "UpgradeData.h"
#include "GameManager.h"

void UpgradeLinks::Render(HDC hdc)
{
	GameManager* gm = GET_SINGLE(GameManager);
	const Vec2 view{ m_viewX, 0.f };
	for (int id = 0; id < UpgradeData::GetNodeCount(); ++id)
	{
		const UpgradeNodeInfo* node = UpgradeData::GetNode(id);
		Vec2 to = UpgradeData::GetNodeWorldPos(id) - view;
		for (int prereq : node->prereqs)
		{
			Vec2 from = UpgradeData::GetNodeWorldPos(prereq) - view;
			// 선행 노드를 샀으면 주황 굵은 선
			PenType pen = gm->GetUpgradeLevel(prereq) >= 1 ? PenType::LinkActive : PenType::Link;
			GDISelector penSel(hdc, pen);
			Utils::DrawLine(hdc, from, to);
		}
	}
}
