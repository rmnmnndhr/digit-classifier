#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>
#include <Eigen/Dense>
#include "core/Engine.hpp"
#include "simpleNN/simpleNN"
#include "utils/Data.hpp"

int main(int argc, char* argv[]) 
{
    Engine *engine = new Engine();
    engine->init("Digit Recognization", 400, 400);
    engine->run();
    return 0;

    
}