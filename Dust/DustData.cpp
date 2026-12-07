#include "pch.h"
#include "DustData.h"

const DustInfo DUST_INFOS[] =
{
	//  이름            크기    속도     질량  점수   브러시
	{ "일반 먼지",     20.f,  24.f,     1.f,  1,    BrushType::NormalDust },
	{ "빠른 먼지",     14.f,  60.f,     1.f,  1,    BrushType::FastDust },
	{ "무거운 먼지",   34.f,  16.f,     3.f,  3,    BrushType::HeavyDust },
	//                                                                 효과               지연   자식 타입        자식 수
	{ "분열 먼지",     26.f,  20.f,     1.f,  2,    BrushType::SplitterDust, DustEffect::Split, 8.f, DustType::Fast, 3 },
	// 스프라이트 추가 예시 (텍스처 등록 후 마지막에 DustAnimInfo 추가):
	// { "일반 먼지", 20.f, 24.f, 1.f, 1, BrushType::NormalDust, DustEffect::None, 0.f, DustType::Normal, 0,
	//   { L"Dust_Normal", 0.f, 0.f, 32.f, 32.f, 4, 0.1f } },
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