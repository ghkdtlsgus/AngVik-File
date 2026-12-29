#pragma once

void MakeData ();

void CreateTerrain ( list<Collider>* terrainList, float left, float top, float right, float bottom, Collider::COLLIDER_COLOR color );
void CreateTerrainLine ( list<Collider>* terrainList, float x1, float y1, float x2, float y2);