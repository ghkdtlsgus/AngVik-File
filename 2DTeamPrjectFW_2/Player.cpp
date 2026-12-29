#include "stdafx.h"
#include "Player.h"

#include "Obstacle.h"

Player::Player ()	:
	m_isOnceInit(false),
	m_isSearchMode(false)
{
}


Player::~Player ()
{
}

void Player::Init()
{
	IsShieldTime = false;
	m_WorldX = 0;
	m_WorldY = 290;
	Degree =  DegreeStart=0;

	if (!m_isOnceInit)
	{
		m_Sprite = SPRITEMANAGER->InsertSpriteData ( "플레이어머리" );
		I_Body = *SPRITEMANAGER->FindSprite ( "플레이어몸" );
		I_Arm_Front = I_Arm_Back = *SPRITEMANAGER->FindSprite ( "플레이어팔" );
		I_Arm_Sword = I_Arm_B_Sword = *SPRITEMANAGER->FindSprite ( "플레이어팔_검" );
		I_Arm_Lance = I_Arm_B_Lance = *SPRITEMANAGER->FindSprite ( "플레이어팔_창" );
		I_Arm_Wand = I_Arm_B_Wand = *SPRITEMANAGER->FindSprite ( "플레이어팔_지팡이" );

		I_Jump = *SPRITEMANAGER->FindSprite ( "플레이어점프" );
		I_Down = *SPRITEMANAGER->FindSprite ( "플레이어다운" );
		I_Arm_F_RunArm = I_Arm_B_RunArm = *SPRITEMANAGER->FindSprite ( "플레이어달리기팔" );

		m_isOnceInit = true;
	}

	F_Weapon = B_Weapon = Helmet = Armor = nullptr;
	FrontHandType = BackHandType = NONE;
	m_Width = 25;
	m_Height = 50;
	Speed = 2.f;
	GravityPlus = ShieldTimeCount=0;
	m_Collider.Init(m_WorldX, m_WorldY, m_Width, m_Height);
	IsGravity = true;
	IsJumping = IsAttacked= IsDown=false;
	JumpCount = RunFrameCount= RunFrameX=0;
	MoveX = HeadFrameX= 0;
	m_isFloor = false;
	m_isJump = false;
	IsAttacked = false;
	IsMonsterJump = false;
	e_RenderState = R_IDLE;
	e_State = IDLE;
	e_Move = M_IDLE;
}

void Player::Update()
{
	if (e_RenderState == ISDEAD)
	{
		skeleton.Update();
		skeleton2.Update();
		skeleton3.Update();
		skeleton4.Update();
		skeleton5.Update();
		skeleton6.Update();
		if (DieCount + 2000 < GetTickCount ())
		{
			CAMERA->FadeOut ( 0.02f );
		}

		if (CAMERA->GetFadeAlpha () == 1.f)
		{
			SCENEMANAGER->ChangeScene ( "타이틀" );
		}
	}
	else
	{

		CAMERA->FadeIn ( 0.02f );
		KeySettig ();
		UpdateInGameWorld();
		FrameImageForHead();
		m_Collider.Update(m_WorldX, m_WorldY);
		if (KEYMANAGER->isOnceKeyDown('T'))
		{
			IsAttacked = true;
		}

		if (IsAttacked)
		{
			if (Devine)IsAttacked = false;
			if (!Devine)
			{
				//공격 받을때 뒤로물러나기 추가
				m_WorldX -= 5;
				m_WorldY -= 5;
				e_State = IDLE;
				IsShieldTime = true;
				if (Armor != nullptr)
				{
					SOUNDMANAGER->play("갑옷브레이크");
					Armor = nullptr;
					IsAttacked = false;
					vector <Item*>::iterator Iter = INVENTORY->GetInventory()->begin();
					for (; Iter != INVENTORY->GetInventory()->end(); Iter++)
					{
						if ((*Iter)->GetItemKind() == Item::E_ITEM_KIND::ITEM_ARMOR)
						{
							Armor = *Iter;
							Iter = INVENTORY->GetInventory()->erase(Iter);
							break;
						}
					}
				}
				else if (Helmet != nullptr)
				{
					SOUNDMANAGER->play("헬멧브레이크");
					Helmet = nullptr;
					IsAttacked = false;
					vector <Item*>::iterator Iter = INVENTORY->GetInventory()->begin();
					for (; Iter != INVENTORY->GetInventory()->end(); Iter++)
					{
						if ((*Iter)->GetItemKind() == Item::E_ITEM_KIND::ITEM_HELMET)
						{
							Helmet = *Iter;
							Iter = INVENTORY->GetInventory()->erase(Iter);
							break;
						}
					}
				}
				else
				{
					DieCount = GetTickCount();
					SOUNDMANAGER->play("갑옷브레이크");
					e_RenderState = ISDEAD;
					IsDead = true;
					skeleton.Init(SPRITEMANAGER->InsertSpriteData("플레이어해골몸"));
					skeleton2.Init(SPRITEMANAGER->InsertSpriteData("플레이어해골얼굴"));
					skeleton3.Init(SPRITEMANAGER->InsertSpriteData("플레이어해골뼈"));
					skeleton4.Init(SPRITEMANAGER->InsertSpriteData("플레이어해골뼈"));
					skeleton5.Init(SPRITEMANAGER->InsertSpriteData("플레이어해골뼈"));
					skeleton6.Init(SPRITEMANAGER->InsertSpriteData("플레이어해골뼈"));
					IsAttacked = false;
				}
			}
		}
		if (IsShieldTime)Shield();

		if (IsFrontAttack)
			FrontAttackFrame();
		if (IsBackAttack)
			BackAttackFrame();

		if (e_State == ISINVENTORYON)INVENTORY->Update();
		Move();
		SetHandDegree();
		if (F_Weapon != nullptr)
		{
			F_Weapon->Update();
			if (F_Weapon->GetAttackCount() <= 0)F_Weapon = nullptr;
		}
		if (B_Weapon != nullptr)
		{
			B_Weapon->Update();
			if (B_Weapon->GetAttackCount() <= 0)B_Weapon = nullptr;
		}
	}

	/////////////추가
	static DWORD time = -1;
	static int sourY;
	static bool isUp;

	if (!m_isSearchMode && e_RenderState == ISDOWN)
	{
		if (m_isSearchMode == false && time == -1)
			time = GetTickCount();

		if (time != -1 && time + 600 < GetTickCount())
		{
			time = -1;
			m_isSearchMode = true;
			sourY = CAMERA->GetWorldY();
		}
	}
	else
	{
		time = -1;
	}

	if (m_isSearchMode && KEYMANAGER->isStayKeyDown(VK_DOWN) && !isUp)
	{
		CAMERA->LinkObject(NULL);
		CAMERA->MoveCamera(0, 5);
	}
	if (!isUp && m_isSearchMode && !KEYMANAGER->isStayKeyDown(VK_DOWN))
	{
		isUp = true;
	}

	if ((int)CAMERA->GetWorldY() <= sourY &&
		m_isSearchMode)
	{
		isUp = false;
		m_isSearchMode = false;
		CAMERA->LinkObject(this);
	}
	if (isUp)
	{
		CAMERA->MoveCamera(0, -5);
	}
}

void Player::Render()
{
	CAMERA->WorldToScreen(this);
	if (e_RenderState == ISDEAD)
	{
		skeleton.Render();
		skeleton2.Render();
		skeleton3.Render();
		skeleton4.Render();
		skeleton5.Render();
		skeleton6.Render();
	}
	else
	{
		if (!IsShieldOn)
		{
			if (IsLeft)
				RenderStateMotionL();
			else RenderStateMotionR();
			m_Collider.Render();
		}
	}

}

void Player::KeySettig()
{
	if (e_State != ISINVENTORYON)
	{
		if (KEYMANAGER->isStayKeyDown(VK_RIGHT))
		{
			e_Move = M_RIGHT;
			IsLeft = false;
			if (e_RenderState != ISDOWN)
			{
				if (e_RenderState == R_IDLE)
				{
					RunFrameCount++;
					if (RunFrameCount % 8 == 0)RunFrameX++;
					if (RunFrameX >= 6)RunFrameX = 1;
					I_Body.SetFrameX(RunFrameX);
				}
				if (Speed < 3.3)Speed += 0.1f;
				m_MoveX += Speed;
			}
		}
		if (KEYMANAGER->isStayKeyDown(VK_LEFT))
		{
			e_Move = M_LEFT;
			IsLeft = true;
			if (e_RenderState != ISDOWN)
			{
				if (e_RenderState == R_IDLE)
				{
					RunFrameCount++;
					if (RunFrameCount % 8 == 0)RunFrameX++;
					if (RunFrameX >= 6)RunFrameX = 1;
					I_Body.SetFrameX(RunFrameX);
				}
				if (Speed < 3.3)Speed += 0.1f;
				m_MoveX -= Speed;
			}
		}
		if (e_RenderState == R_IDLE || e_RenderState == ISDOWN)
		{
			if (KEYMANAGER->isStayKeyDown(VK_DOWN))
			{
				e_RenderState = ISDOWN;
			}
			if (KEYMANAGER->isOnceKeyUp(VK_DOWN))e_RenderState = R_IDLE;
		}
	}
			if (KEYMANAGER->isOnceKeyUp(VK_LEFT))
			{
				Speed = 2.f;
				e_Move = M_IDLE;
				RunFrameX = 0;
				I_Body.SetFrameX(RunFrameX);
			}
			if (KEYMANAGER->isOnceKeyUp(VK_RIGHT))
			{
				Speed = 2.f;
				e_Move = M_IDLE;
				RunFrameX = 0;
				I_Body.SetFrameX(RunFrameX);
			}
	if (e_RenderState == R_IDLE)  //기본상태일때 점프
		if(m_isFloor&&e_State != ISINVENTORYON)
	if (KEYMANAGER->isOnceKeyDown('S'))
	{	
		SOUNDMANAGER->play("플레이어점프");
		e_RenderState = ISJUMP;
		JumpCount = 0;
		// 점프 하는 순간
		m_isJump = true;
		m_isFloor = false;
		// 점프 등속운동
		m_MoveY = -1;
	}
	if (e_RenderState == ISJUMP)
	{
		if (IsMonsterJump)MonsterJump();
		if(m_isJump)
		Jump();
	}
	if (e_State != ISINVENTORYON)  //인벤토리상태가 아닐때 공격가능
	{
		if (KEYMANAGER->isOnceKeyDown('D') && !IsBackAttack)
		{
			IsFrontAttack = true;
		}
		if (KEYMANAGER->isOnceKeyDown('A') && !IsFrontAttack)
		{
			IsBackAttack = true;
		}
	}
	if (e_RenderState == R_IDLE) //기본상태일떄 인벤토리에 들어갈 수 있다
	{
		if (KEYMANAGER->isOnceKeyDown(VK_SPACE))
		{
			SOUNDMANAGER->play("메뉴오픈");
			if (INVENTORY->GetMenu() == Inventory::E_MENU::OFF)
			{
				INVENTORY->SetSelectSize();
				INVENTORY->SetMenu(Inventory::E_MENU::MAIN);
				e_State = ISINVENTORYON;
				I_Body.SetFrameX(0);
			}
			else
			{
				INVENTORY->SetMenu(Inventory::E_MENU::OFF);
				e_State = IDLE;
			}
		}
	}
	if (KEYMANAGER->isOnceKeyDown('H'))
	{
		if (!Devine)Devine = true;
		else Devine = false;
	}
	

}



void Player::Shield()
{
	ShieldTimeCount++;
	if (ShieldTimeCount % 8 == 0) IsShieldOn = true;
	else if (ShieldTimeCount % 4 == 0)IsShieldOn = false;

	if (ShieldTimeCount > 60)
	{
		IsShieldTime = false;
		IsShieldOn = false;
		ShieldTimeCount = 0;
	}
}

void Player::FrameImageForHead()
{
	HeadFrameX++;
	if (HeadFrameX > 100)m_Sprite.SetFrameX(1);
	if (HeadFrameX > 120)
	{
		m_Sprite.SetFrameX(0);
		HeadFrameX = 0;
	}
}

void Player::FrontAttackFrame()
{
	if (F_Weapon != nullptr)
	{
		switch (F_Weapon->GetItemElementToEnum())
		{
		case Item::E_ITEM_ELEMENT::ITEM_IRON:
			FrontHandType = LANCE;
			break;
		case Item::E_ITEM_ELEMENT::ITEM_ICE:
			FrontHandType = BOOMERANG;
			break;
		case Item::E_ITEM_ELEMENT::ITEM_GOLD:
			FrontHandType = SWORD;
			break;
		case Item::E_ITEM_ELEMENT::ITEM_SHEEP:
			FrontHandType = WAND;
			break;
		}
	}
	else FrontHandType = NONE;
	switch (FrontHandType)
	{
	case NONE:
		FrontAttackFrameX++;
		if (FrontAttackFrameX == I_Arm_Front.GetMaxFrameX())
		{
			I_Arm_Front.SetFrameX(0);
			FrontAttackFrameX=0;
			IsFrontAttack = false;
			break;
		}
		I_Arm_Front.SetFrameX(FrontAttackFrameX);
		break;
	case SWORD:
		FrontAttackFrameX++;
		//F_Weapon->SetHeight(F_Weapon->GetWidth());
		if (!IsLeft)
			F_Weapon->GetSprite()->Rotate(-120 + FrontAttackFrameX * 20);
		else F_Weapon->GetSprite()->Rotate(-30+FrontAttackFrameX * 20);
		if (FrontAttackFrameX == I_Arm_Sword.GetMaxFrameX())
		{
			SOUNDMANAGER->play("무기휘두를때");
			I_Arm_Sword.SetFrameX(0);
			FrontAttackFrameX = 0;
			IsFrontAttack = false;
			break;
		}
		I_Arm_Sword.SetFrameX(FrontAttackFrameX);
		break;
	case LANCE: case BOOMERANG:
		FrontAttackFrameX++;
		if (FrontAttackFrameX == I_Arm_Lance.GetMaxFrameX())
		{
			SOUNDMANAGER->play("무기휘두를때");
			I_Arm_Lance.SetFrameX(0);
			FrontAttackFrameX = 0;
			IsFrontAttack = false;

			if (F_Weapon->GetItemElementToEnum() == Item::E_ITEM_ELEMENT::ITEM_IRON)
				F_Weapon->SetThrowLance(true);
			else if (F_Weapon->GetItemElementToEnum() == Item::E_ITEM_ELEMENT::ITEM_ICE)F_Weapon->SetThrowBoomerang(true);
			if (IsLeft)
			{
				F_Weapon->SetThrowLeft(true);
				F_Weapon->GetSprite()->Rotate(180);
			}
			else
			{
				F_Weapon->SetThrowLeft(false);
				F_Weapon->GetSprite()->Rotate(0);
			}
			
			F_Weapon->SetWorldY(F_Weapon->GetWorldY() - 20);
			F_Weapon->SetDestroy(false);
			ITEMMANAGER->GetItemList()->push_back(F_Weapon);
			F_Weapon = nullptr;
			break;
		}
		I_Arm_Lance.SetFrameX(FrontAttackFrameX);
		break;
	case WAND:
		FrontAttackFrameX++;
		if (FrontAttackFrameX == I_Arm_Wand.GetMaxFrameX())
		{
			SOUNDMANAGER->play("지팡이공격");
			F_Weapon->SetAttackCount();
			ITEMMANAGER->MakeSheep(IsLeft);
			I_Arm_Wand.SetFrameX(0);
			FrontAttackFrameX = 0;
			IsFrontAttack = false;
			break;
		}
		I_Arm_Wand.SetFrameX(FrontAttackFrameX);
		break;
	}
}

void Player::BackAttackFrame()
{
	if (B_Weapon != nullptr)
	{
		if (B_Weapon->GetAttackCount() <= 0)
		{
			B_Weapon = nullptr;
			BackHandType = NONE;
		}
		else
			switch (B_Weapon->GetItemElementToEnum())
			{
			case Item::E_ITEM_ELEMENT::ITEM_IRON:
				BackHandType = LANCE;
				break;
			case Item::E_ITEM_ELEMENT::ITEM_ICE:
				BackHandType = BOOMERANG;
				break;
			case Item::E_ITEM_ELEMENT::ITEM_GOLD:
				BackHandType = SWORD;
				break;
			case Item::E_ITEM_ELEMENT::ITEM_SHEEP:
				BackHandType = WAND;
				break;
			}
	}
	else BackHandType = NONE;
	switch (BackHandType)
	{
	case NONE:
		BackAttackFrameX++;
		if (BackAttackFrameX == I_Arm_Back.GetMaxFrameX())
		{
			I_Arm_Back.SetFrameX(0);
			BackAttackFrameX = 0;
			IsBackAttack = false;
			break;
		}
		I_Arm_Back.SetFrameX(BackAttackFrameX);
		break;
	case SWORD:
		//B_Weapon->GetCollider().Update(B_Weapon->GetWidth(), B_Weapon->GetWidth());
		BackAttackFrameX++;
		if(!IsLeft)
		B_Weapon->GetSprite()->Rotate( -90+FrontAttackFrameX * 20);
		else B_Weapon->GetSprite()->Rotate( FrontAttackFrameX * 20);
		if (BackAttackFrameX == I_Arm_B_Sword.GetMaxFrameX())
		{
			SOUNDMANAGER->play("무기휘두를때");
			I_Arm_B_Sword.SetFrameX(0);
			BackAttackFrameX = 0;
			IsBackAttack = false;
			break;
		}
		I_Arm_B_Sword.SetFrameX(BackAttackFrameX);
		break;
	case LANCE: case BOOMERANG:
		BackAttackFrameX++;
		if (BackAttackFrameX == I_Arm_B_Lance.GetMaxFrameX())
		{
			SOUNDMANAGER->play("무기휘두를때");

			I_Arm_B_Lance.SetFrameX(0);
			BackAttackFrameX = 0;
			IsBackAttack = false;
			if (B_Weapon->GetItemElementToEnum() == Item::E_ITEM_ELEMENT::ITEM_IRON)
				B_Weapon->SetThrowLance(true);
			else if (B_Weapon->GetItemElementToEnum() == Item::E_ITEM_ELEMENT::ITEM_ICE)B_Weapon->SetThrowBoomerang(true);
			if (IsLeft)
			{
				B_Weapon->SetThrowLeft(true);
				B_Weapon->GetSprite()->Rotate(180);
			}
			else
			{
				B_Weapon->SetThrowLeft(false);
				B_Weapon->GetSprite()->Rotate(0);
			}
			B_Weapon->SetWorldY(B_Weapon->GetWorldY() - 20);
			B_Weapon->SetDestroy(false);
			ITEMMANAGER->GetItemList()->push_back(B_Weapon);
			B_Weapon = nullptr;
			break;
		}
		I_Arm_B_Lance.SetFrameX(BackAttackFrameX);
		break;
	case WAND:
		BackAttackFrameX++;
		if (BackAttackFrameX == I_Arm_B_Wand.GetMaxFrameX())
		{
			SOUNDMANAGER->play("지팡이공격");
			ITEMMANAGER->MakeSheep(IsLeft);
			B_Weapon->SetAttackCount();
			I_Arm_B_Wand.SetFrameX(0);
			BackAttackFrameX = 0;
			IsBackAttack = false;
			break;
		}
		I_Arm_B_Wand.SetFrameX(BackAttackFrameX);
		break;
	}
}

void Player::FrontAttackSpriteRender()
{
	if(!IsLeft)
	{
	if (IsFrontAttack)
	{
		switch (FrontHandType)
		{
		case NONE:
			if (e_RenderState == ISDOWN)I_Arm_Front.Render(m_ScreenX - 5, m_ScreenY + m_Height / 3 + 10);
			else I_Arm_Front.Render(m_ScreenX - 10, m_ScreenY + 14);
			break;
		case SWORD:
			if (e_RenderState == ISDOWN)I_Arm_Sword.Render(m_ScreenX - 25, m_ScreenY + m_Height / 3 - 4);
			else I_Arm_Sword.Render(m_ScreenX - 30, m_ScreenY);
			break;
		case LANCE: case BOOMERANG:
			if (e_RenderState == ISDOWN)I_Arm_Lance.Render(m_ScreenX - 8, m_ScreenY + m_Height / 3 - 6);
			else I_Arm_Lance.Render(m_ScreenX - 13, m_ScreenY - 2);
			break;
		case WAND:
			if (e_RenderState == ISDOWN)I_Arm_Wand.Render(m_ScreenX - 2, m_ScreenY + m_Height / 3 - 16);
			else I_Arm_Wand.Render(m_ScreenX - 7, m_ScreenY - 12);
			break;
		}
	}
	else if(e_RenderState == ISDOWN)I_Arm_Front.Render(m_ScreenX - 5, m_ScreenY + m_Height / 3 + 10);
	else
	{
		if (e_Move == M_RIGHT&&e_RenderState != ISJUMP)
			I_Arm_F_RunArm.Render(m_ScreenX -8, m_ScreenY + 12);
		else
		I_Arm_Front.Render(m_ScreenX - 11, m_ScreenY + 13);
	}
	}
	else
	{
		if (IsFrontAttack)
		{
		switch (FrontHandType)
		{
		case NONE:
			if (e_RenderState == ISDOWN)I_Arm_Front.Render(m_ScreenX -7, m_ScreenY + m_Height / 3 + 10);
			else I_Arm_Front.Render(m_ScreenX -2, m_ScreenY + 14);
			break;
		case SWORD:
			if (e_RenderState == ISDOWN)I_Arm_Sword.Render(m_ScreenX -22, m_ScreenY + m_Height / 3 - 4);
			else I_Arm_Sword.Render(m_ScreenX - 17, m_ScreenY);
			break;
		case LANCE: case BOOMERANG:
			if (e_RenderState == ISDOWN)I_Arm_Lance.Render(m_ScreenX -21, m_ScreenY + m_Height / 3 - 6);
			else I_Arm_Lance.Render(m_ScreenX -16, m_ScreenY - 2);
			break;
		case WAND:
			if (e_RenderState == ISDOWN)I_Arm_Wand.Render(m_ScreenX -8, m_ScreenY + m_Height / 3 - 16);
			else I_Arm_Wand.Render(m_ScreenX -3, m_ScreenY - 12);
			break;
		}
	}
	else if (e_RenderState == ISDOWN)I_Arm_Front.Render(m_ScreenX -7, m_ScreenY + m_Height / 3 + 10);
	else
	{
		if (e_Move == M_LEFT&&e_RenderState !=ISJUMP)
			I_Arm_F_RunArm.Render(m_ScreenX -2, m_ScreenY + 12);
		else
		I_Arm_Front.Render(m_ScreenX-1 , m_ScreenY + 12);
	}
	}
}

void Player::BackAttackSpriteRender()
{
	if (!IsLeft)
	{
		if (IsBackAttack)
		{
			switch (BackHandType)
			{
			case NONE:
				if (e_RenderState==ISDOWN)I_Arm_Back.Render(m_ScreenX +5, m_ScreenY + m_Height / 3 + 10);
				else I_Arm_Back.Render(m_ScreenX - 2, m_ScreenY + 14);
				break;
			case SWORD:
				if (e_RenderState == ISDOWN)I_Arm_B_Sword.Render(m_ScreenX - 15, m_ScreenY + m_Height / 3 - 4);
				else I_Arm_B_Sword.Render(m_ScreenX - 22, m_ScreenY);
				break;
			case LANCE: case BOOMERANG:
				if (e_RenderState == ISDOWN)I_Arm_B_Lance.Render(m_ScreenX - 3, m_ScreenY + m_Height / 3 - 6);
				else I_Arm_B_Lance.Render(m_ScreenX - 10, m_ScreenY - 2);
				break;
			case WAND:
				if (e_RenderState == ISDOWN)I_Arm_B_Wand.Render(m_ScreenX +4, m_ScreenY + m_Height / 3 - 16);
				else I_Arm_B_Wand.Render(m_ScreenX - 3, m_ScreenY - 12);
				break;
			}
		}
		else if  (e_RenderState == ISDOWN)I_Arm_Back.Render(m_ScreenX +12, m_ScreenY + m_Height / 3 + 10);
		else
		{
			if (e_Move == M_RIGHT&&e_RenderState != ISJUMP)
				I_Arm_B_RunArm.Render(m_ScreenX-2, m_ScreenY + 12);
			else
			I_Arm_Back.Render(m_ScreenX+3, m_ScreenY + 12);
		}
	}
	else
	{
		if (IsBackAttack)
		{
			switch (BackHandType)
			{
			case NONE:
				if (e_RenderState == ISDOWN)I_Arm_Back.Render(m_ScreenX - 23, m_ScreenY + m_Height / 3 + 10);
				else I_Arm_Back.Render(m_ScreenX - 14, m_ScreenY + 14);
				break;
			case SWORD:
				if  (e_RenderState == ISDOWN)I_Arm_B_Sword.Render(m_ScreenX - 34, m_ScreenY + m_Height / 3 - 4);
				else I_Arm_B_Sword.Render(m_ScreenX - 25, m_ScreenY);
				break;
			case LANCE: case BOOMERANG:
				if (e_RenderState == ISDOWN)I_Arm_B_Lance.Render(m_ScreenX - 33, m_ScreenY + m_Height / 3 - 6);
				else I_Arm_B_Lance.Render(m_ScreenX - 24, m_ScreenY - 2);
				break;
			case WAND:
				if (e_RenderState == ISDOWN)I_Arm_B_Wand.Render(m_ScreenX - 20, m_ScreenY + m_Height / 3 - 16);
				else I_Arm_B_Wand.Render(m_ScreenX - 11, m_ScreenY - 12);
				break;
			}
		}
		else if (e_RenderState == ISDOWN)I_Arm_Back.Render(m_ScreenX -23, m_ScreenY + m_Height / 3 + 10);
		else
		{
			if (e_Move == M_LEFT&&e_RenderState != ISJUMP)
				I_Arm_B_RunArm.Render(m_ScreenX -9, m_ScreenY + 12);
			else
			I_Arm_Back.Render(m_ScreenX - 14, m_ScreenY + 12);
		}
	}
}

void Player::RenderStateMotionL()
{
	I_Arm_Wand.Flip();
	I_Arm_Sword.Flip();
	I_Arm_Lance.Flip();
	I_Arm_B_Wand.Flip();
	I_Arm_B_Sword.Flip();
	I_Arm_B_Lance.Flip();
	if (e_RenderState == ISDOWN)
	{
		if (B_Weapon != nullptr)
		{
			B_Weapon->GetSprite()->SetCenterOffset((int)(B_Weapon->GetSprite()->GetWidth() / 2) - 30, 0);
			if (!IsBackAttack)
			B_Weapon->GetSprite()->Rotate(-Degree + 70);
			B_Weapon->GetSprite()->Flip();
			B_Weapon->SetWorldX(m_WorldX - 95);
			B_Weapon->SetWorldY(m_WorldY + 25 + m_Width / 2);
			B_Weapon->Render();
		}
		I_Arm_Back.Flip();
		BackAttackSpriteRender();
		I_Down.Flip();
		I_Down.Render(m_ScreenX - 13, m_ScreenY + m_Height / 3);
		if (Armor != nullptr)
		{
			Armor->GetSprite()->Flip();
			Armor->SetWorldX(m_WorldX - 10);
			Armor->SetWorldY(m_WorldY + m_Height / 3 + 10);
			Armor->Render();
		}
		m_Sprite.Flip();
		m_Sprite.Render(m_ScreenX - 10, m_ScreenY + m_Height / 3);
		if (Helmet != nullptr)
		{
			Helmet->GetSprite()->Flip();
			Helmet->SetWorldX(m_WorldX - 15);
			Helmet->SetWorldY(m_WorldY + m_Height / 3 - 10);
			Helmet->Render();
		}
		I_Arm_Front.Flip();
		if (F_Weapon != nullptr )
		{
			F_Weapon->GetSprite()->SetCenterOffset((int)(F_Weapon->GetSprite()->GetWidth() / 2) - 30, 0);
			if (!IsFrontAttack)
				F_Weapon->GetSprite()->Rotate(-Degree+30 );
			F_Weapon->GetSprite()->Flip();
			F_Weapon->SetWorldX(m_WorldX - 70);
			F_Weapon->SetWorldY(m_WorldY + 22+m_Width/2);
			F_Weapon->Render();
		}
		FrontAttackSpriteRender();
	}
	else
	{
		if (B_Weapon != nullptr)
		{
			B_Weapon->GetSprite()->SetCenterOffset((int)(B_Weapon->GetSprite()->GetWidth() / 2)-30,  0);
			if (!IsBackAttack)
			B_Weapon->GetSprite()->Rotate(-Degree+70 );
			B_Weapon->GetSprite()->Flip();
			B_Weapon->SetWorldX(m_WorldX - 85);
			B_Weapon->SetWorldY(m_WorldY+25 );

			B_Weapon->Render();
		}
		I_Arm_Back.Flip();
		BackAttackSpriteRender();
		if (e_RenderState == ISJUMP)
		{
			I_Jump.Flip();
			I_Jump.Render(m_ScreenX + 1, m_ScreenY + 15);
		}
		else
		{
			I_Body.Flip();
			I_Body.Render(m_ScreenX + 1, m_ScreenY + 15);
		}
		if (Armor != nullptr)
		{
			Armor->GetSprite()->Flip();
			Armor->SetWorldX(m_WorldX - 5);
			Armor->SetWorldY(m_WorldY + 15);
			Armor->Render();
		}
		m_Sprite.Flip();
		m_Sprite.Render(m_ScreenX, m_ScreenY);
		if (Helmet != nullptr)
		{
			Helmet->GetSprite()->Flip();
			Helmet->SetWorldX(m_WorldX - 5);
			Helmet->SetWorldY(m_WorldY - 10);
			Helmet->Render();
		}
		I_Arm_Front.Flip();
		if (F_Weapon != nullptr)
		{
			F_Weapon->GetSprite()->SetCenterOffset((int)(F_Weapon->GetSprite()->GetWidth() / 2)-30, 0);
			if (!IsFrontAttack)
			F_Weapon->GetSprite()->Rotate(-Degree+30 );
			F_Weapon->GetSprite()->Flip();
			F_Weapon->SetWorldX(m_WorldX - 65);
			F_Weapon->SetWorldY(m_WorldY+20 );
			F_Weapon->Render();
		}
		FrontAttackSpriteRender();
	}
}

void Player::RenderStateMotionR()
{
	if (e_RenderState == ISDOWN)
	{
		if (B_Weapon != nullptr )
		{
				B_Weapon->GetSprite()->SetCenterOffset(-(int)(B_Weapon->GetSprite()->GetWidth() / 2) + 30, 0);
			if (!IsBackAttack)
			{
				B_Weapon->GetSprite()->Rotate(-Degree - 50);
			}
			B_Weapon->SetWorldX(m_WorldX);
			B_Weapon->SetWorldY(m_WorldY + 20 + m_Height / 3);
			B_Weapon->Render();
		}
		BackAttackSpriteRender();
		I_Down.Render(m_ScreenX, m_ScreenY + m_Height / 3);
		if (Armor != nullptr)
		{
			Armor->SetWorldX(m_WorldX);
			Armor->SetWorldY(m_WorldY + m_Height / 3 + 10);
			Armor->Render();
		}
		m_Sprite.Render(m_ScreenX + 10, m_ScreenY + m_Height / 3);
		if (Helmet != nullptr)
		{
			Helmet->SetWorldX(m_WorldX + 4);
			Helmet->SetWorldY(m_WorldY + m_Height / 3 - 10);
			Helmet->Render();
		}
		if (F_Weapon != nullptr)
		{
			F_Weapon->GetSprite()->SetCenterOffset(-(int)(F_Weapon->GetSprite()->GetWidth() / 2) + 30, 0);
			if (!IsFrontAttack)
			{
				F_Weapon->GetSprite()->Rotate(-Degree - 30);
			}
			F_Weapon->SetWorldX(m_WorldX-20);
			F_Weapon->SetWorldY(m_WorldY + 20 + m_Height / 3);
			F_Weapon->Render();
		}
		FrontAttackSpriteRender();
	}
	else
	{
		if (B_Weapon != nullptr)
		{
			B_Weapon->GetSprite()->SetCenterOffset(-(int)(B_Weapon->GetSprite()->GetWidth() / 2) + 30, 0);
			if (!IsBackAttack)
			{
				B_Weapon->GetSprite()->Rotate(-Degree - 50);
			}
			B_Weapon->SetWorldX(m_WorldX );
			B_Weapon->SetWorldY(m_WorldY + 20);
			B_Weapon->Render();
		}
		BackAttackSpriteRender();
		if (e_RenderState==ISJUMP)
		{
			I_Jump.Render(m_ScreenX - 12, m_ScreenY + 15);
		}
		else
		{
			I_Body.Render(m_ScreenX - 12, m_ScreenY + 15);
		}
		if (Armor != nullptr)
		{
			Armor->SetWorldX(m_WorldX - 5);
			Armor->SetWorldY(m_WorldY + 15);
			Armor->Render();
		}
		m_Sprite.Render(m_ScreenX, m_ScreenY);
		if (Helmet != nullptr)
		{
			Helmet->SetWorldX(m_WorldX - 7);
			Helmet->SetWorldY(m_WorldY - 10);
			Helmet->Render();
		}
		if (F_Weapon != nullptr)
		{
			F_Weapon->GetSprite()->SetCenterOffset(-(int)(F_Weapon->GetSprite()->GetWidth() / 2) + 30, 0);
			if (!IsFrontAttack)
			{
				F_Weapon->GetSprite()->Rotate(-Degree - 30);
			}
			F_Weapon->SetWorldX(m_WorldX - 27);
			F_Weapon->SetWorldY(m_WorldY + 23);
			F_Weapon->Render();
		}
		FrontAttackSpriteRender();
	}
}


void Player::Jump()
{
	m_MoveY = -8;
	m_isJump = false;
}

void Player::MonsterJump()
{
	m_MoveY = -4;
	IsMonsterJump = false;
}

void Player::UpdateInGameWorld()
{
	// 게임 세계에서 오브젝트는 바닥에 있지 않는 이상 그 어떤 상황에서든 중력을 작용 받는다.
	if (!m_isFloor)
	{
		m_GravityAccel += GRAVITY/4;
		//m_GravityAccel += m_GravityAccel / 20;
		m_MoveY += m_GravityAccel;

		// 중력가속도 제한
		if (m_MoveY > MAX_GRAVITY_ACCEL)
			m_MoveY = MAX_GRAVITY_ACCEL;

		if (m_MoveY >0)I_Jump.SetFrameX(1);
		else 	I_Jump.SetFrameX(0);
	}


	//// 컬라이더 갱신 (중력 값을 적용 받았기 때문에 컬라이더도 가상으로 이동)
	m_Collider.Update(m_WorldX + m_MoveX, m_WorldY + m_MoveY);


	bool isFloor = false;
	list<Collider>* terrainList = TERRAIN->GetTerrainCollider();
	for (list<Obstacle>::iterator iter = STAGE->m_ObstacleList.begin ();
		iter != STAGE->m_ObstacleList.end ();
		++iter)
	{
		(*iter).Update();
		if (!(*iter).IsColl())continue;
		// 나뭇가지와
		if (m_Collider.RectOnRect ( ( *iter ).GetCollider () ) && (*iter).isTree)
		{
			// 바닥 처리
			ProcessFloor ( ( *iter ).GetCollider () );
			if (e_RenderState == ISJUMP&&e_RenderState != ISDEAD)e_RenderState = R_IDLE;
			isFloor = true;
		}

		if (m_Collider.RectInRect ( ( *iter ).GetCollider () ) && !( *iter ).IsExist () && !(*iter).isTree)
		{
			// 바닥 처리
			if(!IsShieldTime)
			IsAttacked = true;
		}
	}


	for (list<Collider>::iterator iter = terrainList->begin();
		iter != terrainList->end();
		++iter)
	{
		// 클리핑
		if (abs ( getDistance ( ( *iter ).GetCenterX (), ( *iter ).GetCenterY (), m_WorldX, m_WorldY ) )
		> WIN_WIDTH)
		{
			continue;
		}

		// 자기 자신은 충돌에서 제외
		// 바닥하고 충돌하면
		if ((*iter).GetColor() == Collider::COLOR_GREEN)
		{
			if (m_Collider.RectOnRect(*iter))
			{
				if (PLAYER->GetCollider().GetBottom() <= m_Collider.GetBottom() &&
					m_MoveY > 0)
				{// 바닥 처리
					ProcessFloor(*iter);
					//SOUNDMANAGER->play("플레이어착ssss지");
					if (e_RenderState == ISJUMP&&e_RenderState != ISDEAD)e_RenderState = R_IDLE;
					isFloor = true;
				}
			}
		}

		// 바닥 선형 충돌
		if ((*iter).GetColor() == Collider::COLOR_BLUE)
		{

			if ((*iter).LineInRect(m_Collider) && m_MoveY > 0)
			{
				// 선형 보간 
				float px1 = ( *iter ).GetPointX1 ();
				float px2 = ( *iter ).GetPointX2 ();
				float py1 = ( *iter ).GetPointY1 ();
				float py2 = ( *iter ).GetPointY2 ();
				float height = ( *iter ).GetPointY2 () - ( *iter ).GetPointY1 ();
				float width = ( *iter ).GetPointX2 () - ( *iter ).GetPointX1 ();
				ProcessFloor ( *iter );
				m_WorldY = py1 + ( ( ( m_WorldX - px1 ) / ( px2 - px1 ) ) * height );
				m_WorldY -= m_Collider.GetHeight ();
				isFloor = true;
				if (e_RenderState == ISJUMP&&e_RenderState != ISDEAD)e_RenderState = R_IDLE;
			}
		}
		// 측면과 충돌할 때
		if ((*iter).GetColor() == Collider::COLOR_RED)
		{

			// 아래 벽과 충돌할 때
			if (PLAYER->GetCollider().GetLeft() < (*iter).GetRight() && PLAYER->GetCollider().GetRight() > (*iter).GetLeft()
				&& PLAYER->GetCollider().GetTop() < (*iter).GetBottom() && PLAYER->GetCollider().GetBottom() > (*iter).GetTop())
			{
				// 아래 벽과 충돌하면
				if (PLAYER->GetCollider().GetBottom() > (*iter).GetBottom() && PLAYER->GetCollider().GetTop() <= (*iter).GetBottom())
				{
					m_MoveY = 0;
					m_isJump = false;
				}
			}
			// 측면과 충돌하면
			if (m_Collider.RectInRect(*iter))
			{
				m_MoveX = 0;
			}
		}

	}

	// 물 충돌
	Collider collider[2];
	collider[0].InitLine(4324, 976, 4887, 877);
	collider[1].InitLine(4887, 875, 5207, 982);

	for (int i = 0; i < 2; ++i)
	{
		if (collider[i].LineInRect(PLAYER->GetCollider()))
		{
			m_MoveX += 2;
		}
	}
	// 화면 밖에 나가면
	if (m_Collider.GetLeft () < 0)
		m_MoveX = 0;
	if (m_Collider.GetRight () > CAMERA->GetWorldWidth ())
		m_MoveX = 0;


	// 바닥에 있지 않다면 공중에 있는 것이므로 낙하함.
	if (!isFloor)
	{
		m_isFloor = false;
	}
}

void Player::ProcessFloor(Collider collider)
{
	// 바닥위에 있다는 것을 처리
	m_isFloor = true;
	// 중력 가속도 초기화
	m_GravityAccel = 0;
	// 오브젝트 위치 조정
	m_WorldY = collider.GetTop() - m_Collider.GetHeight();
	m_MoveY = 0;
}
void Player::Move()
{
	m_WorldX += m_MoveX;
	m_WorldY += m_MoveY;

	m_MoveX = 0;
}
void Player::SetHandDegree()
{
	static bool Left=false;
	static int DegreeCount = 0;
	static int RunFrameArm = 0;
	if (e_RenderState == ISJUMP&&m_GravityAccel>=7)
	{
		if (IsLeft)
			DegreeStart = -30;
		else
			DegreeStart = 30;
	}

		else if (e_Move == M_RIGHT || e_Move == M_IDLE)
		{
			if (I_Arm_F_RunArm.GetFrameX() / 2 == 0)
				DegreeStart = -10;
			else DegreeStart = 10;
		}
		else if (e_Move == M_LEFT)
		{
			if (I_Arm_F_RunArm.GetFrameX() / 2 == 0)
				DegreeStart = 10;
			else DegreeStart = -0;
		}

		if (Left)
		{
			DegreeCount += 2;
			Degree = DegreeStart + DegreeCount / 10;
			if (DegreeCount > 150)Left = false;
		}
		else
		{
			DegreeCount -= 2;
			Degree = DegreeStart + DegreeCount / 10;
			if (DegreeCount < 0)Left = true;
		}

			switch (e_Move)
			{
			case M_IDLE:
				RunFrameArm = 0;
				if (!IsLeft)
				{
					I_Arm_Front.Rotate(Degree);
					I_Arm_Back.Rotate(-20 - Degree);
				}
				else
				{
					I_Arm_Front.Rotate(Degree);
					I_Arm_Back.Rotate(40 - Degree);
				}
				break;
			case M_RIGHT:
				RunFrameArm++;
				if (RunFrameArm / 8 > I_Arm_F_RunArm.GetMaxFrameX() - 1)RunFrameArm = 0;
				I_Arm_F_RunArm.SetFrameX(RunFrameArm / 8);
				I_Arm_B_RunArm.SetFrameX(6 - RunFrameArm / 8);
				break;
			case M_LEFT:
				RunFrameArm++;
				I_Arm_F_RunArm.Flip();
				I_Arm_B_RunArm.Flip();
				if (RunFrameArm / 8 > I_Arm_F_RunArm.GetMaxFrameX() - 1)RunFrameArm = 0;
				I_Arm_F_RunArm.SetFrameX(RunFrameArm / 8);
				I_Arm_B_RunArm.SetFrameX(6 - RunFrameArm / 8);
				break;
			}

}

void Player::RenderInvetory ()
{
	if (e_State == ISINVENTORYON)INVENTORY->Render ();
}


