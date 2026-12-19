#pragma once
#include "Scene.h"
struct RoundInfo;
class Button;
class ResultPanel;
class DustPan;
class MousePusher;
class Mop;

class GameScene : public Scene
{
public:
	void Init() override;
protected:
	void OnUpdate() override;
	void OnRender(HDC hdc) override;
	void OnRelease() override;
private:
	void CreateAbilityButtons();
	void CreateResultUI();
	void StartRound();
	void UpdatePlaying();
	void UpdateCheatKey();
	void EndRound();
	void ShowResult(const wstring& title, COLORREF titleColor);
	void OnAbilitySelected(int abilityId);
	Vec2 GetRandomSpawnPos(float radius) const;
	void RollAbilities();

	void CreateTools();
	void RefreshTools();
	void UpdateRobotSkill();
	bool CanUseRobot() const;
	int GetTargetValue() const;
	void SwapWeapon();
	void UpdateWeaponSwap();
	bool CanSwapWeapon() const;
	void RenderSkillSlots(HDC hdc);
private:
	GameState m_state = GameState::Playing;
	const RoundInfo* m_round = nullptr;   
	float m_timeLeft = 0.f;
	float m_timeMax = 0.f;
	vector<Button*> m_abilityButtons;
	ResultPanel* m_resultPanel = nullptr; 
	Button* m_exitButton = nullptr;
	Button* m_retryButton = nullptr;
	int m_resultStage = -1;       
	float m_robotCooldown = 0.f;
	float m_robotCooldownMax = 0.f;
	float m_swapCooldown = 0.f;
	bool  m_robotCheat = false;
	DustPan* m_pan = nullptr;
	MousePusher* m_pusher = nullptr;

	Mop* m_mop = nullptr;
};