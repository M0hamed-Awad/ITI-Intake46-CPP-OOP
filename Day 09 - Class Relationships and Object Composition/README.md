## 📂 Day 09 – Class Relationships & Object Lifecycles

### Objectives
- Implement the three pillars of **Class Relationships**:  
  - **Composition ("Part-of")**: e.g., The Book owns the Author; the Picture owns the Shapes  
  - **Aggregation ("Has-a")**: e.g., The Library has Books (Books exist independently)  
  - **Association ("Uses-a")**: e.g., The Member borrows (uses) a Book  
- Manage memory lifecycle across multiple objects using the **Rule of Three**  
- Compare **Static Allocation vs Dynamic Allocation vs `std::vector`**

---

### 📝 Tasks Summary

| #     | Task Name             | Relationship Focus                                                                                  |
|-------|----------------------|----------------------------------------------------------------------------------------------------|
| 01-04 | Library Ecosystem     | Designed a system where **Member (Association)** uses **Book (Composition with Author)** stored in a **Library (Aggregation)** |
| 05-06 | Mini Graphics Engine  | Built a coordinate system using a **Point** class as a building block for **Circle, Rect, and Triangle**, all managed by a **Picture** class |