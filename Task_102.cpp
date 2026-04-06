#include <iostream>
#include <SDL3/SDL.h>

#define WIDTH 800
#define HEIGHT 800
#define CX WIDTH / 2
#define CY HEIGHT / 2

void draw_circle(SDL_Renderer *renderer, int radius)
{
    SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
    for (int x = CX - radius; x <= CX + radius; x++)
    {
        for (int y = CY - radius; y <= CY + radius; y++)
        {
            if ((x - CX) * (x - CX) + (y - CY) * (y - CY) <= radius * radius)
            {
                SDL_RenderPoint(renderer, x, y);
            }
        }
    }
}

int main()
{

    SDL_Window *window = SDL_CreateWindow("Task_102", WIDTH, HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);

    SDL_Event event;
    int running = 1;

    int radius = 50;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                running = 0;
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        draw_circle(renderer, radius);

        if(radius!=400){
            radius++;
        }

        else{
            radius=50;
        }

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}