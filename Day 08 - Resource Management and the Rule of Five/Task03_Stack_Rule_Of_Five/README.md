## 🧮 Comprehensive Complex Number Library

A C++ `Complex` class that supports almost all standard operators, allowing it to be used in mathematical expressions as naturally as built-in types like `int` or `float`.

---

### 🧪 Implemented Operations

- **Arithmetic Operators** – Addition, Subtraction, Multiplication, and Division  
  Division formula:  
  (a + b i) / (c + d i) = ((ac + bd)/(c^2 + d^2)) + ((bc - ad)/(c^2 + d^2)) i

- **Relational Operators** – Magnitude-based comparisons (`>`, `<`, `==`, `!=`) using:  
  Magnitude = √(real² + imag²)

- **Increment / Decrement** – Supports both **Prefix** (`++c`) and **Postfix** (`c++`) forms

- **Explicit Casting** – Overloaded `operator float()` to automatically convert a complex number to its **magnitude**