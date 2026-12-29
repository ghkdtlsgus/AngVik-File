#pragma once
#include "Singleton.h"
class DeveloperMode :
	public Singleton<DeveloperMode>
{
public:

public:
	DeveloperMode ();
	~DeveloperMode ();

public:
	void Update ();
	void Render ();

public:
	bool m_isMapEditorMode;
};

