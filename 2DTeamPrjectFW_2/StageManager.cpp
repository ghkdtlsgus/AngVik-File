#include "stdafx.h"
#include "StageManager.h"


StageManager::StageManager ()
{
}


StageManager::~StageManager ()
{
}

void StageManager::MakeStage ( string stageKey, const Stage & stage )
{
	m_StagePrefabs.insert ( make_pair ( stageKey, stage ) );
}
