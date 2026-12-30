# 02SmartPointers

Four House objects are constructed in do_stuff(). Which one is destroyed first? Follow the debug messages to see how explicit deletion and smart pointers affect object lifetime.

## Source code

- [main.cpp](main_8cpp_source.html) — Compare the four ways to manage a house.
- [house.h](house_8h_source.html) — Inspect the QObject base class and the description member.
- [house.cpp](house_8cpp_source.html) — See what the constructor, print_info() and destructor log.

## Build and run

1. Open the QtCourseMemo folder in Visual Studio with C++17, CMake and Qt 6 Core configured.
2. Select the Debug-x64 preset and choose 02SmartPointers.exe as the startup item.
3. Build the target and press F5. Watch the debug output between `Starting...` and `Ending...`.
4. Press Shift+F5 to stop debugging. After printing `Ending...`, main() starts the Qt event loop and waits for events.

## Read the destruction messages

Both of the first two houses are named `First`. The timing of the messages distinguishes them.

| Order | Description | What triggers destruction |
| --- | --- | --- |
| 1 | First | `delete p_h1` destroys the dynamically allocated house before the next house is constructed. |
| 2 | Third | At scope exit, `shrd_ptr_1` releases the last shared reference. |
| 3 | Second | The destructor of `up_house_1` deletes the house it owns exclusively. |
| 4 | First | The local object `h1` reaches the end of its lifetime. |

The last three messages appear in reverse order of local construction. Each House receives a null QObject parent, so Qt parent ownership plays no part in cleanup.

## Try extending a lifetime

The example creates a `std::shared_ptr` but never copies it. To see sharing in action, try these lines immediately after the final call to `print_info()` in do_stuff().

```cpp
auto other = shrd_ptr_1;
shrd_ptr_1.reset();
other->print_info();
```

The house named `Third` remains alive because `other` still owns it. A `std::unique_ptr` cannot be copied this way.

## Generate the documentation

With Doxygen and Graphviz on PATH, run `doxygen Doxyfile` from the 02SmartPointers directory. Open `doc/html/index.html` to browse the source files and the House API.
