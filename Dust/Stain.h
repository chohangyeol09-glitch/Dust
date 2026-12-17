#pragma once
#include "Object.h"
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
private:
    inline static vector<Stain*> s_all;
};

