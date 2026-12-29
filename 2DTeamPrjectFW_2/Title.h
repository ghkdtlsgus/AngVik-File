#pragma once

#include "Scene.h"
#include "Object.h"
struct XY
{
	float X;
	float Y;
	float SaveX;
	float SaveY;
};
struct TEXT
{
	float X;
	float Y;
	float SaveX;
	float SaveY;
	int Setframe_X;
	int Setframe_Y;
};
struct character
{
	float X;
	float Y;
	int SetframeX;
	int SetframeY;
};
class Title : public Scene, public Object, public Singleton<Title>
{
private:
	typedef vector<XY> Vtitlexy; //지형,구름 벡터
	typedef vector<XY> ::iterator Vititlexy; // 지형,구름벡터이터
	typedef vector<Vtitlexy> VVtitlexy;
	typedef vector<Vtitlexy> ::iterator VVititlexy;

	typedef vector<TEXT> VTEXT; //텍스트
	typedef vector<TEXT> ::iterator ViTEXT; // 텍스트
private:
	//캐릭터 변수
	float Character_X;
	float Character_Y;
	//캐릭터 변수
	bool King;
	bool Kingonestart;
	bool Lancer;
	bool Lanceronestart;
	bool Shepherd;
	bool Shepherdonestart;
	bool Paladin;
	bool Paladinonestart;
	bool Bottler;
	bool Bottleronestart;
	bool Peasant;
	bool Peasantonestart;
	bool Random;
	bool Randomonestart;
	bool Back;
	bool Backonestart;
	// 벡터 선언 
	Vtitlexy vtitle;
	Vititlexy vititle;
	VVtitlexy vtitle_All;
	VVititlexy vititle_All;

	//스타트 담을 벡터
	Vtitlexy vStarttitle;
	//텍스트 담을 벡터
	VTEXT vText;
	ViTEXT viText;
	//스타트후 텍스트 담을 벡터
	VTEXT vStartText;
private:
	XY SetXY;
	XY Title_head;
	XY Title_headhind;
	XY Title_arrow;
	TEXT SetTEXT;
	int Texttimer;
	bool Start;
	bool Startonestart;
	bool Options;
	bool Optionsonestart;
	bool Exit;
	bool Exitonestart;
	bool StartClick;
	bool BackClick;
	int Title_arrow_body_fixsizeX;
	float Title_arrow_fixsizeX;
	float Title_arrow_fixsizeX_right;
	float Title_arrow_left;
	float Title_arrow_right;
	float MapSpeed;
	int savei;
	int savej;
	int savei4;
	int savej4;
	int savei5;
	int savej5;
	float Alpha;
	float StartAlpha;
	bool NowStart;
	bool NowMenu;
	bool Is_AlphaPlus;
	bool Is_StartAlphaPlus;
	int CharacterSelect;
public:
	enum CharacterCode
	{
		KING = 0,
		LANCER,
		SHEPHERD,
		PALADIN,
		BOTTLER,
		PEASANT,
	};
public:
	Title ();
	~Title ();

	void Init ();
	void Update ();
	void Render ();
	void arrowset ();
	void headarrowmove ();
	void Movearrow ();
	void Textmove ();
	void Cloudmove ();
	void Keyinput ();
	void _StartClick ();
	void _BackClick ();
	void Pushback_Text ( float X, float Y, int frameX, int frameY );
	void Renderchar ( bool character, int SetframeX );
	int GetCharacter() { return CharacterSelect; }
};

