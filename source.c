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
    SetTargetFPS(20);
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
    SetTargetFPS(64);
    // draw loading
    BeginDrawing();
    ClearBackground(BLACK);
    DrawText("Loading...", 300, 300, 50, WHITE);
    EndDrawing();
    // legacy logic
    SetWindowMinSize(830, 830);
    SetWindowState(FLAG_WINDOW_RESIZABLE);
    //  RL audio
    InitAudioDevice();
    Sound BiteSound = LoadSound("/Users/shared/Bite.ogg"); // when launching from .app, pwd is '/'
    Sound WinSound = LoadSound("/Users/shared/Win.ogg");
    Sound LossSound = LoadSound("/Users/shared/Lose.ogg");
    // animations,.
    double DeltaTimeSum = 0.0;
    char AnimationAddend;
    double Offset_DeltaTime;
    char CurrentSearchSnakeLoc = 0;
    char PrevLocInSearch;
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
    char AppleLocation;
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
                Grid[HeadLocation] = HeadFacingDirection; // d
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
                SnakeLength = 2;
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
                SnakeLength = 2;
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
                SnakeLength = 2;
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
        // draw init
        ClearBackground(BLACK);
        // draw loop
        CurrentSearchSnakeLoc = TailLocation;
        PrevLocInSearch = TailLocation;
        i = -1;
        while (i++ < SnakeLength)
        {
            if (PrevLocInSearch == HeadLocation)
            {
                // 0.2.5 logic
                DirNum = GetRealDirectionArray(Grid[PrevLocInSearch]); // Syntax: Horizontal, Positive
                // check for overflow
                if (CurrentSearchSnakeLoc == HeadLocation)
                    DirNum = GetRealDirectionArray(Grid[HeadLocation]);
                // AnimationAddend = ((DirNum & 0b1) - (1 - (DirNum & 0b1))) * (DeltaTimeSum - Offset_DeltaTime) * 664 + 16;
                //  // draw legacy
                //  if (DirNum & 0b10)
                //      DrawRectangle((CurrentSearchSnakeLoc % 10) * 83 + AnimationAddend,
                //                    (int)(CurrentSearchSnakeLoc * 0.1) * 83, 64, 64, (Color){0, 255, 0, 255});
                //  else
                //      DrawRectangle((CurrentSearchSnakeLoc % 10) * 83, (int)(CurrentSearchSnakeLoc * 0.1) * 83 + AnimationAddend,
                //                    64, 64, (Color){0, 255, 0, 255});
                //  Pre-alpha, no animation drawing
                DrawRectangle((CurrentSearchSnakeLoc % 10) * 83, (int)(CurrentSearchSnakeLoc * 0.1) * 83, 64, 64, (Color){0, 255, 0, 255});
                break;
            }
            else
            {
                // Pre-alpha, no animation, core segment drawing
                DrawRectangle((CurrentSearchSnakeLoc % 10) * 83, (int)(CurrentSearchSnakeLoc * 0.1) * 83, 64, 64, (Color){0, 255, 0, 255});
                // directional segment
                DirNum = GetRealDirectionArray(Grid[PrevLocInSearch]); // Syntax: Horizontal, Positive
                AnimationAddend = ((DirNum & 0b1) - (1 - (DirNum & 0b1))) * (DeltaTimeSum - Offset_DeltaTime) * 664 + 16;
                // draw from vars
                if (DirNum & 0b10)
                    DrawRectangle((CurrentSearchSnakeLoc % 10) * 83 + AnimationAddend,
                                  (int)(CurrentSearchSnakeLoc * 0.1) * 83, 64 + AnimationAddend + 32, 64, (Color){0, 255, 0, 255});
                else
                    DrawRectangle((CurrentSearchSnakeLoc % 10) * 83 - 32, (int)(CurrentSearchSnakeLoc * 0.1) * 83 + AnimationAddend - 3,
                                  64, 64, (Color){0, 255, 0, 255});
                // end loop iteration
                PrevLocInSearch = CurrentSearchSnakeLoc;
                CurrentSearchSnakeLoc += GetDirectionNum(Grid[CurrentSearchSnakeLoc]);
            }
        }
        i = -1;
        while (i++ < 100) // TODO: Make AppleLocation, draw, and calculate collisions from there
        {
            // red apple
            if (Grid[i] == 'a')
                DrawRectangle((i % 10) * 83, (int)(i * 0.1) * 83, 83, 83, (Color){255, 0, 0, 255});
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
    UnloadSound(BiteSound); // Makes Raylib happy
    UnloadSound(WinSound);  // Makes Raylib happy
    UnloadSound(LossSound); // Makes Raylib happy
    CloseAudioDevice();     // Makes Raylib happy
    CloseWindow();          // Makes Raylib happy
    return 0;
}