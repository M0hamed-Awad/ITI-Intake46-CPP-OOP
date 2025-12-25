## Modular Employee Management System (Smart Pointer Version)

A fully functional, interactive **console-based CRUD application** for managing employee data.  
This project represents the peak of the "Fundamentals" phase, transitioning from static memory to **Dynamic Memory Management** using Modern C++.

---

### Code Architecture
The core strength of this version lies in **Separation of Concerns** and **Efficient Resource Management**. Responsibilities are divided into focused modules:

- **Screen & Menu Core**  
  Handles screen clearing and renders the visual menu layout with real-time feedback.

- **Navigation Engine**  
  Dedicated keyboard event handler supporting **Arrow Keys**, **Enter**, and **ESC** for fluid UX.

- **Form Handler**  
  Manages multi-field data entry, intelligent cursor movement, and backspacing within interactive forms.

- **Dynamic Data Layer**  
  Handles storage and retrieval of `Employee` structs.  
  Unlike previous versions, this layer utilizes the **Heap** for variable-sized data storage.

---

### Key Evolution: Dynamic Memory (Day 5 Upgrades)
- **User-Defined Capacity:** No fixed-size array; queries the user for system capacity at runtime.  
- **Smart Pointers (RAII):** Uses `std::unique_ptr<Employee[]>` to automatically release memory and prevent leaks.  
- **Modern C++ Standards:** Implements `std::make_unique` (C++14/17) for safer heap allocation.

---

### 🎬 Demo Preview
![Modular Employee Management System Demo](../../assets/employee-menu.gif)