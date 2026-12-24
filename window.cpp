#include "raylib.h"

const int WORK_SECONDS = 25 * 60;
const int BREAK_SECONDS = 5 * 60;
const int LONG_BREAK_SECONDS = 15 * 60;
const int SESSIONS = 4;

// const int BREAK_SECONDS = 3;
// const int LONG_BREAK_SECONDS = 6;
// const int WORK_SECONDS = 5;
// const int SESSIONS = 4;

enum class Mode
{
    Work,
    Break,
    LongBreak,
    Done
};

struct Timer
{
    Mode currMode = Mode::Work;
    int secondsLeft = WORK_SECONDS;
    bool running = false;
    int FinSess = 0;
    int FinPomodoro = 0;
    double elapsed = 0;
};

void nextMode(Timer &t)
{
    if (t.currMode == Mode::Work)
    {
        t.FinSess += 1;
        if (t.FinSess % SESSIONS == 0)
        {
            t.currMode = Mode::LongBreak;
            t.secondsLeft = LONG_BREAK_SECONDS;
            t.FinPomodoro += 1;
        }
        else
        {
            t.currMode = Mode::Break;
            t.secondsLeft = BREAK_SECONDS;
        }
    }
    else if (t.FinPomodoro == SESSIONS)
    {
        t.currMode = Mode::Done;
        t.running = false;
        t.secondsLeft = 0;
    }
    else
    {
        t.currMode = Mode::Work;
        t.secondsLeft = WORK_SECONDS;
    }
}

void toggle(Timer &t)
{
    if (t.currMode != Mode::Done)
        t.running = !t.running;
}

void tick(Timer &t)
{
    if (t.running && t.secondsLeft > 0)
    {
        t.secondsLeft = t.secondsLeft - 1;
    }
}

bool isHover(Rectangle button)
{
    return CheckCollisionPointRec(GetMousePosition(), button);
}

bool isPressed(Rectangle button)
{
    return isHover(button) && IsMouseButtonDown(MOUSE_BUTTON_LEFT);
}

bool isClicked(Rectangle button)
{
    return isHover(button) && IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
}

Color iconColor(Rectangle rec)
{
    if (isPressed(rec))
    {
        return LIGHTGRAY;
    }
    if (isHover(rec))
    {
        return WHITE;
    }
    return RED;
}

void drawButton(Rectangle rec)
{
    Color fillOut = RED;
    Color fillIn = WHITE;

    if (isHover(rec))
    {
        fillOut = MAROON;
        fillIn = LIGHTGRAY;
    }
    if (isPressed(rec))
    {
        fillOut = MAROON;
        fillIn = GRAY;
    }

    Rectangle innerrec = {rec.x + 5, rec.y + 5, rec.width - 10, rec.height - 10};

    DrawRectangleRec(rec, fillOut);
    DrawRectangleRec(innerrec, fillIn);
}

void reset(Timer &t)
{
    t = Timer{};
}

int main()
{
    Timer t;
    SetConfigFlags(FLAG_WINDOW_ALWAYS_RUN);
    InitWindow(800, 500, "Lomodoro");
    InitAudioDevice();
    SetTargetFPS(60);

    // Background
    Texture2D background = LoadTexture("LOMODORO.png");
    Rectangle source = {0, 0, (float)background.width, (float)background.height};
    Rectangle dest = {0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()};

    // Alarm
    Sound alarm1 = LoadSound("alarm.wav");
    Sound alarm2 = LoadSound("alarm2.wav");
    Sound alarm3 = LoadSound("alarm3.wav");

    float btnXPos = (GetScreenWidth() * 3 / 4) - 50;
    float btnYPos = (GetScreenHeight() * 1 / 6) + 20;
    Rectangle button = {btnXPos, btnYPos, 120, 70};
    Rectangle buttonInner1 = {button.x + 5, button.y + 5, button.width - 10, button.height - 10};
    Rectangle button2 = {btnXPos, btnYPos + 100, 120, 70};
    Rectangle button3 = {btnXPos, button2.y + 100, 120, 70};

    while (!WindowShouldClose())
    {
        // 1. input
        if (IsKeyPressed(KEY_SPACE)) // Press spacebar to pause and unpause
        {
            toggle(t);
        }
        else if (IsKeyPressed(KEY_R)) // PresS R to reset
        {
            reset(t);
        }

        // Pause/Unpause button
        if (isClicked(button))
        {
            toggle(t);
        }

        // reset
        if (isClicked(button2))
        {
            reset(t);
        }

        // switch mode
        if (isClicked(button3))
        {
            nextMode(t);
        }

        // 2. update
        if (t.running)
        {
            t.elapsed += GetFrameTime();
            if (t.elapsed >= 1.0)
            {
                t.elapsed -= 1.0;
                tick(t);
                if (t.secondsLeft == 0)
                {
                    Mode finished = t.currMode;
                    nextMode(t);

                    if (t.currMode == Mode::Done)
                    {
                        PlaySound(alarm1);
                    }
                    else if (finished == Mode::LongBreak)
                    {
                        PlaySound(alarm3);
                    }
                    else
                        PlaySound(alarm2);
                }
            }
        }

        // 3. draw
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawTexturePro(background, source, dest, Vector2{0, 0}, 0, WHITE);
        // DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(RAYWHITE, 0.6f));

        int minutes = t.secondsLeft / 60;
        int seconds = t.secondsLeft % 60;
        DrawText(TextFormat("%02d:%02d", minutes, seconds), 100, 200, 100, DARKGRAY);
        if (!t.running && t.currMode != Mode::Done)
        {
            DrawText("PAUSED", 170, 330, 30, GRAY);
        }
        if (t.currMode == Mode::Work)
        {
            DrawText("Work", 110, 80, 90, GRAY);
        }
        else if (t.currMode == Mode::Break)
        {
            DrawText("Break", 100, 80, 90, GRAY);
        }
        else if (t.currMode == Mode::LongBreak)
        {
            DrawText("Long Break", 90, 100, 50, GRAY);
        }
        else if (t.currMode == Mode::Done)
        {
            DrawText("Time's Up!", 90, 100, 50, GRAY);
        }
        DrawText("Press \"R\" to Reset", 82, 390, 30, GRAY);

        // Clickable items
        drawButton(button);
        drawButton(button2);
        drawButton(button3);

        if (t.running)
        {
            DrawRectangle(buttonInner1.x + 37, buttonInner1.y + 10, 15, 40, iconColor(button)); // pause button
            DrawRectangle(buttonInner1.x + 57, buttonInner1.y + 10, 15, 40, iconColor(button));
        }
        else
        {
            DrawTriangle(Vector2{buttonInner1.x + 45, button.y + 15},
                         Vector2{buttonInner1.x + 45, button.y + 55},
                         Vector2{buttonInner1.x + 70, button.y + 35}, iconColor(button));
        } // play button

        // reset button
        DrawText("Reset", button2.x + 18, button2.y + 20, 30, iconColor(button2));

        // Next
        DrawText("Next", button3.x + 25, button3.y + 20, 30, iconColor(button3));

        EndDrawing();
    }
    UnloadTexture(background);
    UnloadSound(alarm1);
    UnloadSound(alarm2);
    UnloadSound(alarm3);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}