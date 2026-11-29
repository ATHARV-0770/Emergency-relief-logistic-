# ERL-HUB Viva Notes

Simple explanations of each OOP concept in this project, where to find it, and likely questions.
Search the code for `[UNIT` to jump to any concept.

## How to present the project (2 minutes)

1. "It is a relief logistics hub used after an earthquake: depots hold supplies, vehicles deliver
   them, and urgent requests go first."
2. Run `erlhub --demo`. It walks through Units I to IV and checks its own results.
3. Open menu option 5 and process the queue. Show how different vehicles are rejected with
   different exceptions until one succeeds.
4. Open `include/Vehicles.h` and explain the diamond diagram.

## The path of one dispatch request

`createTriageRequest()` → `allocateSupplies()` → `PriorityDispatchQueue::push()` (sorted by
`UrgentMedicalFirst`) → `processNextRequest()` → `checkMissionFeasibility()` (route, weight,
fuel) → `depot -= cargo` → `vehicle.loadCargo()` → log and audit records → static tonnage updated.

---

## Unit I concepts

| Concept | Simple explanation | Where |
|---------|--------------------|-------|
| Namespace | A named box that stops names from clashing. | `Namespaces.h` |
| Function overloading | Same function name, different parameter lists. The compiler chooses at compile time. | `allocateSupplies` in `Dispatch.cpp` |
| Call by reference | The function works on the caller's own variable, not a copy. | `applyStockChange`, `updateMissionStatus` |
| Return by reference | The function returns the real object, so the caller can change it. | `getStockRef`, `getMission` |
| Inline function | A small function defined in a header; the compiler may paste its body at the call. | `Utils.h`, `Route.h` |
| Friend class | A class that is allowed to use another class's private members. | `IncidentCommander` |

## Unit II concepts

| Concept | Simple explanation | Where |
|---------|--------------------|-------|
| Encapsulation | Data and the functions that use it are kept together; data is private. | `ReliefCargo` |
| Information hiding / ADT | Users know *what* a class does, not *how* it stores data. | `TransportVehicle` |
| Constructors | Default, parameterized, dynamic (uses `new`), copy. | `TransportVehicle.cpp` |
| Deep copy | The copy gets its own new array with the same values. | `cloneArray` |
| Rule of Three | If you write a destructor, copy constructor or copy assignment, you usually need all three. | `TransportVehicle` |
| Static members | One shared value for the whole class. | `ReliefVehicle` |
| Operator overloading | Giving `+=`, `-=`, `==`, `<<`, `>>` a meaning for our classes. | `Depot.cpp`, `Cargo.cpp` |

## Unit III concepts

| Concept | Simple explanation | Where |
|---------|--------------------|-------|
| Inheritance ("is-a") | A truck *is a* relief vehicle and reuses its code. | `Vehicles.h` |
| Containership ("has-a") | A vehicle *has a* GPS beacon as a member object. | `ReliefVehicle.h` |
| Abstract class | Has pure virtual functions; no objects can be made from it directly. | `ReliefVehicle` |
| Runtime polymorphism | A base pointer calls the derived class's version, decided while running. | `fleet_` loops |
| Virtual base class | Keeps only one copy of the shared base in a diamond. | `GroundConvoy`, `AmphibiousCraft` |
| Virtual destructor | Makes `delete basePointer` destroy the derived part too. | `~ReliefVehicle` |

## Unit IV concepts

| Concept | Simple explanation | Where |
|---------|--------------------|-------|
| Exception | An error object that is thrown and caught somewhere else. | `Exceptions.h` |
| Binary file | Bytes of the data are written as they are in memory. | `FileStorage.cpp` |
| Atomic update | The file is either the complete old one or the complete new one. | `saveRecords` |
| Template | Code written once and generated for any type. | `PriorityDispatchQueue.h` |
| STL | Ready-made containers and algorithms. | `vector`, `unordered_map`, `sort` |
| Functor | An object that can be called like a function. | `UrgentMedicalFirst` |
| Manipulator | Something placed in a `<<` chain to format output. | `Manipulators.h` |

---

## Viva questions and short answers

### Basics and Unit I

**1. Why did you use namespaces?**
To group related classes (`Inventory` and `Logistics`) and to avoid name clashes.

**2. Can two functions differ only in return type?**
No. Overloading needs a different number or type of parameters.

**3. How does the compiler choose between your two `allocateSupplies`?**
By the arguments: three arguments with a volume, or four with patient count and priority.

**4. What is the difference between call by value and call by reference?**
By value copies the argument. By reference uses the original, so changes remain and no copy is made.

**5. When is returning a reference dangerous?**
When it refers to a local variable, which dies when the function ends. Here it refers to data
owned by the depot or hub. Note: adding a new item to a vector can make older references invalid.

**6. Does `inline` force inlining?**
No. It is a request. It also allows the same function definition to appear in many source files.

**7. What are the advantages and disadvantages of friend functions and classes?**
Advantages: controlled access for a closely related class, and operators like `<<` can read private
data. Disadvantages: it weakens encapsulation and creates tight coupling, so use it sparingly.

**8. Is friendship inherited or two-way?**
Neither. It is not mutual, not inherited and not transitive.

**9. Why is `IncidentCommander` a friend?**
In a critical emergency it must break the normal rules (the weight limit) without giving every
other class a public way to do so.

### Unit II

**10. What is encapsulation? How do you enforce it?**
Keeping data private and allowing changes only through setters that validate the values.

**11. What is a static data member?**
A single variable shared by all objects. It must also be defined once in a `.cpp` file.

**12. Why can a static function not use `this`?**
It belongs to the class, not to one object, so there is no current object.

**13. What is the difference between shallow copy and deep copy?**
A shallow copy copies only the pointer, so two objects share one array and both try to delete it.
A deep copy allocates a new array and copies the contents.

**14. What is the Rule of Three?**
A class that manages a resource needs a destructor, a copy constructor and a copy assignment
operator. `TransportVehicle` owns a `new[]` array, so it has all three.

**15. Why check `this != &other` in `operator=`?**
For self-assignment (`a = a`). It avoids useless work and, in naive code, deleting the data before
copying it. We also copy first and delete afterwards.

**16. Why does a copy constructor take a reference?**
Passing by value would need a copy, which would call the copy constructor again, forever.

**17. What is the difference between the copy constructor and copy assignment?**
The constructor creates a new object. Assignment replaces the contents of an existing one.

**18. Why `delete[]` and not `delete`?**
Memory from `new[]` must be released with `delete[]`; mixing them is undefined behaviour.

**19. Why is `operator<<` a friend and not a member?**
The left operand is the stream (`std::cout`), not our object. It needs access to private data.

**20. Why do `operator<<` and `+=` return a reference?**
So calls can be chained and no copy is made.

**21. What does your `operator>>` do with bad input?**
It sets the stream's `failbit` and leaves the object unchanged.

**22. Why do vehicles delete their copy constructor?**
Each vehicle is a unique real thing. Copying would also confuse the static vehicle count.

### Unit III

**23. What is the difference between overloading and overriding?**
Overloading: same name, different parameters, same scope, decided at compile time.
Overriding: a derived class redefines a virtual function with the same signature, decided at run time.

**24. What is a pure virtual function?**
A virtual function declared with `= 0`. Derived classes must define it to be concrete.

**25. How does runtime polymorphism work internally?**
Typically each object holds a hidden pointer to a table of its class's virtual functions (vtable).
The call is looked up in that table while the program runs.

**26. Why do you need a virtual destructor?**
When a derived object is deleted through a base pointer, a virtual destructor runs the derived
destructors first, then the base. Without it the behaviour is undefined and resources can leak.

**27. In what order are destructors called for the hybrid unit?**
`AmphibiousMobileMedicalUnit`, `AmphibiousCraft`, `GroundConvoy`, `ReliefVehicle`, followed by
the member objects of `ReliefVehicle`. Construction happens in the reverse order.

**28. What is the diamond problem?**
A class inherits from two classes that share a base. It would get two copies of that base, so
access to base members becomes ambiguous.

**29. How do virtual base classes solve it?**
`virtual public ReliefVehicle` makes both paths share one sub-object. The demo prints the same
address through both paths.

**30. Who calls the virtual base constructor?**
The most derived class (the hybrid). The calls in the intermediate classes are ignored.

**31. Why must the hybrid override `canTraverse` and `evaluateRoute`?**
Both parents override them, so the compiler needs one final version. It reuses the parents with
`GroundConvoy::` and `AmphibiousCraft::`.

**32. Composition or inheritance: why is the GPS a member?**
A vehicle is not a kind of GPS; it has one. Composition is simpler and less tightly coupled.

**33. What is object slicing?**
Copying a derived object into a base object loses the derived part. We store pointers, so it
cannot happen.

**34. Why raw pointers in `std::vector<ReliefVehicle*>`?**
Polymorphism needs pointers or references. The syllabus asks for `new` / `delete`, so `ReliefHub`
deletes every vehicle in its destructor.

### Unit IV

**35. Why derive your exceptions from `std::exception`?**
Standard handlers can catch them too, and they provide the common `what()` function.

**36. Why catch exceptions by reference?**
It avoids a copy and slicing, and keeps the real derived type, so `what()` and `typeName()` work.

**37. Does the order of `catch` blocks matter?**
Yes. Derived types must come before base types. In `processNextRequest`,
`InsufficientStockException` is caught before `ReliefException`.

**38. What happens to local objects when an exception is thrown?**
Their destructors run as the stack unwinds.

**39. How do you keep data consistent if dispatch fails?**
All checks run before any change. If loading fails after stock was deducted, it is added back and
the exception is re-thrown with `throw;`.

**40. Why can't you write a `std::string` directly to a binary file?**
The object mainly holds a pointer to the characters. The address is useless later. We use fixed
`char` arrays.

**41. What are the magic number and record count for?**
The magic number confirms the file type. The count, version, record size and total file size are
checked to reject wrong or half-written files.

**42. Why use an atomic file update?**
If the program fails while writing directly into the real file, the old data is destroyed. We write
to a `.tmp` file, flush and close it, then rename it over the real file.

**43. Does that protect against power failure?**
Not completely. Standard C++ cannot force data onto the disk; that needs operating system calls.

**44. Why use a template for the queue?**
The same code works for any item type and ordering rule, with type checking at compile time. The
demo also uses it with `int`.

**45. Why is the template defined in a header?**
The compiler needs the full definition wherever it creates a version for a specific type.

**46. What is a functor? Why use it instead of a plain function?**
A class with `operator()`. It can be passed as a template type, can hold state, and is easy for
the compiler to inline.

**47. What rule must a sort comparator follow?**
It must be a consistent "comes before" test: `compare(a, a)` is false. Our functors use `<` with a
tie-breaker.

**48. Why does `UrgentMedicalFirst` compare arrival order?**
`std::sort` does not keep the order of equal items, so the tie-breaker gives first come, first
served.

**49. Difference between `std::vector` and `std::unordered_map`?**
A vector is an ordered array accessed by index. An unordered map finds a value by key, on average
in constant time, with no fixed order.

**50. What is a manipulator? How does `column(10)` work?**
`column(10)` creates a small object; its `operator<<` sets `std::setw(10)` for the next value.

### Project-level

**51. How did you handle bad keyboard input?**
Each line is read with `getline`, parsed completely and range-checked. If the stream closes, an
exception ends the program cleanly, so it cannot loop forever.

**52. What would you improve next?**
Smart pointers, saving depots and fleet, real road routing, and automatic unit tests.
