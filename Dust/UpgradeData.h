#pragma once
class UpgradeData
{
public:
	static int GetCount();
	static const UpgradeNodeInfo& GetUpgradeInfo(int id);
};

