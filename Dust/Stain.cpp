#include "pch.h"
#include "Stain.h"
#include "CircleCollider.h"
#include "SceneManager.h"
#include "Scene.h"
#include "GameManager.h"
#include "ResourceManager.h"
#include "Dust.h"

constexpr int STAIN_SCORE = 2;

Stain::Stain()
{
	AddComponent<CircleCollider>()->SetTrigger(true);
	s_all.push_back(this);
}

Stain::~Stain()
{
	if (m_trapped != nullptr)
		m_trapped->Release();
	std::erase(s_all, this);
}

Stain* Stain::Spawn(Vec2 pos, float size)
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene == nullptr)
		return nullptr;

	Stain* stain = scene->AddObject<Stain>(Layer::Stain);
	stain->SetPos(pos);
	stain->SetSize({ size,size });
	return stain;
}

int Stain::GetAliveCount()
{
	return (int)std::count_if(
		s_all.begin(), s_all.end(), 
		[](const Stain* s) {return !s->IsDead();});
}

void Stain::Wipe()
{
	if (IsDead())
		return;

	if (m_trapped != nullptr)
	{
		m_trapped->Release();
		m_trapped = nullptr;
	}

	Destroy();
	GET_SINGLE(GameManager)->AddScore(STAIN_SCORE);
}
void Stain::OnCollisionStay(Collider* other)
{
	if (IsDead() || m_trapped != nullptr)
		return;
	Dust* dust = dynamic_cast<Dust*>(other->GetOwner());
	if (dust == nullptr || !dust->CanBeTrapped())
		return;
	m_trapped = dust;
	dust->Trap(this);
}
void Stain::Render(HDC hdc)
{
	Utils::DrawTexture(hdc, GET_SINGLE(ResourceManager)->GetTexture(L"Stain"), GetPos(), GetSize());
}