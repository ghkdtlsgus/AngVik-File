#include "stdafx.h"
#include "MakeData.h"
#include "Terrain.h"
#include "SpriteManager.h"
#include "MapEditor.h"
#include "Bird.h"
void MakeData ()
{
	// 충돌맵
	//MapEditor::GetInst ()->LoadCollisionMap ( "image/map/collisionMap.bmp", 1296, 476);
	SPRITEMANAGER->MakeSpriteToOnceImage ( "충돌맵", "image/map/collisionMap.png" );

	/* =========================== 사운드 =========================== */
	SOUNDMANAGER->init ();
	SOUNDMANAGER->addSound ( "Stage BGM", "sound/level1.mp3",true,true );
	SOUNDMANAGER->addSound ( "새소리", "sound/bird/bird0.ogg", true, false );
	SOUNDMANAGER->addSound ( "타이틀배경", "sound/title/menu.ogg", true, true );
	SOUNDMANAGER->addSound ( "타이틀메뉴소리", "sound/title/menuselect.ogg", true, false );
	SOUNDMANAGER->addSound ( "타이틀스왑소리", "sound/title/menuswipe.ogg", true, false );

	/*=======================은호 사운드 효과음========================*/
	SOUNDMANAGER->addSound ( "플레이어점프", "sound/jumps.mp3", true, false );
	SOUNDMANAGER->addSound ( "플레이어착지", "sound/land.mp3", true, false );
	SOUNDMANAGER->addSound ( "갑옷브레이크", "sound/breakarmour.mp3", true, false );
	SOUNDMANAGER->addSound ( "헬멧브레이크", "sound/breakhelm.mp3", true, false );
	SOUNDMANAGER->addSound ( "양소환", "sound/sheep2.mp3", true, false );
	SOUNDMANAGER->addSound ( "지팡이공격", "sound/staff0.mp3", true, false );
	SOUNDMANAGER->addSound ( "무기휘두를때", "sound/swing1.mp3", true, false );
	SOUNDMANAGER->addSound ( "무기벽에부딪힘", "sound/swordhit.mp3", true, false );
	SOUNDMANAGER->addSound ( "부메랑소리", "sound/largeboom.mp3", true, false );
	SOUNDMANAGER->addSound ( "갑옷줏음", "sound/droparmor0.mp3", true, false );
	SOUNDMANAGER->addSound ( "검줏음", "sound/dropsword0.mp3", true, false );
	SOUNDMANAGER->addSound ( "오일줏음", "sound/oil0.mp3", true, false );
	SOUNDMANAGER->addSound ( "메뉴오픈", "sound/menuopen.mp3", true, false );
	SOUNDMANAGER->addSound ( "메뉴셀렉", "sound/menuselect.mp3", true, false );
	SOUNDMANAGER->addSound ( "메뉴움직임", "sound/menuswipe.mp3", true, false );
	/* ============================================================== */
	//장애물 
	SPRITEMANAGER->MakeSpriteToSelfImage ( "나무가지", "image/map/bough.png", 6, 1, 50 );

	/* ======================== 이미지 =========================== */
	//화면 효과
	SPRITEMANAGER->MakeSpriteToOnceImage ( "페이드", "image/Screen/fade.png" );

	//타이틀 
	SPRITEMANAGER->MakeSpriteToOnceImage ( "titlebg", "image/Title/titlebg.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "title_num_0", "image/Title/title_num_0.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "title_num_1", "image/Title/title_num_1.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "title_num_2", "image/Title/title_num_2.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "title_num_3", "image/Title/title_num_3.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "title_num_4", "image/Title/title_num_4.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "title_num_5", "image/Title/title_num_5.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "title_num_6", "image/Title/title_num_6.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "title_num_7", "image/Title/title_num_7.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "sprite4-sheet0", "image/Title/sprite4-sheet0.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "title_num_8", "image/Title/title_num_8.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "title_num_9", "image/Title/title_num_9.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "title_logo", "image/Title/title_logo.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "title_headhide", "image/Title/title_headhide.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "title_head", "image/Title/title_head.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "title_arrow", "image/Title/title_arrow.png" );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "text", "image/Title/text.png", 35, 2, 10 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "title_chat", "image/Title/title_chat.png", 36, 2, 0 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "character", "image/Title/character.png", 6, 1, 0 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "random", "image/Title/random.png", 6, 1, 100 );



	// 이펙트 이미지 //
	SPRITEMANAGER->MakeSpriteToOnceImage ( "물", "image/effect/water.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "폭포", "image/effect/waterfall.png" );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "파티클", "image/effect/fx_triangle-sheet0.png", 2, 2, 10 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "펑", "image/effect/fx_largestar-sheet1.png", 2, 2, 10 );

	//새
	SPRITEMANAGER->MakeSpriteToSelfImage ( "새", "image/bird/bird.png", 8, 1, 100 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "공격새", "image/bird/attackbird.png", 8, 1, 10 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "연기", "image/bird/fog.png", 6, 1, 20 );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "알", "image/bird/Egg.png" );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "새_W사용", "image/bird/birdW.png", 9, 1, 2 );

	// 지형 이미지 //
	SPRITEMANAGER->MakeSpriteToOnceImage("비밀지형", "image/map/secret.png");

	SPRITEMANAGER->MakeSpriteToOnceImage ( "지형", "image/map/terrain.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "배경1", "image/map/bg1.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "배경2", "image/map/bg2.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "부분배경1", "image/map/partbg1.png" );

	SPRITEMANAGER->MakeSpriteToSelfImage ( "플레이어머리", "image/player/p_head.png", 2, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "플레이어팔", "image/player/p_arm.png", 11, 1, 10, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "플레이어팔_검", "image/player/p_arm_sword.png", 8, 1, 10, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "플레이어팔_창", "image/player/p_arm_lance.png", 10, 1, 10, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "플레이어팔_지팡이", "image/player/p_arm_wand.png", 8, 1, 10, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "플레이어점프", "image/player/p_jump.png", 2, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "플레이어몸", "image/player/p_body.png", 6, 1, 10, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "플레이어달리기팔", "image/player/p_runarm.png", 7, 1, 10, true );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "플레이어다운", "image/player/p_down.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "플레이어해골몸", "image/player/p_skele1.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "플레이어해골얼굴", "image/player/p_skele2.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "플레이어해골뼈", "image/player/p_skele3.png" );


	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템무기", "image/item/i_weapon.png", 4, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템갑옷", "image/item/i_armor.png", 4, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템헬멧", "image/item/i_helmet.png", 4, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템물약", "image/item/i_oile.png", 4, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템양", "image/item/i_sheep.png", 5, 1, 1000, true );

	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템무기", "image/item/i_weapon.png", 4, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템갑옷", "image/item/i_armor.png", 4, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템헬멧", "image/item/i_helmet.png", 4, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템물약", "image/item/i_oile.png", 4, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템양", "image/item/i_sheep.png", 5, 1, 1000, true );

	SPRITEMANAGER->MakeSpriteToOnceImage ( "컬라이더빨강", "image/collider/rect_r.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "컬라이더파랑", "image/collider/rect_b.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "컬라이더초록", "image/collider/rect_g.png" );


	// UI
	SPRITEMANAGER->MakeSpriteToOnceImage ( "챗배경", "image/inventory/chat_bg.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "챗헤드", "image/inventory/chat_head.png" );

	SPRITEMANAGER->MakeSpriteToSelfImage ( "챗셀렉", "image/inventory/chat_select.png", 4, 1, 35, false );

	// 아이템 이미지 //
	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템무기", "image/item/i_weapon.png", 4, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템갑옷", "image/item/i_armor.png", 4, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템헬멧", "image/item/i_helmet.png", 4, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템물약", "image/item/i_oile.png", 4, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템양", "image/item/i_sheep.png", 5, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템무기", "image/item/i_weapon.png", 4, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템갑옷", "image/item/i_armor.png", 4, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템헬멧", "image/item/i_helmet.png", 4, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "아이템물약", "image/item/i_oile.png", 4, 1, 1000, true );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "보물상자", "image/item/RandomBox.png", 4, 1, 1000, true );

	// 렉트 이미지 //
	SPRITEMANAGER->MakeSpriteToOnceImage ( "컬라이더빨강", "image/collider/rect_r.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "컬라이더파랑", "image/collider/rect_g.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "컬라이더초록", "image/collider/rect_b.png" );


	//몬스터 이미지 //
	SPRITEMANAGER->MakeSpriteToSelfImage ( "원숭이", "image/Mongky/Mongky2.png", 2, 2, 1000 / 8, false );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "통키", "image/Mongky/tongky.png", 3, 1, 80 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "식물", "image/Plent/plant.png", 3, 4, 120 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "식물총알", "image/Plent/b_acid-sheet0.png", 2, 3, 100 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "나무", "image/Wood/Wood.png", 2, 2, 100 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "나무2", "image/Wood/Wood2.png", 2, 2, 200 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "나무3", "image/Wood/Wood3.png", 2, 2, 200 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "나무잎", "image/Wood/b_leaf-sheet0.png", 2, 2, 100 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "거북이", "image/Turtle/e_turtle-sheet2.png", 1, 3, 300 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "Littleman", "image/Littleman/littleman.png", 3, 1, 100 );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "부메랑", "image/Littleman/boomerang.png" );
	SPRITEMANAGER->MakeSpriteToOnceImage ( "보스3", "image/Boss/e_barb3-sheet0.png" );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "보스2", "image/Boss/boss2.png", 5, 1, 80 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "보스", "image/Boss/boss0.png", 8, 1, 80 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "리더거북이", "image/LderTurtle/e_turtlerider-sheet0.png", 1, 4, 300 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "물고기", "image/Fish/e_fish-sheet1.png", 2, 3, 1000 / 6 );
	SPRITEMANAGER->MakeSpriteToSelfImage ( "소", "image/Bull/e_bull-sheet1.png", 4, 1, 1000 / 8 );
	SPRITEMANAGER->MakeSpriteToSelfImage("불", "image/effect/effect1.png", 5, 1, 50);

	/* ===========================몬스터 효과음=================================== */
	//SOUNDMANAGER->addSound("몬스터죽음", "sound/menuswipe.mp3", false, false);
	SOUNDMANAGER->addSound("몬스터죽음", "sound/Enemysound/enemypop.ogg");
	SOUNDMANAGER->addSound("부메랑던지기", "sound/Enemysound/throw.ogg");
	SOUNDMANAGER->addSound("부메랑날가가는중", "sound/Enemysound/tinyboom.ogg");
	SOUNDMANAGER->addSound("식물총알발사", "sound/Enemysound/popshot.ogg");
	SOUNDMANAGER->addSound("엔딩", "sound/Enemysound/ending.ogg");
	SOUNDMANAGER->addSound("식물총알사라짐", "sound/Enemysound/splat.ogg");
	SOUNDMANAGER->addSound("나무", "sound/Enemysound/staff5.ogg");
	SOUNDMANAGER->addSound("엔딩", "sound/Enemysound/ending.ogg");

	/* =========================== 몬스터 =========================== */
	MONSTERMANAGER->MakeMonster ( SPRITEMANAGER->InsertSpriteData ( "원숭이" ), "원숭이", 1, 1 );
	MONSTERMANAGER->MakeMonster ( SPRITEMANAGER->InsertSpriteData ( "통키" ), "통키", 1, 1 );
	MONSTERMANAGER->MakeMonster ( SPRITEMANAGER->InsertSpriteData ( "식물" ), "식물", 1, 1 );
	MONSTERMANAGER->MakeMonster ( SPRITEMANAGER->InsertSpriteData ( "나무" ), "나무", 2, 2 );
	MONSTERMANAGER->MakeMonster ( SPRITEMANAGER->InsertSpriteData ( "거북이" ), "거북이", 1, 3 );
	MONSTERMANAGER->MakeMonster ( SPRITEMANAGER->InsertSpriteData ( "Littleman" ), "Littleman", 1, 1 );
	MONSTERMANAGER->MakeMonster ( SPRITEMANAGER->InsertSpriteData ( "리더거북이" ), "리더거북이", 2, 4 );
	MONSTERMANAGER->MakeMonster ( SPRITEMANAGER->InsertSpriteData ( "물고기" ), "물고기", 2, 3 );
	MONSTERMANAGER->MakeMonster ( SPRITEMANAGER->InsertSpriteData ( "소" ), "소", 1, 1 );
	MONSTERMANAGER->MakeMonster ( SPRITEMANAGER->InsertSpriteData ( "보스3" ), "보스3", 1, 1 );
	MONSTERMANAGER->MakeMonster ( SPRITEMANAGER->InsertSpriteData ( "보스" ), "보스L", 1, 1 );
	MONSTERMANAGER->MakeMonster ( SPRITEMANAGER->InsertSpriteData ( "보스" ), "보스R", 1, 1 );
	MONSTERMANAGER->MakeMonster ( SPRITEMANAGER->InsertSpriteData ( "보스2" ), "보스2L", 1, 1 );
	MONSTERMANAGER->MakeMonster ( SPRITEMANAGER->InsertSpriteData ( "보스2" ), "보스2R", 1, 1 );
	/* ============================================================== */


	/* =========================== 이펙트 =========================== */
	EFFECTMANAGER->MakeEffect ( "연기", "연기", Effect::KIND_ONCE );
	EFFECTMANAGER->MakeEffect ( "폭포", "폭포", Effect::KIND_ONCE );
	EFFECTMANAGER->MakeEffect ( "물", "물", Effect::KIND_ONCE );
	EFFECTMANAGER->MakeEffect ( "파티클", "파티클", Effect::KIND_ONCE );
	EFFECTMANAGER->MakeEffect ( "펑", "펑", Effect::KIND_ONCE );
	EFFECTMANAGER->MakeEffect ( "연기", "연기", Effect::KIND_ONCE );
	/* ============================================================== */

	/* =========================== 지형 =========================== */
	list<Collider> terrainColliderList;
	
	// 경사형 컬라이더
	CreateTerrainLine ( &terrainColliderList, 5055, 861, 5099, 830 );
	CreateTerrainLine ( &terrainColliderList, 5286, 318, 5361, 347 );
	CreateTerrainLine ( &terrainColliderList, 5361, 347, 5510, 315 );
	CreateTerrainLine ( &terrainColliderList, 1821, 429, 1886, 455);
	CreateTerrainLine ( &terrainColliderList, 415, 455, 779, 492 );
	CreateTerrainLine ( &terrainColliderList, 1923, 476	, 1984, 497);
	CreateTerrainLine ( &terrainColliderList, 2061, 354, 2255, 398 );
	CreateTerrainLine ( &terrainColliderList, 2214, 449, 2296, 494 );
	CreateTerrainLine ( &terrainColliderList, 2347, 514, 2458, 569 );
	CreateTerrainLine ( &terrainColliderList, 2636, 536, 2703, 572);
	CreateTerrainLine ( &terrainColliderList, 2671, 810, 3549, 750);
	CreateTerrainLine ( &terrainColliderList, 3545, 750, 3611, 736 );
	CreateTerrainLine ( &terrainColliderList, 3540, 271, 3670, 228 );
	CreateTerrainLine ( &terrainColliderList, 4076, 483, 4242, 465 );
	CreateTerrainLine ( &terrainColliderList, 4324, 976, 4887, 877);
	CreateTerrainLine ( &terrainColliderList, 4887, 875, 5207, 982 );
	CreateTerrainLine ( &terrainColliderList, 5310, 979, 5625, 961 );
	CreateTerrainLine ( &terrainColliderList, 2305, 458, 2363, 482 );
	CreateTerrainLine ( &terrainColliderList, 1455, 297, 1550, 251 );
	CreateTerrainLine ( &terrainColliderList, 1550, 251, 1594, 141);
	CreateTerrainLine ( &terrainColliderList, 1594, 141, 1680, 112 );
	CreateTerrainLine ( &terrainColliderList, 4191, 264, 4285, 225 );

	// 바닥형 컬라이더
	CreateTerrain ( &terrainColliderList, 5100, 834, 5141, 850, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5625, 136, 5674, 159, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5630, 898, 5895, 925, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5184, 984, 5318, 994, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 4297, 875, 4384, 896, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 3500, 261, 3540, 273, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 1882, 415, 1927, 437, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 1981, 350, 2069, 361, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 3, 374, 67, 403, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 68, 481, 254, 510, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 258, 531, 317, 564, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 324, 391, 416, 417, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 474, 305, 566, 331, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 758, 415, 969, 432, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 969, 461, 1011, 482, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 1015, 493, 1451, 527, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 1454, 465, 1488, 487, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 1449, 700, 1548, 720, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 1549, 733, 1637, 762, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 1632, 693, 1729, 720, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 1727, 670, 1795, 691, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 1775, 615, 1815, 640, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 1785, 589, 1845, 607, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 1787, 560, 1826, 570, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 1793, 514, 1837, 531, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 1800, 477, 1840, 493, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 1673, 499, 1727, 527, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 1637, 395, 1673, 427, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 1726, 335, 1787, 371, Collider::COLOR_GREEN );
	CreateTerrain(&terrainColliderList, 1758, 275, 1791, 310, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 2449, 535	, 2672, 572, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 2937, 377, 2989, 388, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 2940, 577, 2991, 592, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 3160, 320, 3366, 325, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 3169, 716, 3211, 728, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 3279, 640, 3330, 657, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 2657, 364, 2705, 387, Collider::COLOR_GREEN  );
	CreateTerrain ( &terrainColliderList, 2897, 738, 2942, 750, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 3672, 237, 3754, 260, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 3754, 322, 3877, 342, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 3951, 318, 3992, 331, Collider::COLOR_GREEN );	
	CreateTerrain ( &terrainColliderList, 4066, 311, 4171, 329, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 4152, 249, 4243, 289, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 3547, 479, 3617, 487, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 3542, 281, 3622, 296, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 3879, 364, 3952, 388, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 3851, 751, 3889, 771, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 3909, 623, 4083, 653, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 4173, 639, 4267, 669, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 3892, 896, 3981, 916, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 3981, 931, 4300, 960, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5019, 978, 5642, 996, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5631, 907, 5888, 961, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5060, 857, 5154, 869, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5091, 857, 5162, 860, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5141, 792, 5187, 806, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5189, 817, 5275, 829, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5255, 780, 5348, 794, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5334, 724, 5348, 794, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5342, 672, 5399, 695, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5351, 604, 5416, 630, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5356, 532, 5446, 551, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5268, 532, 5279, 555, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5238, 592, 5272, 603, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5043, 577, 5171, 597, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5093, 522, 5114, 535, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5155, 432, 5219, 442, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5109, 297, 5145, 315, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5244, 324, 5310, 326, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5506, 273, 5616, 305, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5543, 225, 5616, 247, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5680, 356, 5894, 375, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5845, 256, 5882, 267, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5952, 196, 6022, 208, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 6255, 342, 6310, 378, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 6299, 261, 6949, 299, Collider::COLOR_GREEN );
	CreateTerrain ( &terrainColliderList, 5893, 397, 6299, 431, Collider::COLOR_GREEN );

	// 일반 컬라이더
	CreateTerrain(&terrainColliderList, 473,313,563,333, Collider::COLOR_RED);
	CreateTerrain ( &terrainColliderList, 1792, 389, 1799, 405, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 1704, 510, 1724, 534, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 5262, 789, 5318, 810, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 5141, 807, 5186, 827, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 1594, 341, 1631, 409, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 1759, 286, 1792, 389, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 1737, 344, 1792, 387, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 2218, 394, 2242, 429, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 6294, 265, 6390, 377, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 6256, 343, 6336, 409, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 5624, 139, 5678, 354, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 5504, 272, 5583, 338, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 5543, 236, 5600, 269, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 2339, 482, 2357, 525, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 2294, 470, 2308, 510, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 2441, 541, 2475, 567, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 5630, 908, 5696, 999, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 3947, 327, 3995, 371, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 3665, 240, 3676, 250, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 1514, 705, 1546, 745, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 2196, 410, 2234, 478, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 5067, 257, 5107, 290, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 5012, 359, 5095, 516, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 5006, 525, 5045, 573, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 5370, 357, 5543, 779, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 5141, 826, 5530, 893, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 5832, 731, 5958, 806, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 5878, 802, 6022, 932, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 4300, 888, 4381, 980, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 3944, 900, 3979, 931, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 3758, 757, 3895, 898, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 4152, 254, 4244, 341, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 3838, 325, 3878, 372, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 3667, 246, 3756, 324, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 4243, 360, 4264, 466, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 3666, 334, 3863, 738, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 3502, 266, 3545, 746, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 3273, 0, 3326, 215,   Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 2657, 370, 2705, 531, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 3167, 722, 3213, 776, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 3281, 646, 3330, 770, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 3278, 322, 3327, 530, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 2902, 156, 2940, 646, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 2897, 742, 2944, 792, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 1982, 361, 2075, 545, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 1388, 507, 1482, 705, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 960, 480, 1006, 515, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 1570, 410, 1668, 535, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 2, 389, 68, 517, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 73, 498, 256, 557, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 322, 400, 419, 567, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 756, 429, 962, 530, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 1458, 475, 1483, 503, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 1637, 703, 1733, 742, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 1728, 676, 1811, 713, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 1775, 630, 1837, 680, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 1794, 563, 1845, 618, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 1808, 512, 1853, 563, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 1806, 456, 1863, 523, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 1881, 430, 1929, 476, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 2494, 559, 2708, 840, Collider::COLOR_RED );
	CreateTerrain ( &terrainColliderList, 5860, 357, 5895, 435, Collider::COLOR_RED );


	TERRAIN->Init ( DXSprite (), *SPRITEMANAGER->FindSprite ( "지형" ), terrainColliderList );

	/* ============================================================== */

	/* =========================== 몬스터 생성 ============================= */
	MONSTERMANAGER->CrateMonster (6093, 241, "보스3", false );

//	MONSTERMANAGER->CrateMonster ( 1651, 358, "원숭이", false );
	MONSTERMANAGER->CrateMonster ( 1225, 447, "원숭이", true );
	MONSTERMANAGER->CrateMonster ( 516, 268, "원숭이", false );

	MONSTERMANAGER->CrateMonster ( 2279, 323, "원숭이", true );
	MONSTERMANAGER->CrateMonster ( 2300, 323, "원숭이", true );
	MONSTERMANAGER->CrateMonster ( 2340, 323, "원숭이", true );
	MONSTERMANAGER->CrateMonster ( 1622, 187, "원숭이", false );

	MONSTERMANAGER->CrateMonster ( 1620, 50, "통키", true );
	MONSTERMANAGER->CrateMonster(2577, 473, "식물");
	MONSTERMANAGER->CrateMonster ( 2589, 499, "식물" );
	MONSTERMANAGER->CrateMonster(3103, 712, "나무");
	MONSTERMANAGER->CrateMonster(1983, 288, "식물");
	MONSTERMANAGER->CrateMonster ( 2960, 500, "식물" );

	MONSTERMANAGER->CrateMonster ( 4108, 266, "Littleman" );
	MONSTERMANAGER->CrateMonster ( 4037, 824, "리더거북이" );
	MONSTERMANAGER->CrateMonster ( 4183, 860, "리더거북이" );
	MONSTERMANAGER->CrateMonster ( 5216, 922, "물고기" ); // 자동 생성
	MONSTERMANAGER->CrateMonster ( 5151, 532, "Littleman" );
	
	/* ============================================================== */

	
	/* ==================== 전역용 단일 오브젝트 ====================== */

	// 새 초기화
	Bird::GetInst ()->Init ();
	Attckbird::GetInst ()->Init ();

	// 플레이어 //
	PLAYER->Init ();


	// 카메라 //
	CAMERA->Init ( 0, 0, 100, WIN_WIDTH / 2, WIN_HEIGHT / 2 );
	CAMERA->SetWorld ( TERRAIN->GetWidth (), TERRAIN->GetHeight () );
	CAMERA->LinkObject ( PLAYER );

	// 스테이지 //
	STAGE->Init ( CAMERA, PLAYER, TERRAIN, *MONSTERMANAGER->GetMonsterList (), 
		EFFECTMANAGER->GetEffectList (), ITEMMANAGER->GetItemList () );
	STAGEMANAGER->MakeStage ( "스테이지1", *STAGE );


	/* ============================================================== */
}

void CreateTerrain ( list<Collider>* terrainList, float left, float top, float right, float bottom, Collider::COLLIDER_COLOR color )
{
	Collider collider;
	collider.InitRectType ( left, top, right, bottom, color );
	terrainList->push_back ( collider );
}

void CreateTerrainLine ( list<Collider>* terrainList, float x1, float y1, float x2, float y2 )
{
	Collider collider;
	collider.InitLine ( x1, y1, x2, y2);
	terrainList->push_back ( collider );
}
