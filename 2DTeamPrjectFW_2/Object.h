#pragma once

#include "DXSprite.h"
#include "Collider.h"

class Object
{
public:
	enum JUMP_STATE
	{
		STATE_IDLE,
		STATE_JUMP_START,
		STATE_JUMP,
		STATE_FALL,
	};

protected:
	float	 m_WorldX;		 // 세계 좌표 X	
	float	 m_WorldY;		 // 세계 좌표 Y
	float	 m_ScreenX;		 // 화면 좌표 X
	float	 m_ScreenY;		 // 화면 좌표 Y
	float	 m_MoveX;		 // 이동 좌표 X
	float	 m_MoveY;		 // 이동 좌표 Y
	float	 m_Width;		 // 오브젝트 폭
	float	 m_Height;		 // 오브젝트 높이
	float	 m_Speed;		 // 오브젝트 속도
	float    m_JumpSpeed;	 // 오브젝트 점프 속도
	float	 m_GravityAccel; // 중력 가속도 누적
	bool     m_isDestroy;    // 오브젝트 파괴 여부
	bool	 m_isFloor;	     // 오브젝트가 바닥을 밟고 있는지 여부
	bool	 m_isJump;		 // 오브젝트의 점프 여부
	DXSprite m_Sprite;	     // 스프라이트
	Collider m_Collider;     // 컬라이더

	JUMP_STATE m_JumpState;

public:	// GETTER
	DXSprite* GetSprite () { return &m_Sprite; }
	float GetWorldX () { return m_WorldX; }
	float GetWorldY () { return m_WorldY; }
	float GetMoveX () { return m_MoveX; }
	float GetMoveY () { return m_MoveY; }
	float GetWidth () { return m_Width; }
	float GetHeight () { return m_Height; }
	Collider GetCollider () { return m_Collider; }
	bool  IsDestroy () { return m_isDestroy; }
	JUMP_STATE GetJumpState () { return m_JumpState; }

public: // SETTER
	void SetWorldX ( float x ) { m_WorldX = x; }
	void SetWorldY ( float y ) { m_WorldY = y; }
	void SetMoveX ( float x ) { m_MoveX = x; }
	void SetMoveY ( float y ) { m_MoveY = y; }
	void SetScreenX ( float x ) { m_ScreenX = x; }
	void SetScreenY ( float y ) { m_ScreenY = y; }
	void SetWidth ( float width ) { m_Width = width; }
	void SetHeight ( float height ) { m_Height = height; }
	void SetIsJump ( JUMP_STATE jumpState ) { m_JumpState = jumpState; }
	void SetGravityAccel ( float gravityAccel ) { m_GravityAccel = gravityAccel; }
	void SetDestroy ( bool isDestroy ) { m_isDestroy = isDestroy; }

public: // FUNCTION
	// 오브젝트 자기 자신을 파괴한다.
	void Destroy () { m_isDestroy = true; }

	// 이동량 합산
	void Move ();

	// 점프
	void Jump ();

	// 충돌
	void Collision ();

	virtual void UpdateInGameWorld ();
	
	void ProcessFloor (Collider collider);

public: // VIRTUAL
	virtual void Init ( string spriteKey );
	virtual void Init ( string spriteKey, float x, float y );
	virtual void Update () = 0;
	virtual void Render () = 0;

public:
	Object ();
	virtual ~Object ();
};

