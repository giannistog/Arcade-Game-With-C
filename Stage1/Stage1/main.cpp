#include "sgg/graphics.h"
#include <stdio.h>
#include "util.h"
#include <string>
#include "gamestate.h"
#include <iostream>

//TOGIAS IOANNIS 3200196


void init() {
	GameState::getInstance()->init();
	
}

void draw() {
	GameState::getInstance()->draw();

}
void update(float dt) {
	GameState::getInstance()->update(dt);
}


int main(int argc, char** argv) 
{

	std::string input;
	bool go = false;
	while (!go) {
		std::cout << "Type Anything to play! ";;
		std::cin >> input;
		if (input.length()>0) {
			go = true;
		}
	}
	if (go) {
		graphics::createWindow(800, 800, "Face & Ball Game");

		init();

		graphics::setDrawFunction(draw);
		graphics::setUpdateFunction(update);

		graphics::setCanvasSize(GameState::getInstance()->getCanvasWidth(), GameState::getInstance()->getCanvasHeight());
		graphics::setCanvasScaleMode(graphics::CANVAS_SCALE_FIT);

		graphics::startMessageLoop();


		return 0;
	}
	
}