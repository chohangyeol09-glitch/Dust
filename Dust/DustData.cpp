#include "pch.h"
#include "DustData.h"

const DustInfo DUST_INFOS[] =
{
	{ "일반 먼지", 20.f, 25.f, 1.f, 1, BrushType::Black},
	{ "빠른 먼지", 15.f, 50.f, 1.f, 1, BrushType::Black},
	{ "대왕 먼지", 35.f, 15.f, 3.f, 2, BrushType::Black},
	{ "분열 먼지", 20.f, 25.f, 1.f, 2, BrushType::Black, DustSkill::Split, 5.f, DustType::Fast, 2}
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