#pragma once
#include "Object.h"
class Animator;

class Mop :
    public Object
{
public:
    Mop();
    void Update() override;
    void Render(HDC hdc) override;
    void OnCollisionStay(Collider* other) override;
private:
    bool m_holding = false;
    Animator* m_animator = nullptr;
};

