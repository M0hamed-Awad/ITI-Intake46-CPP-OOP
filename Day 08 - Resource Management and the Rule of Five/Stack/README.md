## The Rule of Five: Robust Stack Implementation

A C++ project demonstrating the complete lifecycle of a class managing **dynamic memory**.  
This implementation strictly follows the **Rule of Five** to ensure that resources are correctly handled during copying, moving, and destruction.

---

### Rule of Five Implementation
1. **Destructor** – Safely releases heap memory using `delete[]`.  
2. **Copy Constructor** – Performs a **deep copy** to ensure two stacks do not share the same memory.  
3. **Copy Assignment** – Handles self-assignment and cleans up existing resources before copying.  
4. **Move Constructor** – Efficiently steals the pointer from a temporary stack, leaving it in a valid but empty state.  
5. **Move Assignment** – Transfers ownership of the internal buffer without redundant allocations.  

---

### Key Features
- **Subscript Operator `[]`** – Overloaded for array-like access with manual bounds checking  
- **Method Chaining** – All modification methods return `*this` for a fluid API  
- **Static Counter** – Tracks the exact number of active stack instances in memory
