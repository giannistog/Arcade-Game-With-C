#include "gamestate.h"
#include "level.h"
#include "player.h"
#include <thread>
#include <chrono>
#include "util.h"
#include "sgg/graphics.h"

GameState::GameState(){}
void GameState::init()
{
	m_current_level = new::Level("1.level");
	m_current_level->init();


		m_player = new Player("Player");
		m_player->init();


	graphics::preloadBitmaps(getAssetDir());
	graphics::setFont(getFullAssetPath("PlayfulTime-BLBB8.tff"));

	
}

void GameState::draw()
{
	if (!m_current_level)
		return;

	m_current_level->draw();
}

void GameState::update(float dt)
{
	if (dt > 500)
		return; //gia thn allagh megethous tou parathyroy, pernaei xronos kai den ginetai update paramono otan afhsw to click
	//φραγμος για αργες αλλαγες


	float sleep_time = std::max(0.0f, 17.0f - dt);//logiko diasthma meion tou xronou pou hdh exw ksodepsei - fragmos gia grhgores allages
	std::this_thread::sleep_for(std::chrono::duration<float,std::milli>(sleep_time));//antikeimeno duration, dhladh anaparistw se float kati pou einai millisecond

	if (!m_current_level)
		return;

	m_current_level->update(dt);
	m_debugging = graphics::getKeyState(graphics::SCANCODE_0);
}

//initializing gamestate constructor
GameState* GameState::getInstance()
{
	if (m_unique_instance == nullptr)
		m_unique_instance = new GameState(); //an den yparxei to dhmiourgei

	return m_unique_instance;
}
//destructor
GameState::~GameState()
{
	//destructor
		if (m_player)
			delete m_player;
		if (m_current_level)
			delete m_current_level;
}

//asset directory & full path
std::string GameState::getAssetDir()
{
	return m_asset_path;
}

std::string GameState::getFullAssetPath(const std::string& asset)
{
	return m_asset_path+asset;
}

//updates score&stats
void GameState::updateScore(int score)
{
	totalscore += score;
	if (score == 2) {
		corrects++;
	}
	else {
		mistakes++;
	}
}

int GameState::getScore()
{
	return totalscore;
}


GameState* GameState:: m_unique_instance=nullptr;


