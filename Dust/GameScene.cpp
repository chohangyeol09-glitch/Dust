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
#include "VacuumSkill.h"
#include "ResourceManager.h"

constexpr float SPAWN_MARGIN = 4.f;   
constexpr float RESULT_W = 280.f;     
constexpr float RESULT_H = 180.f;     
constexpr float RESULT_BTN_W = 100.f;
constexpr float RESULT_BTN_H = 28.f;
constexpr float RESULT_BTN_FROM_BOTTOM = 34.f;
constexpr float RESULT_BTN_GAP = 112.f;
// HUD: 왼쪽 스톱워치 + 오른쪽 먼지 할당량 바, 글자는 각각 아래. HUD_SCALE배로 그림 (정수만)
constexpr float HUD_SCALE = 1.f;
static_assert(HUD_SCALE == (int)HUD_SCALE, "HUD_SCALE은 정수여야 그림 픽셀이 안 깨짐");
constexpr float HUD_TOP = 6.f;
constexpr float HUD_GAP = 6.f;
constexpr int   TIMER_ART_W = 26;						// hud_timer.bmp 26x28
constexpr int   TIMER_ART_H = 28;
constexpr float TIMER_W = TIMER_ART_W * HUD_SCALE;
constexpr float TIMER_H = TIMER_ART_H * HUD_SCALE;
constexpr float TIMER_FACE_CX = 13.f;					// 시계판 중심/반지름 (그림 픽셀 기준, 가운데 점 2x2의 중심)
constexpr float TIMER_FACE_CY = 16.f;
constexpr float TIMER_FACE_R = 9.5f;					// 판 바깥 테두리 픽셀은 덮개가 다시 덮으므로 살짝 넉넉하게
constexpr float QUOTA_W = 136.f * HUD_SCALE;			// hud_quota.bmp 136x18
constexpr float QUOTA_H = 18.f * HUD_SCALE;
constexpr float QUOTA_FILL_X = 17.f * HUD_SCALE;		// 바 안쪽: 그림 기준 x 17~123, y 2~15
constexpr float QUOTA_FILL_Y = 2.f * HUD_SCALE;
constexpr int   QUOTA_FILL_COLS = 107;					// 바 안쪽 가로 칸 수 (그림 픽셀 단위로 채움)
constexpr float QUOTA_FILL_H = 14.f * HUD_SCALE;
constexpr float QUOTA_SHADE_H = 2.f * HUD_SCALE;		// 아래 2줄은 어두운 연두
constexpr float HUD_LEFT = WINDOW_WIDTH / 2.f - (TIMER_W + HUD_GAP + QUOTA_W) / 2.f;
constexpr float HUD_MID_Y = HUD_TOP + TIMER_H / 2.f;
constexpr float TIMER_X = HUD_LEFT + TIMER_W / 2.f;
constexpr float QUOTA_X = HUD_LEFT + TIMER_W + HUD_GAP + QUOTA_W / 2.f;
constexpr float QUOTA_TEXT_X = QUOTA_X - QUOTA_W / 2.f + QUOTA_FILL_X + QUOTA_FILL_COLS * HUD_SCALE / 2.f;	// 바 가운데 아래
constexpr float HUD_TEXT_Y = HUD_TOP + TIMER_H + 8.f;
constexpr float HUD_TEXT_H = 16.f;
constexpr COLORREF HUD_TEXT_COLOR = RGB(255, 255, 255);
constexpr float TIME_WARN_RATIO = 0.3f;
constexpr COLORREF TIMER_COLOR = RGB(241, 175, 90);
constexpr COLORREF TIMER_WARN_COLOR = RGB(224, 86, 107);
constexpr COLORREF QUOTA_FILL_COLOR = RGB(160, 220, 80);
constexpr COLORREF QUOTA_SHADE_COLOR = RGB(111, 168, 58);
constexpr int BASE_ABILITY_COUNT = 3;
constexpr float ABILITY_GAP = 150.f;
constexpr float ABILITY_TITLE_Y = 120.f;
constexpr float ABILITY_TITLE_H = 36.f;
constexpr float ROBOT_COOLDOWN = 8.f;
constexpr float ROBOT_MIN_COOLDOWN = 1.f;
constexpr float ROBOT_SPREAD_DEG = 25.f;
constexpr float SWAP_COOLDOWN = 1.f;
constexpr float SLOT_SIZE = 36.f;
constexpr float SLOT_GAP = 44.f;
constexpr float SLOT_MARGIN = 8.f;
constexpr float SLOT_KEY_H = 14.f;
constexpr BYTE SLOT_ALPHA = 90;
constexpr float TOOL_W = 32.f;
constexpr float TOOL_H = 48.f;

// 스톱워치: 그림 -> 남은 시간 부채꼴 -> 눈금/테두리 덮개 순서로 그려서 눈금이 부채꼴 위에 보이게 함
static void DrawTimerHud(HDC hdc, float ratio, bool warn)
{
	ResourceManager* rm = GET_SINGLE(ResourceManager);
	const Vec2 pos{ TIMER_X, HUD_MID_Y };
	const Vec2 size{ TIMER_W, TIMER_H };
	Utils::DrawTexture(hdc, rm->GetTexture(L"HUD_Timer"), pos, size);

	ratio = std::clamp(ratio, 0.f, 1.f);
	if (ratio > 0.f)
	{
		// 부채꼴을 그림 픽셀 한 칸씩 판정해서 칠함 (GDI Pie는 화면 픽셀 단위라 그림 칸과 안 맞음)
		// 12시 = 0, 시계 방향으로 각도가 커짐. 남은 비율 각도보다 작은 칸만 칠함
		const float limit = ratio * 2.f * PI;
		const int s = (int)HUD_SCALE;
		const int ox = (int)(pos.x - TIMER_W / 2.f);
		const int oy = (int)(pos.y - TIMER_H / 2.f);

		HGDIOBJ oldBrush = ::SelectObject(hdc, ::GetStockObject(DC_BRUSH));	// 스톡 브러시라 만들고 지울 필요 없음
		COLORREF oldColor = ::SetDCBrushColor(hdc, warn ? TIMER_WARN_COLOR : TIMER_COLOR);
		for (int y = 0; y < TIMER_ART_H; ++y)
		{
			int runStart = -1;	// 한 줄에서 이어지는 칸은 PatBlt 한 번으로
			for (int x = 0; x <= TIMER_ART_W; ++x)
			{
				bool fill = false;
				if (x < TIMER_ART_W)
				{
					float dx = x + 0.5f - TIMER_FACE_CX;
					float dy = y + 0.5f - TIMER_FACE_CY;
					if (dx * dx + dy * dy <= TIMER_FACE_R * TIMER_FACE_R)
					{
						float a = std::atan2(dx, -dy);	// 12시 0, 3시 PI/2
						if (a < 0.f)
							a += 2.f * PI;
						fill = a < limit;
					}
				}
				if (fill && runStart < 0)
					runStart = x;
				else if (!fill && runStart >= 0)
				{
					::PatBlt(hdc, ox + runStart * s, oy + y * s, (x - runStart) * s, s, PATCOPY);
					runStart = -1;
				}
			}
		}
		::SetDCBrushColor(hdc, oldColor);
		::SelectObject(hdc, oldBrush);
	}

	Utils::DrawTexture(hdc, rm->GetTexture(L"HUD_Timer_Over"), pos, size);
}

// 할당량 바: 그림 위에 바 안쪽만 연두색으로 채움 (그림 픽셀 단위로 늘어남)
static void DrawQuotaHud(HDC hdc, float ratio)
{
	const Vec2 pos{ QUOTA_X, HUD_MID_Y };
	Utils::DrawTexture(hdc, GET_SINGLE(ResourceManager)->GetTexture(L"HUD_Quota"), pos, { QUOTA_W, QUOTA_H });

	ratio = std::clamp(ratio, 0.f, 1.f);
	const int fillW = (int)std::round(QUOTA_FILL_COLS * ratio) * (int)HUD_SCALE;
	if (fillW <= 0)
		return;

	const int left = (int)(pos.x - QUOTA_W / 2.f + QUOTA_FILL_X);
	const int top = (int)(pos.y - QUOTA_H / 2.f + QUOTA_FILL_Y);
	const int lightH = (int)(QUOTA_FILL_H - QUOTA_SHADE_H);

	HGDIOBJ oldBrush = ::SelectObject(hdc, ::GetStockObject(DC_BRUSH));
	COLORREF oldColor = ::SetDCBrushColor(hdc, QUOTA_FILL_COLOR);
	::PatBlt(hdc, left, top, fillW, lightH, PATCOPY);
	::SetDCBrushColor(hdc, QUOTA_SHADE_COLOR);
	::PatBlt(hdc, left, top + lightH, fillW, (int)QUOTA_SHADE_H, PATCOPY);
	::SetDCBrushColor(hdc, oldColor);
	::SelectObject(hdc, oldBrush);
}

static void DrawSkillSlot(HDC hdc, Vec2 pos, const wstring& iconKey, const wstring& keyText, float ratio)
{
	const Texture* icon = GET_SINGLE(ResourceManager)->GetTexture(iconKey);
	const Vec2 size{ SLOT_SIZE, SLOT_SIZE };
	ratio = std::clamp(ratio, 0.f, 1.f);

	if (ratio >= 1.f)
		Utils::DrawTexture(hdc, icon, pos, size);
	else
	{
		Utils::DrawTextureAlpha(hdc, icon, pos, size, SLOT_ALPHA);

		RECT rt = Utils::MakeRect(pos, size);
		int fillH = (int)((rt.bottom - rt.top) * ratio);
		int saved = ::SaveDC(hdc);
		::IntersectClipRect(hdc, rt.left, rt.bottom - fillH, rt.right, rt.bottom);
		Utils::DrawTexture(hdc, icon, pos, size);
		::RestoreDC(hdc, saved);
	}

	Vec2 keyPos{ pos.x, pos.y + (SLOT_SIZE + SLOT_KEY_H) / 2.f + 1.f };
	Vec2 keySize{ SLOT_SIZE + 4.f, SLOT_KEY_H };
	Utils::DrawAlpha(hdc, keyPos, keySize, RGB(0, 0, 0), 150);
	Utils::DrawTextColorBox(hdc, keyPos, keySize, keyText, RGB(255, 255, 255),
		DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOCLIP);
}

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
	m_mop = nullptr;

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
	cm->SetLayerCollision(Layer::Stain, Layer::Dust, true);	// 흔적에 먼지가 갇힘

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
		DrawTimerHud(hdc, timeRatio, timeRatio <= TIME_WARN_RATIO);
		Utils::DrawTextColorBox(hdc, { TIMER_X, HUD_TEXT_Y }, { 120.f, HUD_TEXT_H },
			std::format(L"남은 시간 {}초", seconds), HUD_TEXT_COLOR);

		int score = GET_SINGLE(GameManager)->GetRoundScore();
		int target = GetTargetValue();
		float quotaRatio = (target > 0) ? (float)score / target : 1.f;
		DrawQuotaHud(hdc, quotaRatio);
		Utils::DrawTextColorBox(hdc, { QUOTA_TEXT_X, HUD_TEXT_Y }, { QUOTA_W, HUD_TEXT_H },
			GET_SINGLE(GameManager)->IsEndless()
			? std::format(L"{}라운드  {} / {}", GET_SINGLE(GameManager)->GetRoundIndex() + 1, score, target)
			: std::format(L"{} / {}", score, target), HUD_TEXT_COLOR);

		RenderSkillSlots(hdc);
	}
}

void GameScene::RenderSkillSlots(HDC hdc)
{
	if (m_pan == nullptr || m_pusher == nullptr || m_mop == nullptr)
		return;

	Vec2 pos{ WINDOW_WIDTH - SLOT_MARGIN - SLOT_SIZE / 2.f,
		WINDOW_HEIGHT - SLOT_MARGIN - SLOT_KEY_H - SLOT_SIZE / 2.f };

	if (CanSwapWeapon())
	{
		DrawSkillSlot(hdc, pos, m_mop->IsActive() ? L"Icon_Broom" : L"Icon_Mop", L"1",
			1.f - m_swapCooldown / SWAP_COOLDOWN);
		pos.x -= SLOT_GAP;
	}

	if (CanUseRobot())
	{
		float ratio = (m_robotCooldown > 0.f) ? 1.f - m_robotCooldown / m_robotCooldownMax : 1.f;
		DrawSkillSlot(hdc, pos, L"Icon_Robot", L"Q", ratio);
		pos.x -= SLOT_GAP;
	}

	VacuumSkill* vacuum = m_pusher->GetComponent<VacuumSkill>();
	if (m_pusher->IsActive() && vacuum != nullptr && vacuum->IsUnlocked())
	{
		DrawSkillSlot(hdc, pos, L"Icon_Vacuum", L"E", 1.f - vacuum->GetCooldownRatio());
		pos.x -= SLOT_GAP;
	}

	DrawSkillSlot(hdc, pos, L"Icon_Pan", L"우클릭", m_pan->GetMoveRatio());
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
	m_swapCooldown = 0.f;
	m_state = GameState::Playing;
	Time::SetScale(1.f);
	for (Stain* stain : Stain::GetAll())
		stain->Destroy();
	for (const DustSpawnInfo& spawn : m_round->spawns)
	{
		float radius = DustData::GetInfo(spawn.type).size * gm->GetWorldScale() / 2.f;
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

	UpdateWeaponSwap();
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
	int targetValue = GetTargetValue();

	Time::SetScale(0.f);

	if (score < targetValue)
	{
		GET_SINGLE(SoundManager)->Play("round_fail");
		if (gm->IsEndless())
			gm->RecordEndless();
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
		gm->IsEndless()
		? std::format(L"도달 라운드: {} (최고 {})", gm->GetRoundIndex() + 1, gm->GetEndlessBest())
		: std::format(L"진행한 라운드: {} / {}", gm->GetRoundIndex() + 1, gm->GetRoundCount()),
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

	for (Button* button : m_abilityButtons)
		button->SetActive(false);

	for (Dust* dust : Dust::GetAll())
		dust->Destroy();
	RobotVacuum::DestroyAll();

	gm->NextRound();
	RefreshTools();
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

	m_mop = AddObject<Mop>(Layer::Player);
	m_mop->SetPos(Input::GetMousePos());
	m_mop->SetActive(false);

	RefreshTools();
}

void GameScene::RefreshTools()
{
	Vec2 size = Vec2{ TOOL_W, TOOL_H } * GET_SINGLE(GameManager)->GetWorldScale();
	m_pusher->SetSize(size);
	m_mop->SetSize(size);
	m_pan->RefreshStats();
	m_pusher->RefreshStats();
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
	float angle = std::atan2(dir.y, dir.x);
	int count = 1 + (int)GET_SINGLE(GameManager)->GetStat(StatType::RobotCount);
	for (int i = 0; i < count; ++i)
	{
		float offset = DegToRad((i - (count - 1) / 2.f) * ROBOT_SPREAD_DEG);
		RobotVacuum::Spawn(center, Vec2::FromAngle(angle + offset));
	}
	GET_SINGLE(SoundManager)->Play("robot");

	float rate = 1.f + GET_SINGLE(GameManager)->GetStat(StatType::SkillCooldown);  
	m_robotCooldown = std::max(ROBOT_COOLDOWN * rate, ROBOT_MIN_COOLDOWN);
	m_robotCooldownMax = m_robotCooldown;
}

int GameScene::GetTargetValue() const
{
	float rate = std::max(1.f + GET_SINGLE(GameManager)->GetStat(StatType::QuotaRate), 0.1f);
	return std::max((int)(m_round->targetValue * rate + 0.5f), 1);
}

bool GameScene::CanUseRobot() const
{
	return m_robotCheat || GET_SINGLE(GameManager)->HasUpgrade(StatType::UnlockRobotVacuum);
}

bool GameScene::CanSwapWeapon() const
{
	return GET_SINGLE(GameManager)->HasUpgrade(StatType::UnlockWeapon2);
}

void GameScene::UpdateWeaponSwap()
{
	if (!CanSwapWeapon())
		return;

	m_swapCooldown -= fDT;
	if (m_swapCooldown > 0.f || !GET_KEYDOWN(Key::NUM1))
		return;

	SwapWeapon();
	m_swapCooldown = SWAP_COOLDOWN;
}

void GameScene::SwapWeapon()
{
	bool useMop = !m_mop->IsActive();
	m_mop->SetActive(useMop);
	m_pusher->SetActive(!useMop);
}

void GameScene::RollAbilities()
{
	vector<int> pool;
	for (int i = 0; i < AbilityData::GetCount(); ++i)
		if (!GET_SINGLE(GameManager)->IsAbilityMaxed(i))
			pool.push_back(i);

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

