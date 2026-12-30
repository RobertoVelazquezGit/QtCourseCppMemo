# 01HeapStack

Create two House objects and follow their lifetimes in the debug output. Both have the description `First` and a null QObject parent. The order of the messages tells you which object dies first.

## Source code

- [main.cpp](main_8cpp_source.html) — Follow the order of construction and destruction.
- [house.h](house_8h_source.html) — Inspect the class declaration.
- [house.cpp](house_8cpp_source.html) — Read the constructor, destructor and logging method.

## Run the example

1. Open the QtCourseMemo folder in Visual Studio with CMake, C++17 and Qt 6 Core configured.
2. Select the Debug-x64 preset and choose 01HeapStack.exe as the startup item.
3. Press F5 and look for the messages in the Debug output or console. Press Shift+F5 to stop debugging after `Done!`.

## Follow the objects through do_stuff()

| Step | What happens |
| --- | --- |
| Declare `h1` | The local House has automatic storage duration. It prints its description. |
| Call `new House` | A second House has dynamic storage duration. The local pointer `p_h1` holds its address. Both houses are alive. |
| Execute `delete p_h1` | The second house logs the first destruction message. The pointer itself remains in scope and must no longer be dereferenced. |
| Leave the function | The local house logs the second destruction message automatically. |
| Return to main() | The program prints `Done!` and enters the Qt event loop. There is no scheduled quit request. |

To make the order visible, try changing only the second description to `Second`. The destruction messages will show `Second` before `First`.

## Inheritance and ownership

House derives from QObject. The initializer `QObject(parent)` constructs the base part of each house. The parent argument controls ownership. Here both calls pass `nullptr`, so neither house has a parent that will delete it. Letting the local pointer go out of scope alone would leave the dynamically allocated house alive.

## Generate the documentation

Run `doxygen Doxyfile` in the 01HeapStack directory with Graphviz on PATH. Open `doc/html/index.html` and follow the House link for the constructor, destructor and print_info() method.
