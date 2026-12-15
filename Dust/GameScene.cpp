#include "pch.h"
#include "GameScene.h"
#include "SceneManager.h"
#include "CollisionManager.h"
#include "GameManager.h"
#include "StageData.h"
#include "DustData.h"    
#include "Dust.h"
#include "Wall.h"
#include "Button.h"
#include "ResultPanel.h"
#include "Random.h"
#include "MousePusher.h"
#include "DustPan.h"
#include "RobotVacuum.h"
#include "Background.h"
#include "AbilityData.h"

constexpr float WALL_THICK = 64.f;    
constexpr float SPAWN_MARGIN = 4.f;   
constexpr float RESULT_W = 280.f;     
constexpr float RESULT_H = 180.f;     
constexpr float EXIT_W = 120.f;       
constexpr float EXIT_H = 36.f;        
constexpr float EXIT_FROM_BOTTOM = 30.f;
constexpr float HUD_Y = 20.f;      
constexpr float HUD_W = 120.f;     
constexpr float HUD_H = 24.f;      
constexpr float TIME_W = 150.f;
constexpr float TIME_MARGIN = 8.f; 
constexpr int BASE_ABILITY_COUNT = 3;
constexpr float ABILITY_GAP = 150.f;
constexpr float ROBOT_COOLDOWN = 8.f;
constexpr float ROBOT_MIN_COOLDOWN = 1.f;
constexpr float ROBOT_HUD_W = 150.f;

void GameScene::Init()
{
	m_state = GameState::Playing;
	m_round = nullptr;
	m_timeLeft = 0.f;
	m_robotCooldown = 0.f;
	m_robotCheat = false;
	m_pan = nullptr;
	m_pusher = nullptr;

	const StageInfo* stage = GET_SINGLE(GameManager)->GetCurrentStage();
	if (stage != nullptr && stage->bgTextureKey != nullptr)
		AddObject<Background>(Layer::BackGround)->SetTexture(stage->bgTextureKey);

	auto cm = GET_SINGLE(CollisionManager);
	cm->SetLayerCollision(Layer::Wall, Layer::Dust, true);
	cm->SetLayerCollision(Layer::Dust, Layer::Player, true);
	cm->SetLayerCollision(Layer::Dust, Layer::Dust, true);
	cm->SetLayerCollision(Layer::Dust, Layer::Default, true);
	cm->SetLayerCollision(Layer::Skill, Layer::Dust, true);

	CreateWalls();
	CreateAbilityButtons();
	CreateResultUI();
	StartRound();
	CreateTools();
}

void GameScene::OnUpdate()
{
	if (m_state == GameState::Playing)
		UpdatePlaying();
}

void GameScene::OnRender(HDC hdc)
{
	if (m_state == GameState::SelectAbility)
	{
		Utils::DrawAlpha(hdc, { WINDOW_WIDTH / 2, 120 }, { WINDOW_WIDTH, 36 }, RGB(0, 0, 0), 150);
		Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2, 120 }, { WINDOW_WIDTH, 36 },
			L"능력 선택", RGB(255, 255, 255));
	}

	if (m_round != nullptr && m_state != GameState::Result)
	{
		wstring hud = std::format(L"{} / {}", GET_SINGLE(GameManager)->GetRoundScore(), m_round->targetValue);
		Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2, HUD_Y }, { HUD_W, HUD_H }, hud);
		int seconds = std::max(0, (int)std::ceil(m_timeLeft));
		wstring timeText = std::format(L"남은 시간 {}초", seconds);
		Vec2 timePos{ TIME_MARGIN + TIME_W / 2.f, HUD_Y };
		Utils::DrawTextColorBox(hdc, timePos, { TIME_W, HUD_H }, timeText);
	}

	if (CanUseRobot())
	{
		wstring robotText = (m_robotCooldown > 0.f)
			? std::format(L"로봇(Q) {:.1f}초", m_robotCooldown)
			: L"로봇(Q) 준비";
		Vec2 robotPos { WINDOW_WIDTH - TIME_MARGIN - ROBOT_HUD_W / 2.f, HUD_Y };
		Utils::DrawTextColorBox(hdc, robotPos, { ROBOT_HUD_W, HUD_H }, robotText);
	}
}


void GameScene::CreateWalls()
{
	const float w = (float)WINDOW_WIDTH;
	const float h = (float)WINDOW_HEIGHT;
	const float half = WALL_THICK / 2.f;
	CreateWall({ w / 2.f, -half }, { w + WALL_THICK * 2.f, WALL_THICK });   
	CreateWall({ w / 2.f, h + half }, { w + WALL_THICK * 2.f, WALL_THICK }); 
	CreateWall({ -half, h / 2.f }, { WALL_THICK, h + WALL_THICK * 2.f });   
	CreateWall({ w + half, h / 2.f }, { WALL_THICK, h + WALL_THICK * 2.f });
}

void GameScene::CreateWall(Vec2 pos, Vec2 size)
{
	Wall* wall = AddObject<Wall>(Layer::Wall);
	wall->SetPos(pos);
	wall->SetSize(size);
}

void GameScene::CreateAbilityButtons()
{
	m_abilityButtons.clear();
	int count = BASE_ABILITY_COUNT + (int)GET_SINGLE(GameManager)->GetStat(StatType::ChoiceCount);
	for (int i = 0; i < count; ++i)
	{
		int abilityId = i + 1;
		float x = WINDOW_WIDTH / 2.f + (i - (count - 1) / 2.f) * ABILITY_GAP;
		Button* button = Button::Create(this, std::format(L"능력 {}", abilityId),
			{ x, WINDOW_HEIGHT / 2.f + 20.f }, { 140, 48 },
			[this, abilityId]() { OnAbilitySelected(abilityId); });
		button->SetActive(false);
		m_abilityButtons.push_back(button);
	}
}



void GameScene::CreateResultUI()
{
	const Vec2 center{ WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };

	m_resultPanel = AddObject<ResultPanel>(Layer::UI);
	m_resultPanel->SetPos(center);
	m_resultPanel->SetSize({ RESULT_W, RESULT_H });
	m_resultPanel->SetActive(false);  

	m_exitButton = Button::Create(this, L"나가기",
		{ center.x, center.y + RESULT_H / 2.f - EXIT_FROM_BOTTOM }, { EXIT_W, EXIT_H },
		[]() { GET_SINGLE(SceneManager)->LoadScene(L"StageSelect"); });
	m_exitButton->SetActive(false);
}

void GameScene::StartRound()
{
	GameManager* gm = GET_SINGLE(GameManager);
	m_round = gm->GetCurrentRoundInfo();
	if (m_round == nullptr)
	{
		m_state = GameState::Result;
		GET_SINGLE(SceneManager)->LoadScene(L"Title");
		return;
	}

	gm->ResetRoundScore();
	m_timeLeft = m_round->timeLimit + gm->GetStat(StatType::RoundTime);
	m_robotCooldown = 0.f;
	m_state = GameState::Playing;
	Time::SetScale(1.f);

	for (const DustSpawnInfo spawn : m_round->spawns)
	{
		float radius = DustData::GetInfo(spawn.type).size / 2.f;
		for (int i = 0; i < spawn.count; ++i)
			Dust::Spawn(spawn.type, GetRandomSpawnPos(radius));
	}
}

void GameScene::UpdatePlaying()
{
	UpdateCheatKey();
	UpdateRobotSkill();
	m_timeLeft -= fDT;
	if (m_timeLeft <= 0.f || Dust::GetAliveCount() == 0)
		EndRound();
}

void GameScene::UpdateCheatKey()
{
	if (GET_KEYDOWN(Key::F2))
	{
		vector<Dust*> targets = Dust::GetAll();   
		for (Dust* dust : Dust::GetAll())
			dust->Catch();
	}
	if (GET_KEYDOWN(Key::F3))
	{
		for (Dust* dust : Dust::GetAll())
		{
			if (dust->IsDead())
				continue;
			dust->Catch();
			break;
		}
	}
	if (GET_KEYDOWN(Key::F4))
		m_timeLeft = 0.f;

	if (GET_KEYDOWN(Key::F5))
	{
		m_robotCheat = !m_robotCheat;
		m_robotCooldown = 0.f;
	}
}

void GameScene::EndRound()
{
	GameManager* gm = GET_SINGLE(GameManager);
	int score = gm->GetRoundScore();
	int targetValue = m_round->targetValue;

	Time::SetScale(0.f);

	if (score < targetValue)
	{
		ShowResult(L"실패"); 
		gm->ResetRun();
		return;
	}

	if (gm->IsLastRound())
	{
		gm->MarkStageCleared(gm->GetStageIndex());
		ShowResult(L"스테이지 클리어");
		gm->ResetRun();
		return;
	}

	m_state = GameState::SelectAbility;
	RollAbilities();

	for (Button* button : m_abilityButtons)
		button->SetActive(true);
}

void GameScene::ShowResult(const wstring& title)
{
	GameManager* gm = GET_SINGLE(GameManager);
	m_state = GameState::Result;
	m_resultPanel->SetTitle(title);
	m_resultPanel->SetLines({
		std::format(L"진행한 라운드: {} / {}", gm->GetRoundIndex() + 1, gm->GetRoundCount()),
		std::format(L"획득한 골드: {}", gm->GetRunMoney()),
		});
	m_resultPanel->SetActive(true);
	m_exitButton->SetActive(true);
}

void GameScene::OnAbilitySelected(int abilityId)
{
	if (m_state != GameState::SelectAbility)
		return;

	GameManager* gm = GET_SINGLE(GameManager);
	gm->AddAbility(abilityId);
	m_pan->RefreshStats();
	m_pusher->RefreshStats();

	for (Button* button : m_abilityButtons)
		button->SetActive(false);

	for (Dust* dust : Dust::GetAll())
		dust->Destroy();
	RobotVacuum::DestroyAll();

	gm->NextRound();
	StartRound();
}

Vec2 GameScene::GetRandomSpawnPos(float radius) const
{
	float gap = radius + SPAWN_MARGIN;
	return { Random::Range(gap, WINDOW_WIDTH - gap), Random::Range(gap, WINDOW_HEIGHT - gap) };
}

void GameScene::CreateTools()
{
	const Vec2 center = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2 };

	m_pan = AddObject<DustPan>(Layer::Default);
	m_pan->SetPos(center);
	m_pan->AddBaseSize(32);

	m_pusher = AddObject<MousePusher>(Layer::Player);
	m_pusher->SetPos(Input::GetMousePos());
	m_pusher->SetSize({ 32, 48 });
}

void GameScene::UpdateRobotSkill()
{
	if (!CanUseRobot())
		return;

	m_robotCooldown = std::max(0.f, m_robotCooldown - fDT);
	if (m_robotCooldown > 0.f || !GET_KEYDOWN(Key::Q))
		return;

	Vec2 center{ WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f };
	Vec2 dir = Input::GetMousePos() - center;
	RobotVacuum::Spawn(center, dir);

	float rate = 1.f + GET_SINGLE(GameManager)->GetStat(StatType::SkillCooldown);  
	m_robotCooldown = std::max(ROBOT_COOLDOWN * rate, ROBOT_MIN_COOLDOWN);
}

bool GameScene::CanUseRobot() const
{
	return m_robotCheat || GET_SINGLE(GameManager)->HasUpgrade(StatType::UnlockRobotVacuum);
}

void GameScene::RollAbilities()
{
	vector<int> pool(AbilityData::GetCount());
	for (int i = 0; i < (int)pool.size(); ++i)
		pool[i] = i;

	for (int i = 0; i < (int)m_abilityButtons.size(); ++i)
	{
		if (i >= (int)pool.size()) 
		{
			m_abilityButtons[i]->SetActive(false);
			continue;
		}
		int pick = Random::RangeInt(i, (int)pool.size());
		std::swap(pool[i], pool[pick]);

		int abilityId = pool[i];
		Button* button = m_abilityButtons[i];
		button->SetText(AbilityData::GetAbilityInfo(abilityId).name);
		button->SetOnClick([this, abilityId]() { OnAbilitySelected(abilityId); });
		button->SetActive(true);
	}
}