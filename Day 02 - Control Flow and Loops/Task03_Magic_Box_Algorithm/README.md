# 🔮 The Magic Box Algorithm

A classic mathematical puzzle implemented in C++. The Magic Box (or Magic Square) is an N x N matrix where the sum of every row, column, and diagonal is the same constant.

### 🎯 Objective
To populate an $N \times N$ grid (where $N$ is an odd number) with numbers from $1$ to $N^2$ using specific movement rules.

### 🛠️ Logic & Rules
The algorithm follows these positioning rules:
1. **Initial Position:** The number `1` is placed in the middle of the first row.
2. **Next Move:** For every subsequent number, we try to move **Up and Left** (or Right depending on the specific variation used).
3. **Boundary Handling:** - If the move goes out of the top boundary, it wraps around to the bottom.
   - If the move goes out of the side boundary, it wraps around to the opposite side.
4. **Collision Rule:** If the target cell is already occupied (or if the current number is a multiple of $N$), the next number is placed directly **below** the current number.

### ✨ Features
* **Dynamic Sizing:** Works for any odd-sized box entered by the user.
* **Console Manipulation:** Uses ANSI escape codes for precise cursor positioning without clearing the screen constantly.
* **Visual Styling:** Each number is rendered with a unique color range based on its value.

### 🎬 Demo
![Magic Box Demo](../../assets/magic-box.gif)