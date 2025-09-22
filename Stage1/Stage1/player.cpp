#include "player.h"
#include <sgg/graphics.h>
#include "gamestate.h"
#include "util.h"
#include <random>
#include <iostream>
#include <chrono>


void Player::movePlayer(float dt)
{
	float delta_time = dt / 1000.0f;
	float move = 0.0f;
	if (graphics::getKeyState(graphics::SCANCODE_A))//left
		move -= 1.0f;//diasthma 

	if (graphics::getKeyState(graphics::SCANCODE_D))//right
		move += 1.0f;
	//X
	m_vx = std::min(m_max_velocity, m_vx + delta_time * move * m_accel_horizontal);//not being able to speed up unlimitedly
	m_vx = std::max(-m_max_velocity, m_vx); //move to the left, negative speed
	m_vx -= 0.2f * m_vx/(0.1f+ fabs(m_vx)); //slowing down
	if (fabs(m_vx) < 0.01f) //na mh mporw na kinoumai ep aoriston oso epibradynw
		m_vx = 0.0f;
	//updating position within the barriers
	if ((m_pos_x < 17.8f)&&(m_pos_x>(-8.8f))) {
		m_pos_x += delta_time * m_vx;
	}
	//setting barriers so that the player can't get out of the level(background image)
	else {
		if (m_pos_x >= 17.8f) {
			m_pos_x = 17.79f;
		}
		else {
			m_pos_x = -8.79f;
		}
	}

	//Y
	if (m_vy == 0.0f)//na mporw na phdhxw mono otan eimai akoumphmenos kapou
		m_vy -= graphics::getKeyState(graphics::SCANCODE_W) ? m_accel_vertical: 0.0f;
	m_vy += delta_time * m_gravity;

	if (m_pos_y <= -8.8f) {
		//barriers
		m_pos_y = -8.79f;
	}
	else {
		//position update within the barriers
		m_pos_y += m_vy * delta_time;
	}


}

//Captures current time and if needed saves it as last change time
void Player::CaptureTime(bool change)
{
	auto Time = std::chrono::high_resolution_clock::now();
	auto durationSeconds = std::chrono::duration_cast<std::chrono::seconds>(Time.time_since_epoch());
	CurrentTime = static_cast<int>(durationSeconds.count());
	if (change) {
		ChangeTime = CurrentTime;
	}
}

int Player::getActiveCode()
{
	return ActiveCode;
}

void Player::update(float dt)
{
	float delta_time = dt / 1000.0f;

	movePlayer(dt);

	m_state->m_global_offset_x = m_state->getCanvasWidth() / 2.0f - m_pos_x;
	m_state->m_global_offset_y = m_state->getCanvasHeight() / 2.0f - m_pos_y;
	GameObject::update(dt);
}

void Player::init()
{
	m_pos_x = 4.0f;
	m_pos_y = 16.0f;
	m_width /= 2.0f; //gia to collision

	m_state->m_global_offset_x = m_state->getCanvasWidth() / 2.0f - m_pos_x;
	m_state->m_global_offset_y = m_state->getCanvasHeight() / 2.0f - m_pos_y;

	m_brush_player.fill_opacity = 1.0f; //mh diafanhs
	m_brush_player.outline_opacity = 0.0f;
	//default starting texture about to change
	m_brush_player.texture = m_state->getFullAssetPath("giannis.png");
	//pushes the 3 player textures
	m_sprites.push_back(m_state->getFullAssetPath("giannis.png"));
	m_sprites.push_back(m_state->getFullAssetPath("messi.png"));
	m_sprites.push_back(m_state->getFullAssetPath("djokovic.png"));
	//this vector has the active state of every texture, initialized as false
	m_sprites_bool.push_back(false);
	m_sprites_bool.push_back(false);
	m_sprites_bool.push_back(false);

}

void Player::draw()
{
	bool change = false;
	std::random_device rd;
	std::mt19937 gen(rd());
	if ((m_sprites_bool[0] == false) && (m_sprites_bool[1] == false) && (m_sprites_bool[2] == false)) {//randomly selects a texture to start
		std::uniform_int_distribution<int> distribution(0, 2);
		int s = distribution(gen);
		m_brush_player.texture = m_sprites[s];
		m_sprites_bool[s] = true;
		ActiveCode = s;
		CaptureTime(true);
	}
	else {
		std::uniform_int_distribution<int> distribution(0, 500);
		int r = distribution(gen);
		CaptureTime(false);

		//after 10 seconds, there is a 1/501 chance for texture change
		if ((r == 500) && ((CurrentTime - ChangeTime) > 10)) {
			change = true;
		}
		else {
			//if 20 seconds pass , then chance for change increases to 50/501
			if ((CurrentTime - ChangeTime) > 20) {
				
				if ((r >= 0) && (r < 50)) {
					change = true;
				}
				else { CaptureTime(false); }
			}
			else {
				CaptureTime(false);
			}
		}
		//randomly selects a texture to change (could remain the same)
		if (change) {
			CaptureTime(true);
			std::uniform_int_distribution<int> distribution(0, 2);
			int s = distribution(gen);
			m_brush_player.texture = m_sprites[s];
			m_sprites_bool[s] = true;
			ActiveCode = s;
			for (int i = 0; i <= 2; i++) {
				if (i != s) {
					m_sprites_bool[i] = false;
				}
			}
		}
	}
	//draw player
	graphics::drawRect(m_state->getCanvasWidth()/ 2.0f, m_state->getCanvasHeight()/2.0f,
		1.0f, 1.0f, m_brush_player);
	if (m_state->m_debugging)
		debugDraw();
}


void Player::debugDraw()
{
	//debug brushes
	graphics::Brush debug_brush;
	SETCOLOR(debug_brush.fill_color, 1, 0.2f, 0);
	SETCOLOR(debug_brush.outline_color, 1, 0.1f, 0);
	debug_brush.fill_opacity = 0.1f;
	debug_brush.outline_opacity = 1.0f;
	graphics::drawRect(m_state->getCanvasWidth() / 2.0f, m_state->getCanvasHeight() / 2.0f, m_width, m_height, debug_brush);

	char s[20];
	sprintf_s(s, "(%5.2f, %5.2f)", m_pos_x, m_pos_y);
	SETCOLOR(debug_brush.fill_color, 1, 0, 0);
	debug_brush.fill_opacity = 0.5f;
	graphics::drawText(m_state->getCanvasWidth() * 0.5f - 0.4f, m_state->getCanvasHeight() * 0.5f - 0.6f, 0.15f, s, debug_brush);

}
