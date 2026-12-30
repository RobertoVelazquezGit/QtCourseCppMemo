# 03ParentChild

What destroys three House objects when do_stuff() contains no active delete statement? A single `std::unique_ptr` owns the parent. Qt handles the two children.

## Source code

- [main.cpp](main_8cpp_source.html) builds the object tree.
- [house.h](house_8h_source.html) declares House and its optional parent parameter.
- [house.cpp](house_8cpp_source.html) passes the parent to QObject and logs destruction.

## Who owns each object?

@dot
digraph ownership {
  node [shape=box, style="rounded,filled", fillcolor="#edf5fb", fontname="Arial"];
  edge [fontname="Arial", color="#36658a"];
  owner [label="p_parent (std::unique_ptr)"];
  owner -> Parent [label=" owns"];
  Parent -> House1 [label=" QObject child"];
  Parent -> House2 [label=" QObject child"];
}
@enddot

All three objects are instances of the same class. The declaration `class House : public QObject` describes inheritance. The constructor call `QObject(parent)` establishes the ownership relationship between individual objects.

The parent receives `nullptr`. Each child receives `p_parent.get()`, which returns the address of the parent without transferring ownership. The local pointers `p_house1` and `p_house2` only observe the children.

## Build and run

1. Open QtCourseMemo in Visual Studio with CMake, C++17 and Qt 6 Core configured.
2. Select Debug-x64, choose 03ParentChild.exe as the startup item and build the target.
3. Press F5 and watch the debug output. After `Ending...`, use Shift+F5 to stop debugging.

## Why does Parent log first?

1. After `Starting...`, the program constructs the parent and its two children. Look for three construction messages.
2. When do_stuff() returns, the unique pointer deletes the parent. The body of the House destructor prints `Parent` first.
3. The parent is still being destroyed. Its QObject base destructor deletes the children, so their messages appear before `Ending...`.
4. The call to `a.exec()` starts the event loop after cleanup. The program waits because it schedules no quit request.

The commented `delete p_parent;` belongs to the alternative raw pointer example. Leave it disabled when using the unique pointer.

## Generate the documentation

With Doxygen and Graphviz on PATH, run `doxygen Doxyfile` from the 03ParentChild folder. Open `doc/html/index.html` to browse the diagram, source listings and House API.
