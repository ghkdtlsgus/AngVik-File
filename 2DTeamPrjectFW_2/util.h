#pragma once
//using namespace MY_UTIL

//angle * DEG_TO_RAD
#define DEG_TO_RAD 0.017435f	//degree 1도(라디안값)
#define PI 3.141592654f
#define PI2	(PI * 2)

#define PI_2	(PI / 2)
#define PI_4	(PI / 4)
#define PI_8	(PI / 8)
#define PI_16	(PI / 16)
#define PI_32	(PI / 32)

namespace MY_UTIL	//각자 알아서 이름변경 해도 상관없음
{
	//두점사이의 각도
	inline float getAngle ( float startX, float startY, float endX, float endY )
	{
		float x = endX - startX;
		float y = endY - startY;
		float distance = sqrtf ( x * x + y * y );
		float angle = acosf ( x / distance );

		if (endY > startY)
		{
			angle = PI2 - angle;
			if (angle >= PI2) angle -= PI2;
		}
		return angle;
	}
	//두점사이의 거리
	inline float getDistance ( float startX, float startY, float endX, float endY )
	{
		float x = endX - startX;
		float y = endY - startY;

		return sqrtf ( x * x + y * y );
	}
};