#include "level.h"
#include "gamestate.h"
#include "player.h"
#include "box.h"
#include "util.h"
#include <sgg/graphics.h>
#include <random>
#include <iostream>



void Level::BlockCreator(bool a) {
	if (a) {
		CaptureTime();

		//initializing block array, used so as to prevent more than one blocks being drawn in the same x&y
		for (int i = 0; i < 27; ++i) {
			for (int j = 0; j < 27; ++j) {
				blocks[i][j] = false;
			}
		}
		int drawnblocks = 0;
		while (drawnblocks < 70) {
			std::random_device rd;
			std::mt19937 gen(rd());
			std::uniform_int_distribution<int> distribution(-7, 17);
			int x = distribution(gen);
			int y = distribution(gen);
			if (((x != 4) || (y != 17)) && ((x != 4) || (x != 18))) {
				//randomizing blocks in the level
				if (BlockCheck(blocks, x, y)) {
					blocks[x + 7][y + 7] = true;
					m_blocks.push_back(Box(x * m_block_size, y * m_block_size, m_block_size, m_block_size));
					m_block_names.push_back(SelectTexture());
					setCode(m_block_names.back(), drawnblocks);
					drawnblocks++;
					intersected[drawnblocks - 1] = false;
					BlockScore[drawnblocks - 1] = 0;
				}
			}
		}
		//bottom invisible blocks, used as barrier 
		for (int i = 0; i < 28; ++i) {
			if (i <= 26) {
				blocks[i][26] = true;
			}
			m_blocks.push_back(Box((i-9) * m_block_size, (18) * m_block_size, m_block_size, m_block_size));
			m_block_names.push_back("");
		}

			
	}
}


//randomly selects a ball texture for every block, sets as a limit so that no texture can largely outnumber the others
const std::string Level::SelectTexture()
{
	std::random_device rd;
	std::mt19937 gen(rd());

	std::uniform_int_distribution<int> distribution(0, 2);
	int randomNumber = distribution(gen);
	while (DrawnBlocks[randomNumber] >= 24) {
		randomNumber = distribution(gen);
	}
	if (randomNumber == 0) {
		return "Basketball.png";
		
	}
	else if (randomNumber == 1) {
		return "Football.png";
	}
	else {
		return "tennis.png";
			}
	DrawnBlocks[randomNumber]++;
	
}

//sets a code, for every block, used afterwards to compare the block code to the -at the moment- texture code so as to define if the player wins or loses points
void Level::setCode(std::string text, int i)
{
	if (text == "Basketball.png") {
		BlockCodes[i] = 0;
	}
	else if (text == "Football.png") {
		BlockCodes[i] = 1;
	}
	else {
		BlockCodes[i] = 2;
	}
	
}

//captures current Time and, if at the start of the game, the Starting Time
//Χρησιμοποίησα την chrono, καθώς αντιμετώπισα πρόβλημα με την getGlobalTime και στην εκφώνηση δεν υπάρχει αναφορά για αποκλειστική χρήση της SGG για τον χρόνο
void Level::CaptureTime()
{
	auto startTime = std::chrono::high_resolution_clock::now();
	auto durationSeconds = std::chrono::duration_cast<std::chrono::seconds>(startTime.time_since_epoch());
	CurrentTimeInt= static_cast<int>(durationSeconds.count());
	if (StartTimeInt == 0) {
		StartTimeInt = CurrentTimeInt;
	}
}

//Checks if there are blocks around the under drawing block and also prevents the block being drawn exactly in the player's spawning points
//+7 is to adapt the negative coordinates so that they can fit to the array
bool Level::BlockCheck(bool b[27][27], int x, int y)
{
	int x1 = x + 7;
	int y1 = y + 7;
	if ((x1 > 0) && (x1 < 27) && (y1 > 0) && (y1 < 27)) {
		if ((b[x1 + 1][y1] == false) && (b[x1 - 1][y1] == false) && (b[x1][y1 - 1] == false) && (b[x1][y1 + 1] == false)&& (b[x1][y1] == false) && (b[x1+1][y1 + 1] == false) && (b[x1-1][y1 + 1] == false) && (b[x1-1][y1 - 1] == false) && (b[x1+1][y1 -1] == false) && (!((x == 4) && (y == 17)))) {
			return true;
		}
		else {
			return false;
		}
	}
	else {
		return false;
	}
}

const float Level::getBlockSize()
{
	return m_block_size;
}

void Level::drawBlock(int i, bool interection, bool answer[], int played[])
{

	Box& box = m_blocks[i];
	float x = box.m_pos_x + m_state->m_global_offset_x;
	float y = box.m_pos_y + m_state->m_global_offset_y;
	m_block_brush.texture = m_state->getFullAssetPath(m_block_names[i]);
	m_block_intersectedbrush_correct.texture = m_state->getFullAssetPath(m_block_names[i]);
	m_block_intersectedbrush_wrong.texture = m_state->getFullAssetPath(m_block_names[i]);

	CaptureTime();
	//sets available time to 2 minutes and updates time left
	int timeleft=120 - (CurrentTimeInt - StartTimeInt);
	//messages for time left
	if ((((CurrentTimeInt - StartTimeInt)%10==0)&&(timeleft!=0)) || ((timeleft <= 3) && (timeleft >= 1))) {
		auto test = std::find(m_secs.begin(), m_secs.end(), timeleft);
		if (test == m_secs.end()) {
			if (timeleft == 1) {
				std::cout << std::to_string(timeleft) + " second left!" << '\n';
			}
			else {
			std::cout << std::to_string(timeleft) + " seconds left!" << '\n';
		}
			m_secs.push_back(timeleft);
		}
	}
	//Game ends when all blocks are played or when there is no time left. Accesing GameState to get the stats
	if (((playedblocks > 69) || (timeleft <= 0))&& (gameover==false)) {
		gameover = true;
		//graphics::drawText(x, y, 1.4f, "Game over! Total score: " + std::to_string(m_state->getScore()), m_textbrush);
		std::cout << "Game Over! Total Score: " + std::to_string(m_state->getScore()) << '\n';
		std::cout << "You got "+std::to_string(m_state->corrects) + " blocks right, but you made "+std::to_string(m_state->mistakes)+" mistakes!" << '\n';
		//destruction of the player after game is over
		m_state->getPlayer()->~Player();
	}
	if (interection) {
		//i<70 is used so as to only colour the ball blocks and not the invisible bottom blocks at the end of the vector
		if (i < 70) {
			//deciding the score based on if the Block Code matches the Atcive Player Code. Correct play counts for 2, wrong play deduces 1 point.
			if (played[i] == 0) {
				if (answer[i]) {
					graphics::drawRect(x, y, 1.4f * m_block_size, 1.4f * m_block_size, m_block_intersectedbrush_correct);
					played[i] = 2;
					std::cout << "+2 points!" << '\n';
					//graphics::drawText(x, y, 1.4f, "Correct!", m_textbrush);
					graphics::playSound(m_state->getFullAssetPath("correct.mp3"), 0.2f/*entash*/);
				}
				else {
					graphics::drawRect(x, y, 1.4f * m_block_size, 1.4f * m_block_size, m_block_intersectedbrush_wrong);
					played[i] = -1;
					std::cout << "-1 point :(" << '\n';
					//graphics::drawText(x, y, 1.4f, "Wrong!", m_textbrush);
					graphics::playSound(m_state->getFullAssetPath("wrong.mp3"), 0.1f/*entash*/);
				}
				playedblocks++;
				m_state->updateScore(played[i]);
				
			}
			//handles already decided blocks based on if their BlockScore is not 0. Just colours them, no score
			else if (played[i] == 2) {
				graphics::drawRect(x, y, 1.4f * m_block_size, 1.4f * m_block_size, m_block_intersectedbrush_correct);
			}
			else {
				graphics::drawRect(x, y, 1.4f * m_block_size, 1.4f * m_block_size, m_block_intersectedbrush_wrong);
			}
		}
		//this is about the bottom blocks.
		else {
			graphics::drawRect(x, y, 1.4f * m_block_size, 1.4f * m_block_size, m_invisible_brush);
		}
	}
	//this is for not intersected blocks
	else {
		if (i < 70) {
			graphics::drawRect(x, y, 1.4f * m_block_size, 1.4f * m_block_size, m_block_brush);
		}
		else {
			graphics::drawRect(x, y, 1.4f * m_block_size, 1.4f * m_block_size, m_invisible_brush);
		}
	}
	
	if (m_state->m_debugging)
		graphics::drawRect(x, y, m_block_size, m_block_size, m_block_brush_debug);
}

void Level::checkCollisions()
{
	int i = -1;
	//checks down-collissions when they occure and updates tge answer array based on if the player code matches the block code
	for (auto& box : m_blocks) //reference kai oxi copy
	{
		i++;
		float offset = 0.0f;
		if (offset = m_state->getPlayer()->intersectDown(box))
		{
			//updating position and immobilizes the player (velocity=0)
			m_state->getPlayer()->m_pos_y += offset;


			m_state->getPlayer()->m_vy = 0.0f;
			intersected[i] = true;
			if (m_state->getPlayer()->getActiveCode() == BlockCodes[i]) {
				answer[i] = true;
			}
			else {
				answer[i] = false;
			}

			//std::cout << answer[i] << '\n';

			//graphics::playSound(m_state->getFullAssetPath("correct.mp3"), 0.5f/*entash*/);
			break;
		}
	}
	//sideways collisions do not interest us for score, just for position and velocity updating
	for (auto& box : m_blocks) //reference kai oxi copy
	{
		float offset = 0.0f;
		if (offset = m_state->getPlayer()->intersectSideways(box))
		{
			m_state->getPlayer()->m_pos_x += offset;
			m_state->getPlayer()->m_vx = 0.0f;
			break;
		}
	}

}

void Level::update(float dt)
{
	if (m_state->getPlayer()->isActive()) //update player's position
		m_state->getPlayer()->update(dt);
	checkCollisions();

	GameObject::update(dt);
}


void Level::draw()
{
	//draws background
	float w = m_state->getCanvasWidth();
	float h = m_state->getCanvasWidth();
	float offset_x = m_state->m_global_offset_x/3.0f + w/2.0f;//centered background
	float offset_y = m_state->m_global_offset_y/3.0f + h/2.0f;
	graphics::drawRect(offset_x, offset_y, w * 2.0f, h * 2.0f, m_brush_background);
	

	if (m_state->getPlayer()->isActive())
		m_state->getPlayer()->draw();// h draw tou level kalei th draw tou player

	//draws level's blocks
	for (int i = 0; i< m_blocks.size(); i++)
	{
		drawBlock(i, intersected[i],answer,BlockScore);
	}
	
}

void Level::init()
{
	//initializing if not null
	for (auto p_gob : m_static_objects)
		if (p_gob) p_gob->init();

	for (auto p_gob : m_dynamic_objects)
		if (p_gob) p_gob->init();

	//Creates set of blocks ONCE
	if (a) {
		BlockCreator(a);
		a = false;
	}


	
		
	//brushes initializing
	m_block_brush.outline_opacity = 0.0f;
	m_block_brush.fill_opacity = 1.0f;


	SETCOLOR(m_block_intersectedbrush_correct.fill_color, 0.0f, 1.0f, 0.0f);
	m_block_intersectedbrush_correct.outline_opacity = 0.0f;
	m_block_intersectedbrush_correct.fill_opacity = 1.0f;

	SETCOLOR(m_block_intersectedbrush_wrong.fill_color, 1.0f, 0.0f, 0.0f);
	m_block_intersectedbrush_wrong.outline_opacity = 0.0f;
	m_block_intersectedbrush_wrong.fill_opacity = 1.0f;
	
	m_invisible_brush.fill_opacity = 0.0f;
	m_invisible_brush.outline_opacity = 0.0f;
	SETCOLOR(m_block_brush_debug.fill_color, 0.0f, 0.0f, 0.0f);
	SETCOLOR(m_block_brush_debug.outline_color, 0.0f, 0.0f, 0.0f);

	m_textbrush.outline_opacity = 0.5f;
	m_textbrush.fill_opacity = 1.0f;
	SETCOLOR(m_textbrush.fill_color, 0.2f, 0.0f, 1.0f);
	SETCOLOR(m_textbrush.outline_color, 1.0f, 0.0f, 0.5f);


}

//background brush initializing
Level::Level(const std::string& name)
	: GameObject(name)
{

	m_brush_background.outline_opacity = 0.0f;
	m_brush_background.texture = m_state->getFullAssetPath("cl.png");
}

//destructor
Level::~Level()
{
	for (auto p_gob : m_static_objects)
		if (p_gob) delete p_gob;

	for (auto p_gob : m_dynamic_objects)
		if (p_gob) delete p_gob;


}
