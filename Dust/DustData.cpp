#include "pch.h"
#include "DustData.h"

const DustInfo DUST_INFOS[] =
{
	{ "일반 먼지", 20.f, 24.f, 1.f, 1, L"Dust_Normal", 4},
	{ "빠른 먼지", 14.f, 60.f, 1.f, 1, L"Dust_Fast", 4},
	{ "무거운 먼지",34.f, 16.f, 3.f, 3, L"Dust_Heavy", 4},
	{ "분열 먼지", 26.f, 20.f, 1.f, 2, L"Dust_Splitter", 4, DustSkill::Split, 8.f },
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