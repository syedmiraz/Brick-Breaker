#include <iostream>
#include <fstream>
#include <graphics.h>
#include <conio.h>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <dos.h>

using namespace std;

// Global variables for score, lives, and block state
int score = 0;
int life = 2;
int blocks[4][7];
int highScore = 0;

int scoreX = 10;
int scoreY = 40;

// Function declarations
void gameLoop();
void setupBlocks();
void DrawBackgroundStart();
void DrawBackground();
void drawScore();
void drawLife();
void drawAllBlocks(int screenWidth, int screenHeight);
void checkWallAndPaddleCollision(int &x, int &y, int &dx, int &dy, int radius,
                                 int barX, int barY, int barWidth, int barHeight,
                                 int screenWidth, int screenHeight);
int loadHighScore();
void saveHighScore(int currentScore);

// Draw the starting background image
void DrawBackgroundStart()
{
    int screenWidth = getmaxx();
    int screenHeight = getmaxy();

    readimagefile("Ajoy Bhai.jpg", 0, 0, screenWidth, screenHeight);
}

// Draw the game background image
void DrawBackground()
{
    int screenWidth = getmaxx();
    int screenHeight = getmaxy();

    readimagefile("Shooter.png", 0, 0, screenWidth, screenHeight);
}

// Setup blocks for the game (initialize all blocks as active)
void setupBlocks()
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 7; j++)
        {
            blocks[i][j] = 1; // 1 means block is visible/active
        }
    }
}

// Load high score from file
int loadHighScore()
{
    ifstream file("score.txt");  // open file to read
    int hs = 0;
    if (file >> hs)
    {
        return hs;
    }
    return 0;  // return 0 if file not found or empty
}

// Save high score to file if current score is higher
void saveHighScore(int currentScore)
{
    if (currentScore > highScore)
    {
        ofstream file("score.txt");  // open file to write
        file << currentScore;
        highScore = currentScore;
    }
}

// Draw current score on the screen
void drawScore()
{
    setcolor(WHITE);
    char scoreText[20];
    sprintf(scoreText, "Score : %d", score);
    outtextxy(scoreX, scoreY, scoreText);
}

// Draw remaining lives as filled white circles
void drawLife()
{
    int startX = 20;
    int startY = 20;
    int radius = 10;
    int gap = 10;
    setcolor(WHITE);

    for (int i = 0; i < life; i++)
    {
        circle(startX + i * (radius * 2 + gap), startY, radius);
        setfillstyle(SOLID_FILL, WHITE);
        floodfill(startX + i * (radius * 2 + gap) + 1, startY + 1, WHITE);
    }
}

// Draw all active blocks with different colors based on their row
void drawAllBlocks(int screenWidth, int screenHeight)
{
    int startX = 100, startY = 30;
    int rows = 4, cols = 7, gap = 5;

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (blocks[i][j] == 1) // Draw only if block is active
            {
                int x1 = startX + j * (60 + gap);
                int y1 = startY + i * (30 + gap);

                int color;
                if (i == 0)
                    color = BLUE;
                else if (i == 1)
                    color = RED;
                else if (i == 2)
                    color = YELLOW;
                else
                    color = GREEN;

                setcolor(WHITE);
                rectangle(x1, y1, x1 + 60, y1 + 30);
                setfillstyle(SOLID_FILL, color);
                floodfill(x1 + 1, y1 + 1, WHITE);
            }
        }
    }
}

// Check collision of ball with walls and paddle and update directions accordingly
void checkWallAndPaddleCollision(int &x, int &y, int &dx, int &dy, int radius,
                                 int barX, int barY, int barWidth, int barHeight,
                                 int screenWidth, int screenHeight)
{
    // Left and right wall collision
    if (x - radius <= 0 || x + radius >= screenWidth)
        dx = -dx;

    // Top wall collision
    if (y - radius <= 0)
        dy = -dy;

    // Paddle collision (only when ball moving down)
    if (dy > 0 && y + radius >= barY && y + radius <= barY + barHeight)
    {
        if ((x >= barX && x <= barX + barWidth) || (x + radius >= barX && x + radius <= barX + barWidth))
        {
            dy = -dy;  // reverse y direction
        }
    }
}

// Game start screen with background and start message
void GameStart()
{
    int screenWidth = getmaxx();
    int screenHeight = getmaxy();

    while (true)
    {
        DrawBackgroundStart();

        setcolor(YELLOW);
        outtextxy(screenWidth / 2 - 150, screenHeight / 2, "Press ENTER to Start the GAME");

        if (kbhit())
        {
            char ch = getch();
            if (ch == 13) // Enter key
            {
                gameLoop();
                break; // Exit start screen loop after game ends
            }
        }

        delay(50); // To reduce CPU usage
    }
}

// Main game loop
void gameLoop()
{
    int screenWidth = getmaxx();
    int screenHeight = getmaxy();

    // Paddle size and position
    int barWidth = 100;
    int barHeight = 10;
    int barX = (screenWidth / 2) - (barWidth / 2);
    int barY = screenHeight - barHeight - 30;

    // Ball initial position and velocity
    int radius = 10;
    int x = barX + barWidth / 2;
    int y = barY - radius;
    int dx = 7, dy = -7;

    setupBlocks();

    int page = 0;  // For double buffering

    bool click = false;      // Whether ball has been launched
    bool ballLaunched = false;

    int blockHitCounter = 0; // Count how many blocks have been hit

    while (true)
    {

        setactivepage(page);
        cleardevice();

        drawScore();
        drawLife();
        drawAllBlocks(screenWidth, screenHeight);

        // Ball and paddle collision check and movement control
        if (kbhit())
        {
            char input = getch();

            if (input == 0 || input == 224) // Special keys
            {
                input = getch();

                if (input == 72) // Up arrow - launch ball
                {
                    ballLaunched = true;
                    click = true;
                }
                else if ((input == 75 || input == 'a' || input == 'A') && barX >= 5) // Left arrow or A
                {
                    if (barX - 30 < 10)
                        barX -= 10;
                    else
                        barX -= 30;

                    // If ball not launched, move ball with paddle
                    if (!ballLaunched)
                    {
                        x = barX + barWidth / 2;
                        y = barY - radius;
                    }
                }
                else if ((input == 77 || input == 'd' || input == 'D') && barX + barWidth < screenWidth) // Right arrow or D
                {
                    barX += 30;

                    if (!ballLaunched)
                    {
                        x = barX + barWidth / 2;
                        y = barY - radius;
                    }
                }
            }
            else
            {
                if (input == 27) // ESC to quit
                    break;
            }
        }

        // Move ball if launched
        if (click)
        {
            x += dx;
            y += dy;
        }

        // Wall collision for ball
        if (x - radius <= 0 || x + radius >= screenWidth)
            dx = -dx;

        if (y - radius <= 0)
            dy = -dy;

        // Paddle collision (when ball is falling)
        if (dy > 0 && y + radius >= barY && y + radius <= barY + barHeight)
        {
            if ((x >= barX && x <= barX + barWidth) || (x + radius >= barX && x + radius <= barX + barWidth))
            {
                dy = -dy;
            }
        }

        // Ball falls below the paddle (lose life)
        else if (y - radius > screenHeight)
        {
            life--;

            if (life < 0)
            {
                // Save high score and show game over screen
                saveHighScore(score);

                setactivepage(page);
                setvisualpage(page);
                page = 1 - page;
                cleardevice();

                DrawBackground();

                setcolor(WHITE);
                outtextxy(screenWidth / 2 - 60, screenHeight / 2, "GAME OVER");

                outtextxy(screenWidth - 230 ,screenHeight-20, "Developed By MIRAZ and AJOY");
                char scoreText[30];
                sprintf(scoreText, "Your Score : %d", score);
                outtextxy(screenWidth / 2 - 130, screenHeight / 2 + 30, scoreText);

                char highText[30];
                sprintf(highText, "High Score : %d", highScore);
                outtextxy(screenWidth / 2 - 130, screenHeight / 2 + 50, highText);

                outtextxy(screenWidth / 2 - 130, screenHeight / 2 + 70, "Press R to Restart or ESC to Quit");

                int barCounter = 0; // Reset block counter for new game

                // Game Over input loop
                while (true)
                {
                    if (kbhit())
                    {
                        char ch = getch();
                        if (ch == 27) // ESC to quit
                            return;

                        if (ch == 'r' || ch == 'R') // Restart game
                        {
                            life = 2;
                            score = 0;
                            setupBlocks();

                            barWidth = 100;
                            barHeight = 10;
                            barX = (screenWidth / 2) - (barWidth / 2);
                            barY = screenHeight - barHeight - 30;

                            x = barX + barWidth / 2;
                            y = barY - radius;

                            dx = 7;
                            dy = -7;

                            scoreX = 10;
                            scoreY = 40;

                            drawScore();
                            click = false;
                            ballLaunched = false;

                            break; // Exit game over screen to start game loop again
                        }
                    }
                }
            }

            // Reset paddle and ball after losing a life
            setvisualpage(page);

            barWidth = 100;
            barHeight = 10;
            barX = (screenWidth / 2) - (barWidth / 2);
            barY = screenHeight - barHeight - 30;

            x = barX + barWidth / 2;
            y = barY - radius;

            dx = 7;
            dy = -7;

            click = false;
            ballLaunched = false;

            setactivepage(page);
            setvisualpage(page);
            page = 1 - page;

            delay(20); // Small pause after life lost
        }

        // Block collision detection
        int startX = 100, startY = 30;
        int rows = 4, cols = 7, gap = 5;

        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                if (blocks[i][j] == 1)
                {
                    int blockX = startX + j * (60 + gap);
                    int blockY = startY + i * (30 + gap);

                    // Check if ball is touching the block
                    if ((x >= blockX && x <= blockX + 60 &&
                            y >= blockY && y <= blockY + 30) ||
                            (x + radius >= blockX && x - radius <= blockX + 60 &&
                             y + radius >= blockY && y - radius <= blockY + 30))
                    {
                        blockHitCounter++;
                        blocks[i][j] = 0; // Remove the block
                        dy = -dy;         // Reverse vertical direction
                        score += 10;

                        goto end_of_collision_check; // Exit loops after collision
                    }
                }
            }
        }
end_of_collision_check:
        ;

        // If all blocks broken, reset blocks with animation
        if (blockHitCounter == 28)
        {
            setupBlocks();
            blockHitCounter = 0;

            for (int offset = -200; offset <= 0; offset += 10)
            {
                setactivepage(page);
                cleardevice();

                drawScore();
                drawLife();

                int tempStartY = 10 + offset;
                int rows = 4, cols = 7, gap = 5;
                int startX = 100;

                // Draw blocks with sliding animation
                for (int i = 0; i < rows; i++)
                {
                    for (int j = 0; j < cols; j++)
                    {
                        if (blocks[i][j] == 1)
                        {
                            int x1 = startX + j * (60 + gap);
                            int y1 = tempStartY + i * (30 + gap);

                            int color;
                            if (i == 0)
                                color = RED;
                            else if (i == 1)
                                color = YELLOW;
                            else if (i == 2)
                                color = GREEN;
                            else
                                color = BLUE;

                            setcolor(WHITE);
                            rectangle(x1, y1, x1 + 60, y1 + 30);
                            setfillstyle(SOLID_FILL, color);
                            floodfill(x1 + 1, y1 + 1, WHITE);
                        }
                    }
                }

                // Move ball position
                x += dx;
                y += dy;

                // Check collisions again during animation
                checkWallAndPaddleCollision(x, y, dx, dy, radius,
                                            barX, barY, barWidth, barHeight,
                                            screenWidth, screenHeight);

                // Draw ball
                setcolor(WHITE);
                circle(x, y, radius);
                setfillstyle(SOLID_FILL, WHITE);
                floodfill(x + 1, y + 1, WHITE);

                // Draw paddle
                setcolor(WHITE);
                rectangle(barX, barY, barX + barWidth, barY + barHeight);
                setfillstyle(SOLID_FILL, WHITE);
                floodfill(barX + 1, barY + 1, WHITE);

                setvisualpage(page);
                page = 1 - page;

                delay(20);
            }
        }

        // Draw ball
        setcolor(WHITE);
        circle(x, y, radius);
        setfillstyle(SOLID_FILL, WHITE);
        floodfill(x + 1, y + 1, WHITE);

        // Draw paddle
        setcolor(WHITE);
        rectangle(barX, barY, barX + barWidth, barY + barHeight);
        setfillstyle(SOLID_FILL, WHITE);
        floodfill(barX + 1, barY + 1, WHITE);

        setvisualpage(page);
        page = 1 - page;

        delay(20);
    }
}

int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, ""); // Initialize graphics mode; BGI driver path if needed

    highScore = loadHighScore();

    GameStart();

    closegraph(); // Close graphics mode

    return 0;
}
