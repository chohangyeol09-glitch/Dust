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
#include "SoundManager.h"
#include "Stain.h"
#include "Mop.h"

constexpr float SPAWN_MARGIN = 4.f;   
constexpr float RESULT_W = 280.f;     
constexpr float RESULT_H = 180.f;     
constexpr float RESULT_BTN_W = 100.f;
constexpr float RESULT_BTN_H = 28.f;
constexpr float RESULT_BTN_FROM_BOTTOM = 34.f;
constexpr float RESULT_BTN_GAP = 112.f;
constexpr float HUD_Y = 20.f;      
constexpr float HUD_H = 24.f;
constexpr float TIME_MARGIN = 8.f;
constexpr float BAR_W = 240.f;
constexpr float BAR_H = 14.f;
constexpr float TIME_BAR_Y = 14.f;
constexpr float QUOTA_BAR_Y = 32.f;
constexpr float TIME_WARN_RATIO = 0.3f;
constexpr int BASE_ABILITY_COUNT = 3;
constexpr float ABILITY_GAP = 150.f;
constexpr float ABILITY_TITLE_Y = 120.f;
constexpr float ABILITY_TITLE_H = 36.f;
constexpr float ROBOT_COOLDOWN = 2.f;
constexpr float ROBOT_MIN_COOLDOWN = 1.f;
constexpr float ROBOT_HUD_W = 150.f;


void GameScene::Init()
{
	GET_SINGLE(SoundManager)->PlayBGM(L"Sound\\bgm_ingame.wav");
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

	CollisionManager* cm = GET_SINGLE(CollisionManager);
	cm->SetLayerCollision(Layer::Wall, Layer::Dust, true);
	cm->SetLayerCollision(Layer::Dust, Layer::Player, true);
	cm->SetLayerCollision(Layer::Dust, Layer::Dust, true);
	cm->SetLayerCollision(Layer::Dust, Layer::Default, true);
	cm->SetLayerCollision(Layer::Skill, Layer::Dust, true);
	cm->SetLayerCollision(Layer::Skill, Layer::Wall, true);
	cm->SetLayerCollision(Layer::Stain, Layer::Player, true);

	Wall::CreateScreenWalls(this);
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
		Utils::DrawAlpha(hdc, { WINDOW_WIDTH / 2.f, ABILITY_TITLE_Y }, { (float)WINDOW_WIDTH, ABILITY_TITLE_H },
			RGB(0, 0, 0), 150);
		Utils::DrawTextColorBox(hdc, { WINDOW_WIDTH / 2.f, ABILITY_TITLE_Y }, { (float)WINDOW_WIDTH, ABILITY_TITLE_H },
			L"능력 선택", RGB(255, 255, 255));
	}

	if (m_round != nullptr && m_state != GameState::Result)
	{
		int seconds = std::max(0, (int)std::ceil(m_timeLeft));
		float timeRatio = (m_timeMax > 0.f) ? m_timeLeft / m_timeMax : 0.f;
		BrushType timeFill = (timeRatio <= TIME_WARN_RATIO) ? BrushType::Red : BrushType::Orange;
		DrawBar(hdc, { WINDOW_WIDTH / 2.f, TIME_BAR_Y }, { BAR_W, BAR_H }, timeRatio, timeFill,
			std::format(L"남은 시간 {}초", seconds));

		int score = GET_SINGLE(GameManager)->GetRoundScore();
		int target = m_round->targetValue;
		float quotaRatio = (target > 0) ? (float)score / target : 1.f;
		BrushType quotaFill = (score >= target) ? BrushType::Green : BrushType::Yellow;
		DrawBar(hdc, { WINDOW_WIDTH / 2.f, QUOTA_BAR_Y }, { BAR_W, BAR_H }, quotaRatio, quotaFill,
			std::format(L"{} / {}", score, target));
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

void GameScene::CreateAbilityButtons()
{
	m_abilityButtons.clear();
	int count = BASE_ABILITY_COUNT + (int)GET_SINGLE(GameManager)->GetStat(StatType::ChoiceCount);
	for (int i = 0; i < count; ++i)
	{
		float x = WINDOW_WIDTH / 2.f + (i - (count - 1) / 2.f) * ABILITY_GAP;
		Button* button = Button::Create(this, L"",
			{ x, WINDOW_HEIGHT / 2.f + 20.f }, { 140.f, 48.f });
		button->SetTexture(L"Btn_White", L"Btn_White_Hover", L"Btn_White_Pressed");
		button->SetNineSlice(4, 4);
		button->SetPressOffset(4.f);
		button->SetTextOffset({ 0.f, -2.f });
		button->SetTextColor(RGB(50, 50, 60));
		button->SetActive(false);
		button->SetClickSound("");
		m_abilityButtons.push_back(button);
	}
}

void GameScene::CreateResultUI()
{
	const Vec2 center{ WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f };

	m_resultPanel = AddObject<ResultPanel>(Layer::UI);
	m_resultPanel->SetPos(center);
	m_resultPanel->SetSize({ RESULT_W, RESULT_H });
	m_resultPanel->SetActive(false);  

	float btnY = center.y + RESULT_H / 2.f - RESULT_BTN_FROM_BOTTOM;

	m_retryButton = Button::Create(this, L"다시 하기",
		{ center.x - RESULT_BTN_GAP / 2.f, btnY }, { RESULT_BTN_W, RESULT_BTN_H },
		[this]()
		{
			GET_SINGLE(GameManager)->StartRun(m_resultStage);
			GET_SINGLE(SceneManager)->LoadScene(L"Game");
		});
	m_retryButton->SetTexture(L"Btn_White", L"Btn_White_Hover", L"Btn_White_Pressed");
	m_retryButton->SetNineSlice(4, 2);
	m_retryButton->SetPressOffset(2.f);
	m_retryButton->SetTextOffset({ 0.f, -1.f });
	m_retryButton->SetTextColor(RGB(50, 50, 60));
	m_retryButton->SetActive(false);

	m_exitButton = Button::Create(this, L"나가기",
		{ center.x + RESULT_BTN_GAP / 2.f, btnY }, { RESULT_BTN_W, RESULT_BTN_H },
		[]() { GET_SINGLE(SceneManager)->LoadScene(L"StageSelect"); });
	m_exitButton->SetTexture(L"Btn_Red", L"Btn_Red_Hover", L"Btn_Red_Pressed");
	m_exitButton->SetNineSlice(4, 2);
	m_exitButton->SetPressOffset(2.f);
	m_exitButton->SetTextOffset({ 0.f, -1.f });
	m_exitButton->SetTextColor(RGB(92, 26, 36));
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
	m_timeMax = m_timeLeft;
	m_robotCooldown = 0.f;
	m_state = GameState::Playing;
	Time::SetScale(1.f);

	for (const DustSpawnInfo& spawn : m_round->spawns)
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

	if (GET_KEYDOWN(Key::NUM1))
		SwapWeapon();
}

void GameScene::UpdateCheatKey()
{
	if (GET_CHEAT(Key::F2))
	{
		for (Dust* dust : Dust::GetAll())
			dust->Catch();
	}
	if (GET_CHEAT(Key::F3))
	{
		for (Dust* dust : Dust::GetAll())
		{
			if (dust->IsDead())
				continue;
			dust->Catch();
			break;
		}
	}
	if (GET_CHEAT(Key::F4))
		m_timeLeft = 0.f;

	if (GET_CHEAT(Key::F5))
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
		GET_SINGLE(SoundManager)->Play("round_fail");
		ShowResult(L"실패", RGB(176, 50, 62));
		gm->ResetRun();
		return;
	}

	GET_SINGLE(SoundManager)->Play("round_clear");
	if (gm->IsLastRound())
	{
		gm->MarkStageCleared(gm->GetStageIndex());
		ShowResult(L"스테이지 클리어", RGB(59, 122, 36));
		gm->ResetRun();
		return;
	}

	m_state = GameState::SelectAbility;
	RollAbilities();
}

void GameScene::ShowResult(const wstring& title, COLORREF titleColor)
{
	GameManager* gm = GET_SINGLE(GameManager);
	m_state = GameState::Result;
	m_resultStage = gm->GetStageIndex();
	m_resultPanel->SetTitle(title);
	m_resultPanel->SetTitleColor(titleColor);
	m_resultPanel->SetLines({
		std::format(L"진행한 라운드: {} / {}", gm->GetRoundIndex() + 1, gm->GetRoundCount()),
		std::format(L"획득한 골드: {}", gm->GetRunMoney()),
		});
	m_resultPanel->SetActive(true);
	m_retryButton->SetActive(true);
	m_exitButton->SetActive(true);
}

void GameScene::OnAbilitySelected(int abilityId)
{
	GameManager* gm = GET_SINGLE(GameManager);
	gm->AddAbility(abilityId);
	GET_SINGLE(SoundManager)->Play("card_pick");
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
	const Vec2 center{ WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f };

	m_pan = AddObject<DustPan>(Layer::Default);
	m_pan->SetPos(center);
	m_pan->AddBaseSize(32.f);

	m_pusher = AddObject<MousePusher>(Layer::Player);
	m_pusher->SetPos(Input::GetMousePos());
	m_pusher->SetSize({ 32.f, 48.f });

	for (int i = 0; i < 5; ++i)
		Stain::Spawn(center + Vec2{ -100.f + i * 50.f, 80.f }, 24.f);

	m_mop = AddObject<Mop>(Layer::Player);
	m_mop->SetPos(Input::GetMousePos());
	m_mop->SetSize({ 32,32 });
	m_mop->SetActive(false);
}

void GameScene::UpdateRobotSkill()
{
	if (!CanUseRobot())
		return;

	m_robotCooldown -= fDT;
	if (m_robotCooldown > 0.f || !GET_KEYDOWN(Key::Q))
		return;

	const Vec2 center{ WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f };
	Vec2 dir = Input::GetMousePos() - center;
	RobotVacuum::Spawn(center, dir);
	GET_SINGLE(SoundManager)->Play("robot");

	float rate = 1.f + GET_SINGLE(GameManager)->GetStat(StatType::SkillCooldown);  
	m_robotCooldown = std::max(ROBOT_COOLDOWN * rate, ROBOT_MIN_COOLDOWN);
}

bool GameScene::CanUseRobot() const
{
	return m_robotCheat || GET_SINGLE(GameManager)->HasUpgrade(StatType::UnlockRobotVacuum);
}

void GameScene::SwapWeapon()
{
	bool useMop = !m_mop->IsActive();
	m_mop->SetActive(useMop);
	m_pusher->SetActive(!useMop);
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
		button->SetText(AbilityData::GetInfo(abilityId).name);
		button->SetOnClick([this, abilityId]() { OnAbilitySelected(abilityId); });
		button->SetActive(true);
	}
}

void GameScene::OnRelease()
{
	GET_SINGLE(SoundManager)->StopAllSFX();
}

static void DrawBar(HDC hdc, Vec2 center, Vec2 size, float ratio, BrushType fill, const wstring& text)
{
	ratio = std::clamp(ratio, 0.f, 1.f);
	
	GDISelector brush(hdc, BrushType::LightGray);
	GDISelector pen(hdc, PenType::Black);
	Utils::DrawRect(hdc, center, size);
	
	RECT rt = Utils::MakeRect(center, size);
	int fillW = (int)std::round((rt.right - rt.left) * ratio);
	if (fillW > 0)
	{
		GDISelector brush(hdc, fill);
		GDISelector pen(hdc, PenType::Black);
		::Rectangle(hdc, rt.left, rt.top, rt.left + fillW, rt.bottom);
	}
	Utils::DrawTextColorBox(hdc, center, size, text, RGB(20, 20, 20));
}
