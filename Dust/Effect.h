#pragma once
#include "Object.h"

enum class EffectType
{
    Broom,
    Vacuum,
    END
};

struct EffectInfo
{
    wstring textKey;
    Vec2 frameSize;
    int frameCount;
    float frameTime;
};

class Effect :
    public Object
{
public:
    static Effect* Spawn(EffectType type, Vec2 pos, Vec2 size);
public:
    void Update() override;
    void Render(HDC hdc) override {}
    void SetFollow(Object* target) { m_follow = target; }
private:
    void SetUp(EffectType type);
    static const EffectInfo& GetInfo(EffectType type);
private:
    Object* m_follow = nullptr;//따라다닐 오브젝트(없으면 제자리)
};

