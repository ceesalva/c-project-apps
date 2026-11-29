
#include <iostream>
#include <string>
#include <conio.h>
#include <cctype>
#include <windows.h>
#include <vector>
#include <cstdlib>
#include <random>
#include <chrono>

using namespace std;

class newlogic
{
public:
      
      // creating a memory that may support 
      
    
			
    string getRandomWord()
	{   
	  
       	// creating seed
        random_device rd;
		mt19937 generator(rd());
		
		//initializing generator to start from seed to find sequence
	      
       //	static mt19937 generator(random_device{}());

	
 vector<string> words = {"COMPUTER", "BANANA","ELEPHANT", "NETWORK", "PROGRAMMING",
"LENGTHS", "LUCKY","BUILD", "CREATE", "LEARN", "GROW", "TRY", "START", "FOCUS", "WORK", "STRIVE", "ADAPT",
  "SOLVE", "LEAD", "GUIDE", "HEAL", "HELP", "SERVE", "SHARE", "GIVE", "EARN", "SAVE",
  "PLAN", "DREAM", "AIM", "RISE", "WIN", "BRAVE", "BOLD", "CALM", "KIND", "WISE",
  "HONEST", "HUMBLE", "LOYAL", "FAIR", "PURE", "STRONG", "SHARP", "ALERT", "STEADY", "POISE",
  "EAGER", "PROUD", "NOBLE", "GENTLE", "WARM", "OPEN", "FREE", "REAL", "TRUE", "GRIT",
  "LOVE", "HOPE", "JOY", "PEACE", "TRUST", "FAITH", "CARE", "GRACE", "MERCY", "BLISS",
  "CHEER", "SMILE", "LAUGH", "BOND", "UNITY", "FRIEND", "FAMILY", "HOME", "HEART", "SOUL",
  "SPIRIT", "LIFE", "LIVE", "FEEL", "WISH", "TRUTH", "HONOR", "PRIDE", "WORTH", "VALUE",
  "VIRTUE", "DUTY", "GOAL", "VISION", "LEGACY", "IMPACT", "POWER", "ENERGY", "SPARK", "LIGHT",
  "SHINE", "GLOW", "BLOOM", "THRIVE", "WEALTH", "HEALTH", "LUCK", "CHARM" };
	    //capturing length of strings in an array
	    
	    // obtaining integer values sequence in given range
	   uniform_int_distribution<int> distribution(0, words.size()-1);
	   //obtaining random numbers in range 
	   int random=0; 
	   random=distribution(generator);
	   return  words[random];
	  
	}
   
   
   
    // Game variables
    string secretWord = getRandomWord();
    string displayWord = string(secretWord.length(), '_');

    vector<char> guessedLetters;

    int attempts = 6;
    int wrongCount = 0;

    char userLetter;

    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);


    // 1. Moving  cursor to a specific position
    void gotoxy(int x, int y)
    {
        COORD pos;
        pos.X = x;
        pos.Y = y;

        SetConsoleCursorPosition(h, pos);
    }


    // 2. Drawing  the hangman's house
    void hungman()
    {
        int i, j;
        int rows = 18;
        int cols = 7;

        gotoxy(50, 3);
        cout << "Hangman's house";

        gotoxy(50, 4);
        cout << "+";

        for (i = 0; i <= rows; i++)
        {
            cout << "=";
        }

        cout << "+" << endl;

        for (i = 0; i <= cols; i++)
        {
            gotoxy(50, i + 5);

            cout << "|";

            for (j = 0; j <= rows; j++)
            {
                cout << " ";
            }

            cout << "|";
        }

        gotoxy(50, 13);
        cout << "+";

        for (i = 0; i <= rows; i++)
        {
            cout << "=";
        }

        cout << "+";
    }


    // 3. Drawing  the game interface
    void drawgame()
    {
        system("cls");

        gotoxy(5, 1);
        cout << "WELCOME TO HANGMAN GAME";

        hungman();

        gotoxy(6, 3);
        cout << displayWord;

        gotoxy(5, 5);
        cout << "Wrong letters: ";

        gotoxy(5, 7);
        cout << "Attempts remaining: " << attempts;

        gotoxy(5, 9);
        cout << "Type a letter to guess:";
    }


    // 4. Main game logic
    void maingamelogic()
    {
        while (attempts > 0 && displayWord != secretWord)
        {
            // Capture one key immediately
            int key = _getch();

            // Ignore special keys
            if (key == 0 || key == 224)
            {
                _getch();
                continue;
            }

            // Accept letters only
            if (!isalpha(static_cast<unsigned char>(key)))
            {
                continue;
            }

            userLetter = toupper(static_cast<unsigned char>(key));
             	
					
            for(int k=0; k<6;k++)
            {
			    // Display the letter the user typed
			        gotoxy(29+k,9);
				cout << userLetter;
					break;
			}
			
            // Check whether letter was already guessed
            bool alreadyGuessed = false;

            for (int i = 0; i < guessedLetters.size(); i++)
            {
                if (guessedLetters[i] == userLetter)
                {
                    alreadyGuessed = true;
                    break;
                }
            }
            

            // Ignore repeated guesses
            if (alreadyGuessed)
            {
                               
                    
                            SetConsoleTextAttribute(h, 14);
                            gotoxy(5, 10);
                            cout << "ENTERED LETTER Already guessed!";
                            //deleting mesage after 2 seconds
                            Sleep(2000);                                   // 2000 ms = 2 s
                            cout << "\r\033[2K" << std::flush;        // delete
                            
                            

                            SetConsoleTextAttribute(h, 7);
                            
                           
                continue;
            }
        
            // Remember this new guess
            guessedLetters.push_back(userLetter);


            // Search the entire secret word
            bool correct = false;
      
					
            for (int i = 0; i < secretWord.length(); i++)
            {
                if (secretWord[i] == userLetter)
                {
                    correct = true;
                    //updating display word characters that are corrrect in original word
                    
					displayWord[i] = userLetter;

                    SetConsoleTextAttribute(h, 10);

                    gotoxy(6 + i, 3);
                    cout << userLetter;

                    SetConsoleTextAttribute(h, 7);
                }
            }if (correct) Beep(900, 80);



            // Handle incorrect guesses
            if (!correct)
            {
                Beep(250, 200);
                attempts--;
                wrongCount++;

                // Draw the hangman
                //providing hint to user to well perform
                if(attempts==2)
				{
					    SetConsoleTextAttribute(h, 10);
					  gotoxy(60, 16);
					cout<<"Hint: THIS WORD HAS "<<secretWord.length()<<" CHARACTERS"<<endl;;
				}
                 
                 
                 SetConsoleTextAttribute(h, 12);
                switch (attempts)
                {
                    case 5:
                        gotoxy(58, 6);
                        cout << "O";
                        break;

                    case 4:
                        gotoxy(58, 7);
                        cout << "|";
                        break;

                    case 3:
                        gotoxy(57, 7);
                        cout << "/";
                        break;

                    case 2:
                        gotoxy(59, 7);
                        cout << "\\";
                        
                        break;

                    case 1:
                        gotoxy(57, 8);
                        cout << "/";
                        break;

                    case 0:
                        gotoxy(59, 8);
                        cout << "\\";
                        break;
                }


                // Display incorrect letter in red
                gotoxy(20 + (wrongCount - 1), 5);
                cout << userLetter;


                // Update remaining attempts
                SetConsoleTextAttribute(h, 7);

                gotoxy(25, 7);
                cout << attempts << "  ";
            }

            SetConsoleTextAttribute(h, 7);
        }
    }
   


    // 5. Display the final result
    void finalresult()
    {
        gotoxy(5, 11);

        if (displayWord == secretWord)
        {
            SetConsoleTextAttribute(h, 10);
            cout << "Congratulations! You revealed the word!";
        }
        else
        {
            SetConsoleTextAttribute(h, 12);
            cout << "Game over! You lost!";
            
            
            SetConsoleTextAttribute(h, 10);

            gotoxy(5, 13);
            cout << "The secret word was: " << secretWord;
        }

        SetConsoleTextAttribute(h, 7);

        gotoxy(5, 15);
    }

};


int main()
{
	newlogic game;
	char choice,key;
    bool again=false;
    
   do{
   	
      game.drawgame();
      game.maingamelogic();
      game.finalresult();

   //using loop as goto label to be triggered whenever user types incorrect letter to continue game
    loop:
    cout << "\nPlay again? (Y/N): ";
    key=_getch();
    cout<<key;


    // Ignore special keys

      // echo the key

    // Ignore special keys (arrows, F-keys send 0 or 224 first)
    if (key == 0 || key == 224) {
        _getch();          // consume second byte
        goto loop;         // re-prompt
    }

    // Letters only
    if (!std::isalpha(static_cast<unsigned char>(key))) {
        goto loop;         // re-prompt
    }

    key = std::toupper(static_cast<unsigned char>(key));

    // Only Y or N are accepted — anything else re-prompts
		    if (key == 'Y')
		        again = true;
		    else if (key == 'N')
		        again = false;
		    else
		        goto loop; 

    game.secretWord=game.getRandomWord();
    game.wrongCount = 0;
    game.attempts = 6;
    game.displayWord = string(game.secretWord.length(), '_');
    game.guessedLetters.clear();
     // _getch();
  	}
  		while(again);
  	cout<< "\033[93m" <<"\n\nTHANKS FOR PLAYING HANGMAN<< "<<"\033[0m\n"<<endl;
cout<<"\n\n thanks for playing";
    return 0;
}

