#include <math.h>
#include <raylib.h>
#include <raymath.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define BALL_RADIUS 30
#define VOLUME_STEP 0.05
#define WINDOW_TITLE "BoucingBall"

typedef struct {
  Vector2 position;
  Vector2 velocity;
  uint8_t radius;
  Color color;
} ball_t;

typedef struct {
  Color bg_color;
  Font font;
  Music music;
  float volume;
} app_t;

void ball_movement_update(ball_t *ball, float dt);

int main(void) {

  InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE);
  InitAudioDevice();

  ball_t ball = (ball_t){
      .position =
          (Vector2){
              .x = GetRandomValue(BALL_RADIUS, WINDOW_WIDTH - BALL_RADIUS),
              .y = GetRandomValue(BALL_RADIUS, WINDOW_HEIGHT - BALL_RADIUS),
          },
      .velocity =
          (Vector2){
              .x = 500,
              .y = 500,
          },
      .radius = BALL_RADIUS,
      .color = RED,
  };
  TraceLog(LOG_INFO, "ball created successfully");

  app_t app = (app_t){
      .bg_color = RAYWHITE,
      .font = LoadFontEx("assets/JetBrainsMonoNerdFont-Bold.ttf", 50, 0, 250),
      .music = LoadMusicStream("assets/khaid.wav"),
      .volume = 1.0f,
  };
  if (!IsFontValid(app.font)) {
    TraceLog(LOG_WARNING, "Failed to load the font. Using the default one.");
  }
  if (!IsMusicValid(app.music)) {
    TraceLog(LOG_WARNING, "Failed to load the music");
    exit(EXIT_FAILURE);
  }

  PlayMusicStream(app.music);

  SetTargetFPS(60);

  bool is_running = true;
  bool pause = false;
  const char *pause_msg = "GAME PAUSED!";
  Vector2 size_msg =
      MeasureTextEx(app.font, pause_msg, (float)app.font.baseSize, 2);

  while (is_running && !WindowShouldClose()) {

    /* handle events */
    if (IsKeyPressed(KEY_ESCAPE)) {
      is_running = false;
    }

    if (IsKeyPressed(KEY_SPACE)) {
      pause = !pause;

      if (pause) PauseMusicStream(app.music);
      else ResumeMusicStream(app.music);

    }

    if (IsKeyPressed(KEY_UP)) {
      app.volume += VOLUME_STEP;

      if (app.volume > 1.0f) app.volume = 1.0f;

      SetMusicVolume(app.music, app.volume);
    }
    if (IsKeyPressed(KEY_DOWN)) {
      app.volume -= VOLUME_STEP;

      if (app.volume < 0.0f) app.volume = 0.0f;

      SetMusicVolume(app.music, app.volume);
    }

    /* updates */
    UpdateMusicStream(app.music);

    float dt = GetFrameTime();
    if (pause == false)
      ball_movement_update(&ball, dt);

    const double now = GetTime();
    const unsigned char red = (unsigned char)(255.0 * (0.5 + 0.5 * sinf(now)));
    const unsigned char green =
        (unsigned char)(255.0 * (0.5 + 0.5 * sinf(now + PI * 2 / 3)));
    const unsigned char blue =
        (unsigned char)(255.0 * (0.5 + 0.5 * sinf(now + PI * 4 / 3)));

    /* render */
    BeginDrawing();

    ClearBackground((Color){
        .a = 255,
        .r = red,
        .g = green,
        .b = blue,
    });

    DrawCircle(ball.position.x, ball.position.y, ball.radius, ball.color);
    if (pause)
      DrawTextEx(app.font, pause_msg,
                 (Vector2){.x = (WINDOW_WIDTH - size_msg.x) / 2,
                           .y = (WINDOW_HEIGHT - size_msg.y) / 2},
                 (float)app.font.baseSize, 2, MAROON);

    DrawTextEx(app.font, TextFormat("%.0f%%", app.volume * 100.00),
               (Vector2){
                   .x = 50,
                   .y = 50,
               },
               app.font.baseSize, 2, MAROON);

    EndDrawing();
  }

  /* cleanup */
  if (IsFontValid(app.font)) {
    UnloadFont(app.font);
  }
  if (IsMusicValid(app.music)) {
    UnloadMusicStream(app.music);
  }
  CloseAudioDevice();
  CloseWindow();

  return 0;
}

void ball_movement_update(ball_t *ball, float dt) {
  // v = d / t
  if (ball->position.x >= WINDOW_WIDTH - ball->radius) {
    ball->position.x = WINDOW_WIDTH - ball->radius;
    ball->velocity.x *= -1;
  }
  if (ball->position.x <= ball->radius) {
    ball->position.x = ball->radius;
    ball->velocity.x *= -1;
  }

  if (ball->position.y >= WINDOW_HEIGHT - ball->radius) {
    ball->position.y = WINDOW_HEIGHT - ball->radius;
    ball->velocity.y *= -1;
  }
  if (ball->position.y <= ball->radius) {
    ball->position.y = ball->radius;
    ball->velocity.y *= -1;
  }

  ball->position.x += ball->velocity.x * dt;
  ball->position.y += ball->velocity.y * dt;
}
