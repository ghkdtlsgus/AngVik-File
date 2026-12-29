#pragma once
#include "Object.h"
#include "Item.h"
#include "Skeleton.h"
class Player : public Object,public Singleton<Player>
{
public:
	enum E_RenderState  //그리는상태
	{
		R_IDLE=0,ISJUMP,ISDOWN,ISDEAD
	};
	enum E_State   //상태
	{
		IDLE=0,ISINVENTORYON,ISATTACKED
	};
	enum E_HANDTYPE   //손에든 무기타입
	{
		NONE=0,SWORD,LANCE,WAND,BOOMERANG
	};
	enum E_MOVE
	{
		M_IDLE=0,M_RIGHT,M_LEFT
	};
	Player ();
	~Player ();

	virtual void Init();
	virtual void Update();
	virtual void Render();
public:
	void KeySettig();  //키 셋팅
	// void Collision(); //중력 ,점프, 충돌체크, 공격 , 사용안함
	void Shield();  //공격받았을 때 무적
	void FrameImageForHead();  //눈감는모션용
	void FrontAttackFrame();  //앞쪽 손 공격
	void BackAttackFrame();
	void FrontAttackSpriteRender();  //어택이미지 그려주기
	void BackAttackSpriteRender();
	void RenderStateMotionL();   //상태에따른 이미지 그려주기
	void RenderStateMotionR();
	void Jump();
	void MonsterJump();  //몬스터 밝고 점프
	void UpdateInGameWorld();
	void SetHandDegree();  //손 각도 설정
	void ProcessFloor(Collider collider);
	void Move();
private:
	DXSprite I_Body; //이미지_몸
	DXSprite I_Arm_Front;  //팔
	DXSprite I_Arm_Sword;  //검휘두르는 모션
	DXSprite I_Arm_Lance;
	DXSprite I_Arm_Wand;
	DXSprite I_Arm_Back;  //팔
	DXSprite I_Arm_B_Sword;  //검휘두르는 모션
	DXSprite I_Arm_B_Lance;
	DXSprite I_Arm_B_Wand;
	DXSprite I_Arm_F_RunArm; 
	DXSprite I_Arm_B_RunArm;

	DXSprite I_Jump; //점프중 몸
	DXSprite I_Down;

	E_RenderState e_RenderState;
	E_State e_State;
	E_MOVE e_Move;
	E_HANDTYPE FrontHandType;
	E_HANDTYPE BackHandType;

	Item* F_Weapon;
	Item* B_Weapon;
	Item* Armor;
	Item* Helmet;

	Skeleton skeleton;
	Skeleton skeleton2;
	Skeleton skeleton3;
	Skeleton skeleton4;
	Skeleton skeleton5;
	Skeleton skeleton6;
private:

	float Speed;   //플레이어 스피드
	float MoveX;
	float GravityPlus;  //중력가속도

	int RunFrameCount;  //달릴때 프레임 바꿔주기 위한 변수
	int RunFrameX;  
	int HeadFrameX;

	bool IsGravity;  //중력받고있는 중이냐 =떨어지는중이냐
	bool IsJumping; //점프중이냐
	int JumpCount;

	bool IsDown;  //아래키 누르고있냐?

	bool IsAttacked; //공격받았냐?
	bool IsShieldOn;  //쉴드켜져있냐?  렌더 깜빡임
	int ShieldTimeCount; 
	
	bool IsFrontAttack;  //앞의 손으로 공격하냐
	int FrontAttackFrameX;// 앞공격용 프레임 X
	bool IsBackAttack;
	int BackAttackFrameX;
	
	bool IsLeft;  //좌우 반전
	bool m_isSearchMode; // 탐색모드

	bool IsDead;  //죽었냐
	bool IsShieldTime;
	int Degree;
	int DegreeStart;  //점프 할때 각도변화를 위한 변수

	bool IsMonsterJump;  //몬스터 밟았냐
	int DieCount;
	bool m_isOnceInit;
	bool Devine;  //무적
public:     //Get  Set
	bool GetIsDown()
	{ if (e_RenderState == ISDOWN)return true;
	else return false;
	}
	void SetIsMonsterJump()
	{
		e_RenderState == ISJUMP;
		JumpCount = m_GravityAccel=0;
		// 점프 하는 순간
		IsMonsterJump = true;
		m_isFloor = false;
		// 점프 등속운동
		m_MoveY -= 1;
	}
	void SetState() { e_State = IDLE; }
	Item* GetF_Weapon() { return F_Weapon; }
	Item* GetB_Weapon() { return B_Weapon; }
	Item* GetArmor() { return Armor; }
	Item* GetHelmet() { return Helmet; }

	void SetF_Weapon(Item* IT) { F_Weapon = IT; }
	void SetB_Weapon(Item* IT) { B_Weapon = IT; }
	void SetArmor(Item* IT) { Armor = IT; }
	void SetHelmet(Item* IT) { Helmet = IT; }

	void SetF_HandType(int HandType) { FrontHandType = (E_HANDTYPE)HandType; }
	void SetB_HandType(int HandType) { BackHandType = (E_HANDTYPE)HandType; }

	float GetScreanX() { return m_ScreenX; }
	float GetScreanY() { return m_ScreenY; }
	
	void SetAttacked() { IsAttacked = true; }
	bool GetIsFrontAttack() { return IsFrontAttack; }
	bool GetIsBackAttack() { return IsBackAttack; }
	bool GetIsShieldTime() {return IsShieldTime;}

	void RenderInvetory (); // 찬욱코드

	Skeleton* GetSkeleton1() { return &skeleton; }
	Skeleton* GetSkeleton2() { return &skeleton2; }
	Skeleton* GetSkeleton3() { return &skeleton3; }
	Skeleton* GetSkeleton4() { return &skeleton4; }
	Skeleton* GetSkeleton5() { return &skeleton5; }
	Skeleton* GetSkeleton6() { return &skeleton6; }

	bool GetIsDead() { return IsDead; }
};

