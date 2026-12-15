#pragma once
#include "Scene.h"
struct RoundInfo;
class Button;
class ResultPanel;
class DustPan;
class MousePusher;

class GameScene : public Scene
{
public:
	void Init() override;
protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
private:
	void CreateWalls();
	void CreateWall(Vec2 pos, Vec2 size);
	void CreateAbilityButtons();
	void CreateResultUI();
	void StartRound();
	void UpdatePlaying();
	void UpdateCheatKey();
	void EndRound();
	void ShowResult(const wstring& title);
	void OnAbilitySelected(int abilityId);
	Vec2 GetRandomSpawnPos(float radius) const;
	void RollAbilities();

	void CreateTools();
	void UpdateRobotSkill();
	bool CanUseRobot() const;
private:
	GameState m_state = GameState::Playing;
	const RoundInfo* m_round = nullptr;   
	float m_timeLeft = 0.f;               
	vector<Button*> m_abilityButtons;
	ResultPanel* m_resultPanel = nullptr; 
	Button* m_exitButton = nullptr;       
	float m_robotCooldown = 0.f;
	bool  m_robotCheat = false;
	DustPan* m_pan = nullptr;
	MousePusher* m_pusher = nullptr;
};