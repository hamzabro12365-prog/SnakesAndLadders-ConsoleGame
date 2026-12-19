# SnakesAndLadders-ConsoleGame
I built this C++ console game to recreate the classic board game Snakes and Ladders. After the chess game I made earlier, this was my second toughest project and took more or less the same amount of time to finish. It supports two to five players on a full 100-square board laid out in alternating rows, just like the real thing. From the main menu, you can click either the New Game or Continue button with your mouse. During a new match, players pick how many ladders and snakes they want on the board (between two and five each) and enter their names.

Gameplay is simple and familiar. Each player starts at home and needs to roll a 6 to enter the board. Clicking the roll button starts an animated dice display, and pressing any key stops it to lock in your roll. If you roll a 6, you get another turn, and you can never move past square 100. Landing at the bottom of a ladder takes you up to a higher square, while landing on a snake pulls you right back down to a lower one. The game also tracks player positions and total turns live on the side.

The game also supports saving and continuing which is really helpful for longer/larger games. Clicking the blue save button writes all player names, positions, progress, and snake and ladder spots to a text file so you can close the program and pick up right where you left off later. To draw the board inside a plain console, I used math functions like a sine wave to curve each snake between its start and end squares, straight parallel lines for the ladders, and custom console color and cursor helpers.
## Screenshots
![Screenshot 1](media/screenshot1.png)
![Screenshot 2](media/screenshot2.png)
![Screenshot 3](media/screenshot3.png)

## Gameplay Videos
- [Watch gameplay 1](media/gameplay1.mp4)
- [Watch gameplay 2](media/gameplay2.mp4)

## Built With
- C++
- Visual Studio
- Inbuilt Functions
  
