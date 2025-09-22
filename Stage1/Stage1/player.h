#pragma once
#include "gameobject.h"
#include "box.h"
#include <sgg/graphics.h>
#include <vector>
#include <iostream>
#include <chrono>

class Player : public GameObject, public Box
{
	graphics::Brush m_brush_player;
	std::vector<std::string> m_sprites;
	std::vector<bool> m_sprites_bool;

	const float m_gravity = 9.8f;
	const float m_accel_vertical = 6.0f;
	const float m_accel_horizontal = 40.0f;
	const float m_max_velocity = 10.0f;
	int ActiveCode=0;
	int difficulty = 0;
	int ChangeTime = 0;
	int CurrentTime = 0;

	void movePlayer(float dt);

	void CaptureTime(bool change);
public:
	int getDifficulty();
	int getActiveCode();
	float m_vx = 0.0f; //velocity x
	float m_vy = 0.0f;
	Player(std::string name): GameObject(name){}
	virtual void update(float dt) override;//virtual check
	virtual void init() override;
	virtual void draw() override;
protected:
	void debugDraw();
};

