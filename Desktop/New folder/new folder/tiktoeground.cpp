#include<iostream>
#include<cmath>

#include <conio.h>
#include<windows.h>
using namespace std;

void tiktoe()
   {
        
     
	                  cout<<"welcome to the tiktoe "<<endl;
	                  
	                  //cout<<""the happiness of gaming is the relity someone is just escaping"";
	                  
	                  
	                  
					   cout << "\t\t\t ______________________________________\n";
					   cout << "\t\t\t|           |            |             |\n";
					   cout << "\t\t\t|___________|____________|_____________|\n";
                       cout << "\t\t\t|           |            |             |\n";
					   cout << "\t\t\t|___________|____________|_____________|\n";
					  cout <<  "\t\t\t|           |            |             |\n";
					   cout << "\t\t\t|___________|____________|_____________|\n";
   }
   
void gotoxy(int x, int y) 

{
	HANDLE h=GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos;
    pos.X=x;
    pos.Y=y;
    SetConsoleCursorPosition(h, pos);
      //MessageBox(,"Hello","Caption",MB_OK);
    
      
}

void setColor(int background, int foreground)
{
    HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleTextAttribute(
        hOutput,
        background | foreground
    );
}






















void clearConsole()
{
    HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);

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

int main()



{

		tiktoe();
		
    HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
    HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);

    DWORD oldMode;
    GetConsoleMode(hInput, &oldMode);

    // Enable mouse input
    DWORD newMode = oldMode;
    newMode |= ENABLE_MOUSE_INPUT | ENABLE_EXTENDED_FLAGS;
    newMode &= ~ENABLE_QUICK_EDIT_MODE;

    SetConsoleMode(hInput, newMode);

    // Set blue background and white text
    setColor(
        BACKGROUND_BLUE,
        FOREGROUND_RED | FOREGROUND_GREEN |
        FOREGROUND_BLUE | FOREGROUND_INTENSITY
    );

   // clearConsole();



    gotoxy(2, 3);
    cout << "Press ESC to exit.";

    INPUT_RECORD event;
    DWORD eventsRead;

    bool running = true;

    while (running)
    {
        if (!ReadConsoleInput(
            hInput, &event, 1, &eventsRead))
        {
            break;
        }

        // Mouse events
        if (event.EventType == MOUSE_EVENT)
        {
            MOUSE_EVENT_RECORD mouse = event.Event.MouseEvent;

            if (mouse.dwEventFlags == 0 &&
                (mouse.dwButtonState &
                FROM_LEFT_1ST_BUTTON_PRESSED))
            {
                int x = mouse.dwMousePosition.X;
                int y = mouse.dwMousePosition.Y;

                // Move cursor to clicked position
                gotoxy(x, y);

                // Display click coordinates
                cout << "Clicked at X: " << x
                     << " Y: " << y;

                // Return cursor to clicked position
                gotoxy(x, y);
            }
        }

        // Keyboard events
        if (event.EventType == KEY_EVENT &&
            event.Event.KeyEvent.bKeyDown &&
            event.Event.KeyEvent.wVirtualKeyCode == VK_ESCAPE)
        {
            running = false;
        }
    }

	//SetConsoleMode(hinput,oldMode);
	
	return 0;
}



				    
				    
				    
				    
				    