#include "pch.h"
#include "DustData.h"

const DustInfo DUST_INFOS[] =
{
	{ "일반 먼지",     20.f,  24.f,     1.f,  1,    BrushType::NormalDust },
	// [TODO A-3] 빠른/무거운/분열 먼지 행 추가 (DustType 순서와 같게)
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