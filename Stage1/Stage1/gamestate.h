#pragma once
#include <string>
#include <sgg/graphics.h>

class GameState {
private:

	std::string m_asset_path = "assets\\";
	float m_canvas_width = 9.0f; //an thelo zoom in kai zoom out ston paixth mporw na allazw to megethos tou canva
	float m_canvas_height = 9.0f;

	static GameState* m_unique_instance;

	GameState();
	//Level&Player pointers initializing
	class Player* m_player = 0;
	class Level* m_current_level = 0;

public:
	float m_global_offset_x = 0.0f;
	float m_global_offset_y = 0.0f;
	bool m_debugging = true;
	int totalscore = 0;
	int corrects = 0;
	int mistakes = 0;

	

	void init();
	void draw();
	void update(float dt);

	static GameState* getInstance();
	~GameState();


	std::string getAssetDir();
	std::string getFullAssetPath(const std::string& asset);

	class Level* getLevel() { return m_current_level; }
	class Player* getPlayer() { return m_player; }
	void updateScore(int score);
	int getScore();



	float getCanvasWidth() {return m_canvas_width; }
	float getCanvasHeight() { return m_canvas_height; }

};
