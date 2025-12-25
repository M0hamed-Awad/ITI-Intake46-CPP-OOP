## ✍️ Interactive C++ Line Editor

A console-based simulation of a modern text-entry field in **C++**.  
Unlike standard `cin` input, this editor provides **real-time, character-by-character editing** using low-level pointer manipulation.

---

### Logic: Manual Buffer Management
The editor manages a fixed-size character buffer (`char inputArr[20]`) using three primary pointers:

- **`pStart`** – points to the beginning of the buffer  
- **`pCursor`** – tracks the current typing position within the highlighted area  
- **`pEnd`** – defines the boundary of the reserved space  

---

### Key Algorithms
1. **Character Insertion (Shifting)**  
   When a character is typed in the middle of the string, all subsequent characters are shifted one position to the right to make room.

2. **Backspace Logic**  
   Moves `pCursor` back and shifts all subsequent characters left to "close the gap."

3. **Pointer Arithmetic Navigation**  
   Uses the difference between `pCursor` and `pStart` to calculate the physical column position on the console.