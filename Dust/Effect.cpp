#include "pch.h"
#include "Effect.h"
#include "Animator.h"
#include "SceneManager.h"
#include "Scene.h"

Effect* Effect::Spawn(EffectType type, Vec2 pos, Vec2 size)
{
	Scene* scene = GET_SINGLE(SceneManager)->GetCurScene();
	if (scene == nullptr)
		return nullptr;

	Effect* fx = scene->AddObject<Effect>(Layer::Effect);
	fx->SetPos(pos);
	fx->SetSize(size);
	fx->SetUp(type);
	return fx;
}

void Effect::Update()
{
	if (m_follow != nullptr)
		SetPos(m_follow->GetPos());
}

void Effect::SetUp(EffectType type)
{
	const EffectInfo& info = GetInfo(type);

	Animator* anim = AddComponent<Animator>();
	Animation* clip = anim->AddAnimation(L"Play", info.textKey,
		{ 0,0 }, info.frameSize, { info.frameSize.x, 0 },
		info.frameCount, info.frameTime, false);

	if (clip == nullptr)
	{
		Destroy();
		return;
	}

	clip->SetEndEvent([this]() { Destroy();});
	anim->Play(L"Play");
}

const EffectInfo& Effect::GetInfo(EffectType type)
{
	static const EffectInfo table[(int)EffectType::END] =
	{
		{ L"dustEffect",{ 160, 160 }, 2, 0.12f },
		{ L"VacuumFx",{ 128, 128 }, 8, 0.045f },
	};
	return table[(int)type];
}
