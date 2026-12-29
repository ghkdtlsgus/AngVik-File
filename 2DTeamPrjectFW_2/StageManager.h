#pragma once
#include "Singleton.h"
class StageManager :
	public Singleton<StageManager>
{
public:
	StageManager ();
	~StageManager ();

public:
	map<string, Stage> m_StagePrefabs;

public:
	void MakeStage ( string stageKey, const Stage& stage );
	Stage GetStageValue ( string stageKey ) { return m_StagePrefabs.find ( stageKey )->second; }
};

