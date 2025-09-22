# Minesweeper  

This is my implementation of the classic **Minesweeper** game written in **C++** using the **SFML** graphics library. The project was completed as part of my coursework and follows the rules of traditional Minesweeper.  

---

## 🎮 Features  

- Customizable board size and mine count from `files/board_config.cfg`  
- Welcome screen where players enter their name  
- Fully playable Minesweeper grid (discover, flag, and lose/win conditions)  
- Timer and mine counter at the top of the board  
- Emoji-style reset button that starts a new game (happy, win, and lose faces)  
- Debug mode to reveal all mines  
- Leaderboard that saves the best times per run in `files/leaderboard.txt`  

---

## ⚙️ Requirements  

- **C++17** or newer  
- **SFML 2.5+** installed  

On macOS with Homebrew:  
```bash
brew install sfml@2
```

On Linux (Ubuntu/Debian):  
```bash
sudo apt-get install libsfml-dev
```

On Windows:  
Download SFML from [https://www.sfml-dev.org/download.php](https://www.sfml-dev.org/download.php) and configure it with your compiler/IDE.  

---

## 🛠️ Build & Run  

This project includes a **Makefile** to simplify compilation.  

```bash
# Clean old binary and recompile
make clean && make

# Run the game
make run
```

This creates an executable called **`minesweeper`**.  

---

## 📝 Notes  

- The `leaderboard.txt` file is created automatically if it doesn’t exist.  
- The reset button (emoji face) always starts a brand-new game.  
- The losing face is also clickable to restart after a game over.  

---

## 👤 Author  

**Alexis Morales Amaro**  
University of Florida – Computer Science Engineering  
