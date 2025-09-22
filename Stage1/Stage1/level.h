#pragma once
#include "gameobject.h"
#include <sgg/graphics.h>
#include <list>
#include "box.h"

class Level :public GameObject
{
	graphics::Brush m_brush_background;
	float m_center_x = 4.5f;
	float m_center_y = 4.5f;
	const float m_block_size = 1.0f;
	std::vector<GameObject*> m_static_objects;//stathera antikeimena
	std::list<GameObject*> m_dynamic_objects;//metablhta oso zei to level
	std::vector<Box> m_blocks;
	std::vector<std::string> m_block_names;
	std::vector<int> m_secs;
	bool gameover = false;
	bool intersected[100];
	int bonusblocks = 0;
	graphics::Brush m_block_brush;
	graphics::Brush m_block_intersectedbrush_correct;
	graphics::Brush m_block_intersectedbrush_wrong;
	graphics::Brush m_invisible_brush;
	graphics::Brush m_joker_brush;
	graphics::Brush m_block_brush_debug;
	graphics::Brush m_textbrush;
	int StartTimeInt = 0;
	int CurrentTimeInt = 0;
	bool a = true;
	bool playedbonus = false;
	int playedblocks = 0;
	bool answer[70];
	int BlockCodes[70];
	int BlockScore[70];
	int DrawnBlocks[3] = { 0,0,0 };
	const std::string SelectTexture(); 
	bool blocks[27][27];
	bool BlockCheck(bool b[27][27], int x, int y);
	
	void drawBlock(int i,bool interection, bool answer[], int played[]);

	void checkCollisions();

	void BlockCreator(bool a);

	void setCode(std::string text,int i);

	void CaptureTime();



public :
	const float getBlockSize();
	virtual void update(float dt) override;//virtual check
	virtual void init() override;
	virtual void draw() override;
	Level(const std::string& name = "Default level");
	~Level(); //destructor, katastrefei ta objects tou level
};