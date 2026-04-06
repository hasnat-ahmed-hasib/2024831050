#include <iostream>
#include <SDL3/SDL.h>

#define WIDTH 800
#define HEIGHT 800
//circle drawing
void draw_fcircle(SDL_Renderer *renderer, int radius, float CX, float CY)
{
    for (float x = CX - radius; x <= CX + radius; x++)
    {
        for (float y = CY - radius; y <= CY + radius; y++)
        {
            if ((x - CX) * (x - CX) + (y - CY) * (y - CY) <= radius * radius)
            {
                SDL_RenderPoint(renderer, x, y);
            }
        }
    }
}
// visual indicator
void draw_fcross(SDL_Renderer *renderer, int radius, float CX, float CY)
{
    //from left side
    float y = CY + radius;
    for (float x = CX - radius; x <= CX + radius; x++)
    {
        SDL_RenderPoint(renderer, x, y);
        y--;
    }
    //from right side
    float y1 = CY + radius;
    for (float x = CX + radius; x >= CX - radius; x--)
    {
        SDL_RenderPoint(renderer, x, y1);
        y1--;
    }
}

int main()
{

    SDL_Window *window = SDL_CreateWindow("Task_103", WIDTH, HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);

    SDL_Event event;
    int running = 1;

    int r1 = 200;
    int r2 = 50;

    float x1 = -100.0f, y1 = HEIGHT / 2.0;
    float x2 = WIDTH / 2.0, y2 = 0;

    float speed1 = 350.0f;
    float speed2 = 120.0f;

    int combined_radius = r1 + r2;

    Uint64  lastt= SDL_GetTicks();

    while (running)
    {
        //for motiion
        Uint64 ct = SDL_GetTicks();
        float dt = (ct - lastt) / 1000.0f;
        lastt = ct;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                running = 0;
            }
        }

        const bool *MovingKey = SDL_GetKeyboardState(NULL);

        if (MovingKey[SDL_SCANCODE_UP])
        {
            y2 = y2 - speed1 * dt;
        }
        if (MovingKey[SDL_SCANCODE_DOWN])
        {
            y2 = y2 +speed1 * dt;
        }
        if (MovingKey[SDL_SCANCODE_LEFT])
        {
            x2 = x2 - speed1 * dt;
        }
        if (MovingKey[SDL_SCANCODE_RIGHT])
        {
            x2 = x2 + speed1 * dt;
        }

        SDL_SetRenderDrawColor(renderer, 120, 120, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        draw_fcircle(renderer, r2, x2, y2);

        SDL_SetRenderDrawColor(renderer, 120, 120, 120, 255);
        draw_fcircle(renderer, r1, x1, y1);

        if ((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2) <= combined_radius * combined_radius)
        {
            SDL_Log("Circles are colliding");
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            draw_fcross(renderer, r1, x1, y1);
        }

        x1 = x1 + speed2 * dt;
        if (x1 >= 900)
        {
            x1 = -100;
        }

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}