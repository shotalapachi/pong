#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <iostream>

struct Vec2 {
  float x;
  float y;
};

int main() {

  SDL_Init(SDL_INIT_VIDEO);
  SDL_Window *window;
  SDL_Renderer *renderer;

  int width = 640;
  int height = 480;
  Uint32 window_flags = SDL_WINDOW_RESIZABLE;

  SDL_CreateWindowAndRenderer("Pong", width, height, SDL_WINDOW_RESIZABLE,
                              &window, &renderer);

  SDL_GetWindowSizeInPixels(window, &width, &height);
  // game variables
  Vec2 player1;
  Vec2 player2;
  Vec2 ball;
  float ballRadius = 8;
  float ball_speed = 200;
  float player1_speed = 200;
  float player2_speed = 200;
  float pH = 90;
  float pW = pH / 8;

  int arenaBorder = 0;

  float arenaRectx = arenaBorder;
  float arenaRecty = arenaBorder;
  float arenaRectw = width - arenaBorder * 2 - 2;
  float arenaRecth = height - arenaBorder * 2 - 2;

  player1.x = arenaRectx + pW;
  player1.y = arenaRecth / 2 - pH / 2;

  player2.x = arenaRectw - 2 * pW;
  player2.y = arenaRecth / 2 - pH / 2;

  ball.x = (float)width / 2;
  ball.y = (float)height / 2;
  float ball_vx;
  float ball_vy;

  const bool *keys;
  keys = SDL_GetKeyboardState(NULL);

  Uint64 curMs, prevMs;
  prevMs = SDL_GetTicks();

  srand(time(NULL));
  int random = rand() % 2;
  ball_vx = random == 0 ? -ball_speed : ball_speed;
  ball_vy = ball_vx / 2;

  bool running = true;
  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        running = false;
        break;
      }
      if (event.type == SDL_EVENT_KEY_DOWN) {
        if (event.key.key == SDLK_ESCAPE) {
          running = false;
          break;
        }
      }
    }

    curMs = SDL_GetTicks();
    const float dt = (curMs - prevMs) / 1000.0f;
    prevMs = curMs;
    // player 1
    if (keys[SDL_SCANCODE_W]) {
      if (player1.y > arenaRecty)
        player1.y -= player1_speed * dt;
    }
    if (keys[SDL_SCANCODE_S]) {
      if (player1.y < arenaRecth - pH)
        player1.y += player1_speed * dt;
    }
    // player 2
    if (keys[SDL_SCANCODE_UP]) {
      if (player2.y > arenaRecty)
        player2.y -= player2_speed * dt;
    }
    if (keys[SDL_SCANCODE_DOWN]) {
      if (player2.y < arenaRecth - pH)
        player2.y += player2_speed * dt;
    }
    // ball
    ball.x += ball_vx * dt;
    ball.y += ball_vy * dt;

    if (ball.x < arenaRectx) {
      std::cout << "P1 lost";
      running = false;
    }
    if (ball.x > arenaRectw) {
      std::cout << "P2 lost";
      running = false;
    }
    if (ball.y < arenaRecty) {
      ball.y = arenaRecty;
      ball_vy = -ball_vy;
    }
    if (ball.y + ballRadius > arenaRecth) {
      ball.y = arenaRecth - ballRadius;
      ball_vy = -ball_vy;
    }

    if (ball.x < player1.x + pW && ball.x + ballRadius > player1.x &&
        ball.y < player1.y + pH && ball.y + ballRadius > player1.y) {
      ball_vx = -ball_vx;
    }
    if (ball.x < player2.x + pW && ball.x + ballRadius > player2.x &&
        ball.y < player2.y + pH && ball.y + ballRadius > player2.y) {
      ball_vx = -ball_vx;
    }

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    // player 1
    SDL_FRect player1_rect;
    player1_rect.x = player1.x;
    player1_rect.y = player1.y;
    player1_rect.w = pW;
    player1_rect.h = pH;
    SDL_RenderFillRect(renderer, &player1_rect);

    // player 2
    SDL_FRect player2_rect;
    player2_rect.x = player2.x;
    player2_rect.y = player2.y;
    player2_rect.w = pW;
    player2_rect.h = pH;
    SDL_RenderFillRect(renderer, &player2_rect);

    // ball
    SDL_FRect ball_rect;
    ball_rect.x = ball.x;
    ball_rect.y = ball.y;
    ball_rect.w = ballRadius;
    ball_rect.h = ballRadius;
    SDL_RenderFillRect(renderer, &ball_rect);

    SDL_FRect arenaRect;
    arenaRect.x = arenaRectx;
    arenaRect.y = arenaRecty;
    arenaRect.w = arenaRectw;
    arenaRect.h = arenaRecth;

    SDL_RenderRect(renderer, &arenaRect);

    SDL_RenderPresent(renderer);
  }
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
