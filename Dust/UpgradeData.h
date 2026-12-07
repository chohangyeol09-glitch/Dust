#pragma once
// 영구 강화 트리 데이터 (StageData 처럼 테이블 + 조회 함수)
namespace UpgradeData
{
	// 레이아웃 (월드 좌표, 화면 좌표 = 월드 - viewX)
	constexpr float SIDE_MARGIN = 60.f;    // 좌우 화살표 영역 (노드 클릭 불가)
	constexpr float NODE_W = 110.f;
	constexpr float NODE_H = 44.f;
	constexpr float LEFT_MARGIN = SIDE_MARGIN + NODE_W / 2.f + 20.f;
	constexpr float COL_GAP = 140.f;
	constexpr float ROW_GAP = 72.f;
	constexpr float CONTENT_PAD = 20.f;    // 마지막 노드 오른쪽 여백
	constexpr float TOP_BAR_H = 36.f;      // 위: 뒤로 버튼 + 골드
	constexpr float BOTTOM_H = 60.f;       // 아래: 노드 정보 패널

	int GetNodeCount();
	const UpgradeNodeInfo* GetNode(int id);
	Vec2 GetNodeWorldPos(int id);
	float GetContentRight();               // 가장 오른쪽 노드의 오른쪽 끝 (월드)

	float GetBaseStat(StatType stat);      // 강화 0일 때 값
	float ClampStat(StatType stat, float value);
	wstring GetStatText(StatType stat, float value);  // "밀기 반경 +3" 같은 설명
}
