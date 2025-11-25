#include<stdio.h>   // Standard I/O functions (printf, scanf, etc.)
#include<stdlib.h>  // Standard library functions (like exit, malloc)
#include<conio.h>   // Console input/output (kbhit, getch, clrscr, textcolor, cprintf)
#include<dos.h>     // DOS-specific functions (sound, delay, nosound)

#define H 15       // Height of the playfield
#define W 40       // Width of the playfield

// The playfield: a 2D array representing the game map
char playfield[H][W + 2] = {
    {""},
    {"......................................"},
    {".........................."},
    {".........................."},
    {".........................."},
    {".........................."},
    {".........................."},
    {"......................................"},
    {".........................."},
    {".........................."},
    {".........................."},
    {".........................."},
    {".........................."},
    {"......................................"},
    {""}};

// Global variables
int food_collect = 0;   // Number of food points collected
int game_end = 0;       // Game over flag
int py = 1, px = 1;     // Pac-Man's current row (py) and column (px)
int gy1 = 1, gx1 = 38;  // Ghost 1 coordinates
int gy2 = 13, gx2 = 1;  // Ghost 2 coordinates

// Function to display game result at the end
void game_result()
{
    clrscr(); // Clear the screen

    if (food_collect >= 300)  // Player wins if 300 or more points collected
    {
        printf("\n\n\n\n\n\n\n");
        printf("\t\t   Congratulation!\n");
        printf("\t\t   You won the game!\n");
        printf("\t\t   Score = %d", food_collect);
    }
    else  // Player loses
    {
        printf("\n\n\n\n\n\n\n");
        printf("\t\t   Game Over!\n");
        printf("\t\t   Better luck next time!\n");
        printf("\t\t   Score = %d", food_collect);
    }
}

// Function to move the ghosts automatically along a fixed path
void move_ghosts()
{
    // Ghost 1 movement along a rectangular path
    if (gy1 == 1 && gx1 > 1) gx1--;       // Move left
    else if (gx1 == 1 && gy1 < 7) gy1++;  // Move down
    else if (gy1 == 7 && gx1 < 38) gx1++; // Move right
    else if (gx1 == 38 && gy1 > 1) gy1--; // Move up

    // Ghost 2 movement along a different rectangular path
    if (gy2 == 13 && gx2 < 38) gx2++;     // Move right
    else if (gx2 == 38 && gy2 > 7) gy2--; // Move up
    else if (gy2 == 7 && gx2 > 1) gx2--;  // Move left
    else if (gx2 == 1 && gy2 < 13) gy2++; // Move down
}

// Function to handle Pac-Man movement using arrow keys
void move_pacman()
{
    if (kbhit())  // Check if a key is pressed
    {
        int ch = getch();   // Read the key

        // Arrow keys send two codes: first 0 or 224, second is direction
        if (ch == 0 || ch == 224)
            ch = getch();

        int new_py = py;  // Temporary variable for new row
        int new_px = px;  // Temporary variable for new column

        // Check which key is pressed and update temporary coordinates
        if (ch == 72) new_py--;  // Up arrow
        if (ch == 80) new_py++;  // Down arrow
        if (ch == 75) new_px--;  // Left arrow
        if (ch == 77) new_px++;  // Right arrow

        // Check boundaries and walls before moving
        if (new_py >= 0 && new_py < H && new_px >= 0 && new_px < W)
        {
            if (playfield[new_py][new_px] != '*')  // If not a wall
            {
                py = new_py;  // Update Pac-Man's row
                px = new_px;  // Update Pac-Man's column
            }
        }
    }
}

// Function to update the playfield every frame
void setup()
{
    int i, j;
    for (i = 0; i < H; i++)
    {
        for (j = 0; j < W; j++)
        {
            // Clear previous Pac-Man position
            if (playfield[i][j] == '#') playfield[i][j] = ' ';
            // Reset ghost markers to dots
            if (playfield[i][j] == '@') playfield[i][j] = '.';
        }
    }

    // Collect food if Pac-Man moves onto a dot
    if (playfield[py][px] == '.')
        food_collect++;

    // If Pac-Man hits a wall, reset to starting position
    if (playfield[py][px] == '*')
    {
        py = 1;
        px = 1;
    }

    // Place Pac-Man and ghosts on the playfield
    playfield[py][px] = '#';       // Pac-Man marker
    playfield[gy1][gx1] = '@';     // Ghost 1 marker
    playfield[gy2][gx2] = '@';     // Ghost 2 marker

    // Check for collision with ghosts
    if (playfield[py][px] == '@')
        game_end = 1;

    // Check win condition
    if (food_collect >= 300)
        game_end = 1;
}

// Function to draw the playfield on screen
void draw_playfield()
{
    int i, j;
    char ch;

    printf("\n\n");
    for (i = 0; i < H; i++)
    {
        printf("\t");  // Indent each row
        for (j = 0; j < W; j++)
        {
            ch = playfield[i][j];

            // Set color based on object
            if (ch == 'O') textcolor(yellow);  // Food
            else if (ch == '@') textcolor(RED); // Ghost
            else textcolor(BLUE);               // Pac-Man / empty space

            cprintf("%c", playfield[i][j]);  // Print character in color
        }
        printf("\n");
    }

    // Display score at bottom
    printf("Score: %d", food_collect);
}

// Main function — game loop
void main()
{
    int i = 100;  // Initial sound frequency

    while (game_end != 1)  // Game loop
    {
        clrscr();       // Clear screen
        sound(i);       // Play sound
        setup();        // Update playfield
        move_pacman();  // Read input and move Pac-Man
        move_ghosts();  // Move ghosts automatically
        draw_playfield();// Display playfield
        delay(200);     // Wait for 200ms

        // Change frequency to make sound dynamic
        if (i < 1000)
            i += 100;
        else
            i = 100;
    }

    nosound();       // Stop sound
    game_result();   // Show win/loss screen
    getch();         // Wait for key press before exiting
}
