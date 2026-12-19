#pragma once
#include "Object.h"
class Dust;

class Stain :
    public Object
{
public:
    Stain();
    ~Stain() override;
    void Render(HDC hdc) override;
public:
    static Stain* Spawn(Vec2 pos, float size);//적이 쓸거
    static int GetAliveCount();
    static const vector<Stain*>& GetAll() { return s_all; }
    void Wipe();

    void OnCollisionStay(Collider* other) override;
    void OnTrappedDustGone() { m_trapped = nullptr; }
private:
    inline static vector<Stain*> s_all;
    Dust* m_trapped = nullptr;
};

