
#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <chrono>

using namespace std;

// ==========================================
// 1. GLOBAL VARIABLES
// ==========================================

char board[3][3];

HANDLE hInput;
HANDLE hOutput;

const int BOARD_X = 10;
const int BOARD_Y = 4;

// ==========================================
// 2. MOVE CONSOLE CURSOR
// ==========================================

void gotoxy(int x, int y)
{
    COORD pos ;
    pos.X=x;
    pos.Y=y;

    SetConsoleCursorPosition(hOutput, pos);
}

// ==========================================
// 3. CHANGE CONSOLE COLORS
// ==========================================

// ==========================================
// 4. CLEAR CONSOLE
// ==========================================

void clearConsole()
{
    CONSOLE_SCREEN_BUFFER_INFO info;

    GetConsoleScreenBufferInfo(hOutput, &info);

    DWORD size = info.dwSize.X * info.dwSize.Y;
    DWORD written;

    COORD start = {0, 0};

    FillConsoleOutputCharacter(
        hOutput, ' ', size, start, &written
    );

    FillConsoleOutputAttribute(
        hOutput, info.wAttributes, size, start, &written
    );

    gotoxy(0, 0);
}

// ==========================================
// 5. INITIALIZE BOARD
// ==========================================

void initializeBoard()
{
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            board[row][col] = ' ';
        }
    }
}

// ==========================================
// 6. DRAW BOARD
// ==========================================

void drawBoard()
{
  

    // Draw vertical lines
    for (int y = BOARD_Y; y <= BOARD_Y + 9; y++)
    {
        gotoxy(BOARD_X + 6, y);
        cout << "|";

        gotoxy(BOARD_X + 12, y);
        cout << "|";
    }

    // Draw horizontal lines
    for (int x = BOARD_X; x <= BOARD_X + 18; x++)
    {
        gotoxy(x, BOARD_Y + 3);
        cout << "-";

        gotoxy(x, BOARD_Y + 6);
        cout << "-";
    }

    // Draw intersections
    gotoxy(BOARD_X + 6, BOARD_Y + 3);
    cout << "+";

    gotoxy(BOARD_X + 12, BOARD_Y + 3);
    cout << "+";

    gotoxy(BOARD_X + 6, BOARD_Y + 6);
    cout << "+";

    gotoxy(BOARD_X + 12, BOARD_Y + 6);
    cout << "+";

    // Display X and O
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            int x = BOARD_X + 3 + col * 6;
            int y = BOARD_Y + 1 + row * 3;

            gotoxy(x, y);

            if (board[row][col] == 'X')
            {
               
                cout << "X";
            }
            else if (board[row][col] == 'O')
            {
                

                cout << "O";
            }
        }
    }


}

// ==========================================
// 7. CHECK WINNER
// ==========================================

bool checkWinner(char player)
{
    // Check rows
    for (int row = 0; row < 3; row++)
    {
        if (board[row][0] == player 
		&&board[row][1] == player 
		&&board[row][2] == player)
        {
            return true;
        }
    }

    // Check columns
    for (int col = 0; col < 3; col++)
    {
        if (board[0][col] == player 
		&&board[1][col] == player && 
		board[2][col] == player)
        {
            return true;
        }
    }

    // Check main diagonal
    if (board[0][0] == player && 
	board[1][1] == player && 
	board[2][2] == player)
    {
        return true;
    }

    // Check opposite diagonal
    if (board[0][2] == player 
	&& board[1][1] == player 
	&& board[2][0] == player)
    {
        return true;
    }

    return false;
}

// ==========================================
// 8. CHECK EMPTY CELLS
// ==========================================

bool boardFull()
{
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            if (board[row][col] == ' ')
            {
                return false;
            }
        }
    }

    return true;
}

// ==========================================
// 9. FIND WINNING OR BLOCKING MOVE
// ==========================================

bool findBestMove(char player, int &bestRow, int &bestCol)
{
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            if (board[row][col] == ' ')
            {
                // Temporarily test this position
                board[row][col] = player;
                  //testing if any symbol inserted in  move one of player can win
                if (checkWinner(player))
                {
                    bestRow = row;
                    bestCol = col;

                    // Restore the empty cell
                    board[row][col] = ' ';

                    return true;
                }

                // Restore the empty cell
                board[row][col] = ' ';
            }
        }
    }

    return false;
}

// ==========================================
// 10. COMPUTER DECISION
// ==========================================

void computerMove()
{
    int row = -1;
    int col = -1;

    // Priority 1: Try to win
    if (findBestMove('O', row, col))
    {
        board[row][col] = 'O';
        return;
    }

    // Priority 2: Block the player
    if (findBestMove('X', row, col))
    {
        board[row][col] = 'O';
        return;
    }

    // Priority 3: Choose a random empty cell
    do
    {
        row = rand() % 3;
        col = rand() % 3;

    } while (board[row][col] != ' ');

    board[row][col] = 'O';
}

// ==========================================
// 11. CONVERT MOUSE POSITION TO BOARD CELL
// ==========================================

bool getCellFromMouse(int x, int y, int &row, int &col)
{
    int localX = x - BOARD_X;
    int localY = y - BOARD_Y;

    // Check whether click is inside a cell
    if (localX < 0 || localX > 18 ||
        localY < 0 || localY > 9)
    {
        return false;
    }

    col = localX / 6;
    row = localY / 3;

    // Reject clicks on grid lines
    if (localX % 6 == 0 ||
        localY % 3 == 0)
    {
        return false;
    }

    return true;
}

// ==========================================
// 12. WAIT FOR HUMAN MOVE
// ==========================================

bool getHumanMove(int &row, int &col)
{
    INPUT_RECORD event;
    DWORD eventsRead;

    while (true)
    {
        if (!ReadConsoleInput(
            hInput, &event, 1, &eventsRead))
        {
            return false;
        }

        // Detect Escape key
        if (event.EventType == KEY_EVENT &&
            event.Event.KeyEvent.bKeyDown &&
            event.Event.KeyEvent.wVirtualKeyCode == VK_ESCAPE)
        {
            return false;
        }

        // Detect mouse click
        if (event.EventType == MOUSE_EVENT)
        {
            MOUSE_EVENT_RECORD mouse = event.Event.MouseEvent;

            if (mouse.dwEventFlags == 0 &&
                (mouse.dwButtonState &
                FROM_LEFT_1ST_BUTTON_PRESSED))
            {
                int x = mouse.dwMousePosition.X;
                int y = mouse.dwMousePosition.Y;

                if (getCellFromMouse(x, y, row, col))
                {
                    if (board[row][col] == ' ')
                    {
                        return true;
                    }
                }
            }
        }
    }
}

// ==========================================
// 13. DISPLAY GAME STATUS
// ==========================================

void showMessage(string message)
{
    cout << " ";                                     

    gotoxy(5, 16);
    

    cout<<message;
    Sleep(1000);
         //deleting message after 1s
         
    // cout << "\r\033[2K" << std::flush;
   
   
}

//displaying winner
void displayWinner(string victory)

{
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    

    // 6 = Dark Yellow/Gold, 14 = Bright Yellow/Gold
    SetConsoleTextAttribute(hConsole, 6);
    
    gotoxy(5, 18);
    
    cout << victory << '\n';
    
    Sleep(2000);
    //deleting winner message after 6s
     gotoxy(5, 18);
    cout << "\r\033[2K" << std::flush;
	  
    // Reset back to default light gray (7)
    SetConsoleTextAttribute(hConsole, 7);
    
	
}

               
// 14. WAIT FOR REPLAY
// ==========================================

bool replay()
{
    INPUT_RECORD event;
    DWORD eventsRead;

    showMessage("Press R to play again or ESC to exit.");

    while (true)
    {
        if (!ReadConsoleInput(
            hInput, &event, 1, &eventsRead))
        {
            return false;
        }

        if (event.EventType == KEY_EVENT &&
            event.Event.KeyEvent.bKeyDown)
        {
            WORD key = event.Event.KeyEvent.wVirtualKeyCode;

            if (key == 'R')
                return true;

            if (key == VK_ESCAPE)
                return false;
        }
    }
}

// ==========================================
// 15. MAIN GAME
// ==========================================

void playGame()
{
    initializeBoard();

    clearConsole();

    gotoxy(8, 1);
    cout << " WELCOME TO PLAY TIC TAC TOE";

    gotoxy(5, 2);
    cout << "player = X       COMPUTER = O";

    drawBoard();
  
    showMessage("Your turn! Click an empty cell.");

    while (true)
    {
        int row, col;

        // Human turn
        if (!getHumanMove(row, col))
        {
            return;
        }

        board[row][col] = 'X';

        drawBoard();

        if (checkWinner('X'))
        {
        	
        	
        	 
            displayWinner("congratulation!!! you defeated THE computer");
            return;
        }

        if (boardFull())
        {
        	
        displayWinner("IT IS A DRAW!");
            
          gotoxy(8, 16);   return;
        }                                
        // Computer turn
         
        showMessage("Computer is thinking...");

    

        computerMove();
        
        drawBoard();

        if (checkWinner('O'))
        {
        
			
            displayWinner("COMPUTER WINS!");
            
        }             
        if (boardFull())
        {
        	
            displayWinner("IT IS A DRAW!");
            
          gotoxy(8, 16);   
		  return;
                                         
        }          
    }
}

// ==========================================
// 16. PROGRAM ENTRY POINT
// ==========================================

int main()
{
    hInput = GetStdHandle(STD_INPUT_HANDLE);
    hOutput = GetStdHandle(STD_OUTPUT_HANDLE);

    // Save original console mode
    DWORD oldMode;

    if (!GetConsoleMode(hInput, &oldMode))
    {
        cout << "Unable to access console input.";
        return 1;
    }

    // Enable mouse input
    DWORD newMode = oldMode;

    newMode |= ENABLE_MOUSE_INPUT | ENABLE_EXTENDED_FLAGS;
    newMode &= ~ENABLE_QUICK_EDIT_MODE;

    if (!SetConsoleMode(hInput, newMode))
    {
        cout << "Unable to enable mouse input.";
        return 1;
    }

    // Save original colors
    CONSOLE_SCREEN_BUFFER_INFO oldInfo;
    GetConsoleScreenBufferInfo(hOutput, &oldInfo);

  

    // Initialize random number generator
    srand(static_cast<unsigned int>(time(nullptr)));

    SetConsoleTitleA("C++ Tic Tac Toe - Human vs Computer");

    bool running = true;

    while (running)
    {
        playGame();

        // If ESC was pressed during the game
        if (!replay())
        {
            running = false;
        }
    }

    // Restore original console configuration
    SetConsoleMode(hInput, oldMode);

    SetConsoleTextAttribute(
        hOutput, oldInfo.wAttributes
    );

    clearConsole();

    cout <<"Thanks for playing Tic Tac Toe!\n";

    return 0;
}
