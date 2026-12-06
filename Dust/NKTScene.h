#pragma once
#include "Scene.h"
class NKTScene :
    public Scene
{
public:
    void Init() override;
protected:
    void OnUpdate() override;
    void OnRender(HDC hdc) override;
};

