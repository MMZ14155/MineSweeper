#include <iostream>

#include <SDL3/SDL.h>

#include "UI/Pages/GamePage.h"
#include "UI/Pages/HomePage.h"

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) < 0) {
        LOG_ERROR(std::string("SDL initialization failed: ") + SDL_GetError());
        return 1;
    }

    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    if (!SDL_CreateWindowAndRenderer(
        "MineSweeper",
        1280,
        720,
        0,
        &window,
        &renderer
    )) {
        LOG_ERROR(std::string("Window or renderer creation failed: ") + SDL_GetError());
        SDL_Quit();
        return 1;
    }

    bool running = true;
    SDL_Event event;

    while (running) {
        HomePage homePage(renderer, 1280, 720);
        bool homeRunning = true;

        while (homeRunning) {
            while (SDL_PollEvent(&event)) {
                homePage.handleEvents(event);

                if (homePage.quitRequested()) {
                    homeRunning = false;
                }
            }

            homePage.update();
            homePage.render();

            SDL_Delay(16);
        }

        int selectedLevel = homePage.getSelectedLevel();
        if (selectedLevel != -1) {
            Difficulty selectedDifficulty = static_cast<Difficulty>(selectedLevel);
            GamePage gamePage(renderer, 1280, 720, selectedLevel, selectedDifficulty);
            bool gameRunning = true;

            while (gameRunning) {
                while (SDL_PollEvent(&event)) {
                    gamePage.handleEvents(event);

                    if (gamePage.quitRequested()) {
                        gameRunning = false;
                    }
                }

                gamePage.update();
                gamePage.render();

                SDL_Delay(16);
            }
        } else {
            running = false;
        }
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}