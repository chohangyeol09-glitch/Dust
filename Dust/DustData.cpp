#include "pch.h"
#include "DustData.h"

const DustInfo DUST_INFOS[] =
{
	{ L"일반 먼지", 20.f, 24.f, 1.f, 1, L"Dust_Normal", 5},
	{ L"빠른 먼지", 13.f, 60.f, 0.6f, 1, L"Dust_Fast", 5},
	{ L"무거운 먼지", 30.f, 16.f, 4.f, 3, L"Dust_Heavy", 5},
	{ L"분열 먼지", 20.f, 20.f, 1.5f, 2, L"Dust_Split", 5, DustSkill::Split, 8.f },
	{ L"얼룩 먼지", 20.f, 22.f, 1.f, 2, L"Dust_Normal", 5, DustSkill::LeaveStain, 5.f },
	{ L"황금 먼지", 16.f, 80.f, 0.8f, 1, L"Dust_Golden", 5, DustSkill::None, 0.f, 10 },
	{ L"작은 분열 먼지", 14.f, 24.f, 1.f, 1, L"Dust_Split", 5 },
};

static_assert(std::size(DUST_INFOS) == (size_t)DustType::END,
	"DUST_INFOS에 안 들어간 먼지가 있음");

const DustInfo& DustData::GetInfo(DustType type)
{
	int index = (int)type;
	if (index < 0 || index >= (int)DustType::END)
		index = 0; 
	return DUST_INFOS[index];
}