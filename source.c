#include "./snake.app/Contents/Resources/StrippedRaylib/src/raylib.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#define CLOCK_DIVISOR /*-->*/ CLOCKS_PER_SEC * 1000
char GetDirectionNum(char Direction)
{
    switch (Direction)
    {
    case ('r'):
        return 1;
    case ('d'):
        return 10;
    case ('l'):
        return -1;
    case ('u'):
        return -10;
    default:
        return 'i';
    }
}
char GetRealDirectionArray(char HumanDirection)
{
    switch (HumanDirection)
    {
    case ('r'):
        return (char)0b11; // Syntax: Horizontal, Positive
    case ('d'):
        return (char)0b01;
    case ('l'):
        return (char)0b10;
    case ('u'):
        return (char)0b00;
    default:
        return (char)0b100;
    }
}
void FloatToStr(char Str[20])
{
}
void ShowDeathScreen(bool PlayerWon, Sound SoundToPlay)
{
    // draw "You Died!" screen
    PlaySound(SoundToPlay);
    SetTargetFPS(30);
    while (!WindowShouldClose() && !IsKeyDown(KEY_ENTER))
    {
        BeginDrawing();
        ClearBackground(BLACK);
        if (!PlayerWon)
            DrawText("You Died!", GetScreenWidth() * 0.5 - 10, GetScreenHeight() * 0.5 + 10, 30, WHITE);
        else
            DrawText("You Won!", GetScreenWidth() * 0.5 - 10, GetScreenHeight() * 0.5 + 10, 30, WHITE);
        EndDrawing();
    }
    SetTargetFPS(64);
}
int main()
{
    // initializations
    // random
    srand(time(NULL));
    // Raylib
    InitWindow(830, 830, "Snake: v0.2.5");
    SetWindowMinSize(830, 830);
    SetWindowState(FLAG_WINDOW_RESIZABLE);
    SetTargetFPS(64);
    //  RL audio
    InitAudioDevice();
    Sound BiteSound = LoadSound("/Users/shared/Bite.ogg"); // when launching from .app, pwd is '/'
    Sound WinSound = LoadSound("/Users/shared/Win.ogg");
    Sound LossSound = LoadSound("/Users/shared/Lose.ogg");
    // animations,.
    double DeltaTimeSum = 0.0;
    char AnimationAddend;
    double Offset_DeltaTime = 0.0;
    // Grid
    char Grid[100];
    short i = -1;
    while (i++ < 100)
        Grid[i] = ' ';
    Grid[0] = 'r';
    Grid[1] = 'r';
    // Head
    char HeadFacingDirection = 'r';
    char HeadLocation = 1;
    char PrevHeadLocation = 0;
    // Tail
    char TailFacingDirection = 'r';
    char TailLocation = 0;
    bool TailShouldChangeDirectionsNextFrame = 0;
    char DirNum;
    // apple
    bool ApplePickedUpThisFrame = false;
    // misc.
    clock_t Timer;
    u_int8_t SnakeLength = 2;
    while (1)
    {
        DirNum = rand() % 100; // DirNum is AppleLocation in this case
        if (Grid[DirNum] == ' ')
        {
            Grid[DirNum] = 'a';
            break;
        }
    }
    // Body defs
    // main loop
    while (!WindowShouldClose())
    {
        Timer = clock();
        BeginDrawing();
        // get inputs
        if (IsKeyDown(KEY_S) && HeadFacingDirection != 'u' && HeadFacingDirection != 'd')
            Grid[HeadLocation] = 'd';
        else if (IsKeyDown(KEY_A) && HeadFacingDirection != 'r' && HeadFacingDirection != 'l')
            Grid[HeadLocation] = 'l';
        else if (IsKeyDown(KEY_W) && HeadFacingDirection != 'd' && HeadFacingDirection != 'u')
            Grid[HeadLocation] = 'u';
        else if (IsKeyDown(KEY_D) && HeadFacingDirection != 'l' && HeadFacingDirection != 'r')
            Grid[HeadLocation] = 'r';
        if (DeltaTimeSum >= 0.1249975 + Offset_DeltaTime)
        {
            // comms //input --> head
            HeadFacingDirection = Grid[HeadLocation];
            // tail!
            if (!ApplePickedUpThisFrame) // if apple picked up, the tail should pause for 1 tick
            {
                // Calculate TailFacingDirection
                if (TailShouldChangeDirectionsNextFrame)
                    TailFacingDirection = Grid[TailLocation];
                // determine TailShouldChangeDirectionsNextFrame
                TailShouldChangeDirectionsNextFrame = Grid[TailLocation + GetDirectionNum(TailFacingDirection)] != TailFacingDirection;
                if (TailFacingDirection == ' ')
                {
                    TailFacingDirection = Grid[TailLocation + GetDirectionNum(TailFacingDirection)];
                }
                // tail
                DirNum = GetDirectionNum(TailFacingDirection);
                TailLocation += DirNum;
                Grid[TailLocation - DirNum] = ' ';
            }
            // apple placement logic
            else
            {
                ApplePickedUpThisFrame = false;
                SnakeLength++;
                PlaySound(BiteSound);
                while (1)
                {
                    DirNum = rand() % 100; // DirNum is AppleLocation in this case
                    if (Grid[DirNum] == ' ')
                    {
                        Grid[DirNum] = 'a';
                        break;
                    }
                }
            }
            // Move head, update Grid (part II)
            PrevHeadLocation = HeadLocation;
            DirNum = (char)GetDirectionNum(HeadFacingDirection);
            if (Grid[HeadLocation + DirNum] == 'a')
                ApplePickedUpThisFrame = true;
            if (Grid[HeadLocation + DirNum] == ' ' || Grid[HeadLocation + DirNum] == 'a') // Loss detection (hit self)
            {
                Grid[HeadLocation] = HeadFacingDirection;
                HeadLocation += GetDirectionNum(HeadFacingDirection);
                Grid[HeadLocation] = HeadFacingDirection;
            }
            else
            {
                ShowDeathScreen(false, LossSound); // You Died!
                // check if death screen stopped due to window closing
                if (WindowShouldClose())
                    break;
                // reset vars
                // tail
                TailLocation = 0;
                TailShouldChangeDirectionsNextFrame = 0;
                TailFacingDirection = 'r';
                // head
                PrevHeadLocation = 0;
                HeadLocation = 1;
                HeadFacingDirection = 'r';
                // Grid
                i = -1;
                while (i++ < 100)
                    Grid[i] = ' ';
                Grid[0] = 'r';
                Grid[1] = 'r';
                // apple
                ApplePickedUpThisFrame = false;
                while (1)
                {
                    DirNum = rand() % 100; // DirNum is AppleLocation in this case
                    if (Grid[DirNum] == ' ')
                    {
                        Grid[DirNum] = 'a';
                        break;
                    }
                }
            }
            // detect side wall collision
            if ((Grid[HeadLocation] == 'r' || Grid[HeadLocation] == 'l') && (int)(HeadLocation / 10) != (int)(PrevHeadLocation / 10))
            {

                ShowDeathScreen(false, LossSound); // You Died!
                // check if death screen stopped due to window closing
                if (WindowShouldClose())
                    break;
                // reset vars
                // tail
                TailLocation = 0;
                TailShouldChangeDirectionsNextFrame = 0;
                TailFacingDirection = 'r';
                // head
                PrevHeadLocation = 0;
                HeadLocation = 1;
                HeadFacingDirection = 'r';
                // Grid
                i = -1;
                while (i++ < 100)
                    Grid[i] = ' ';
                Grid[0] = 'r';
                Grid[1] = 'r';
                // apple
                ApplePickedUpThisFrame = false;
                while (1)
                {
                    DirNum = rand() % 100; // DirNum is AppleLocation in this case
                    if (Grid[DirNum] == ' ')
                    {
                        Grid[DirNum] = 'a';
                        break;
                    }
                }
            }
            // win condition
            if (SnakeLength == 100)
            {
                ShowDeathScreen(true, WinSound);
                // check if death screen stopped due to window closing
                if (WindowShouldClose())
                    break;
                // reset vars
                // tail
                TailLocation = 0;
                TailShouldChangeDirectionsNextFrame = 0;
                TailFacingDirection = 'r';
                // head
                PrevHeadLocation = 0;
                HeadLocation = 1;
                HeadFacingDirection = 'r';
                // Grid
                i = -1;
                while (i++ < 100)
                    Grid[i] = ' ';
                Grid[0] = 'r';
                Grid[1] = 'r';
                // apple
                ApplePickedUpThisFrame = false;
                while (1)
                {
                    DirNum = rand() % 100; // DirNum is AppleLocation in this case
                    if (Grid[DirNum] == ' ')
                    {
                        Grid[DirNum] = 'a';
                        break;
                    }
                }
            }
        }
        // update animation state (DeltaTimeSum)
        if (DeltaTimeSum >= 0.1249975 + Offset_DeltaTime)
        {
            // printf("%f mspf (ticked frame)\n", ((float)(clock() - Timer)) / CLOCK_DIVISOR);
            DeltaTimeSum = GetFrameTime();
            Offset_DeltaTime = DeltaTimeSum;
        }
        else
        {
            // if (GetFrameTime() < 0.015625f)
            //     DeltaTimeSum += 0.015625f;
            // else
            DeltaTimeSum += GetFrameTime();
            // printf("%f mspf \n", ((float)(clock() - Timer)) / CLOCK_DIVISOR);
        }
        // Draw!
        i = -1;
        // draw init

        ClearBackground(BLACK);
        // draw loop
        i = -1;
        while (i++ < 100)
        {
            // red apple
            if (Grid[i] == 'a')
                DrawRectangle((i % 10) * 83, (int)(i * 0.1) * 83, 83, 83, (Color){255, 0, 0, 255});
            // green snake
            else if (Grid[i] != ' ')
            {
                DirNum = GetRealDirectionArray(Grid[i]); // Syntax: Horizontal, Positive
                AnimationAddend = ((DirNum & 0b1) - (1 - (DirNum & 0b1))) * (DeltaTimeSum - Offset_DeltaTime) * 664;
                if (DirNum & 0b10)
                    DrawRectangle((i % 10) * 83 + AnimationAddend,                       // changed line
                                  (int)(i * 0.1) * 83, 83, 83, (Color){0, 255, 0, 255}); // Horizontal
                else
                    DrawRectangle((i % 10) * 83,
                                  (int)(i * 0.1) * 83 + AnimationAddend, 83, 83, (Color){0, 255, 0, 255}); // vertical // changed line
            }
        }
        // white outline
        DrawLine(831, 0, 831, 831, WHITE);
        DrawLine(831, 831, 0, 831, WHITE);
        // score
        // FPS / Debug
        DrawFPS(0, 0);
        EndDrawing();
    }
    // ends
    UnloadSound(BiteSound);
    CloseAudioDevice();
    CloseWindow(); // Makes Raylib happy
    return 0;
}