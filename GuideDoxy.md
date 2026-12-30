# Doxygen guide for multi-project CMake solutions

## Adding or updating a project

Use this checklist for every exercise. Keep both READMEs and all Doxygen comments in English.

1. Check the root CMakeLists.txt for add_subdirectory entries. Follow nested entries to identify each exercise. In the root README.md, keep one row per project in course order. Link to its README and describe the lesson in one short sentence. Update the row if the project changes.
2. Place README.md and Doxyfile beside each project CMakeLists.txt. Explain the goal, how to build and run the target, what to observe and how to regenerate the documentation. Include an example when it clarifies the behavior.
3. Add /// @file and @brief to each handwritten header and implementation. Document classes, constructors, members and functions at their declarations. Document free functions in the source when there is no header. Explain parameters, return values, ownership and lifetime where relevant. Avoid repeating API comments in the implementation.
4. Copy the configuration below and change PROJECT_NAME, PROJECT_BRIEF and INPUT. List the project README and handwritten files explicitly. Update INPUT when files change. Keep generated files and build directories out of the list.
5. From the project directory, run the commands below. Check warnings, the main page, API links, private members, source listings and relevant diagrams. A Qt build is not required for documentation.
6. Track the READMEs, guide, Doxyfiles and documented sources. Regenerate doc/html locally. For projects directly below the solution root, use /*/doc/html/ in the root .gitignore.

```powershell
doxygen Doxyfile
Start-Process .\doc\html\index.html
```

## Portable Doxyfile example

Doxygen and Graphviz (dot) must be on PATH. The example uses Qt macros. For plain C++, remove the Qt definitions.

```text
PROJECT_NAME = 01HeapStack
PROJECT_BRIEF = "Tracing object lifetimes on the stack and heap"
OUTPUT_DIRECTORY = doc
INPUT = README.md main.cpp house.h house.cpp
USE_MDFILE_AS_MAINPAGE = README.md
EXTRACT_ALL = NO
EXTRACT_PRIVATE = YES
SOURCE_BROWSER = YES
INLINE_SOURCES = YES
FULL_PATH_NAMES = NO
GENERATE_HTML = YES
GENERATE_LATEX = NO
QUIET = YES
WARN_IF_UNDOCUMENTED = YES
WARN_IF_DOC_ERROR = YES
ENABLE_PREPROCESSING = YES
MACRO_EXPANSION = YES
EXPAND_ONLY_PREDEF = YES
PREDEFINED = Q_OBJECT= QT_BEGIN_NAMESPACE= QT_END_NAMESPACE=
HAVE_DOT = YES
DOT_IMAGE_FORMAT = svg
CLASS_GRAPH = YES
COLLABORATION_GRAPH = YES
INCLUDE_GRAPH = YES
INCLUDED_BY_GRAPH = YES
CALL_GRAPH = YES
CALLER_GRAPH = YES
OUTPUT_LANGUAGE = English
RECURSIVE = YES
FILE_PATTERNS = *.md *.cpp *.h *.hpp
```

## 1. Project Structure

The project has a structure similar to:

``` text
EjemploDoxy/
├── README.md
├── Doxyfile
├── main.cpp
├── ExampleClass.cpp
├── ExampleClass.h
└── doc/
    └── html/
```

The important documentation-related files are:

-   `Doxyfile`: Doxygen configuration file.
-   `README.md`: project introduction and main Doxygen page.
-   `doc/html/`: generated HTML documentation.
-   `doc/html/index.html`: entry point for browsing the generated
    documentation.

------------------------------------------------------------------------

## 2. Doxygen Comments Used in the C++ Code

The project uses triple-slash comments:

``` cpp
/// @brief Calculates the population standard deviation of recent log returns
/// @param symbol Asset whose price history is used
/// @param windowSize Maximum number of consecutive returns to include
/// @return Non-annualized volatility
std::optional<double> calculateVolatility(
    const std::string& symbol,
    int windowSize = 30);
```

Doxygen recognizes `///` as a documentation comment.

Some of the tags used in the project are:

-   `@file` - documents a file.
-   `@class` - documents a class.
-   `@brief` - short description.
-   `@details` - more detailed description.
-   `@param` - documents a function parameter.
-   `@return` - documents the return value.
-   `@tparam` - documents a template parameter.
-   `@note` - adds an important note.
-   `@warning` - adds a warning.
-   `@pre` - describes a precondition.
-   `@post` - describes a postcondition.
-   `@code` / `@endcode` - includes a code example.

Example for a template:

``` cpp
/// @brief Calculates the arithmetic mean of a collection of asset returns
/// @tparam PriceContainer Container type holding the return values
/// @param returns Collection of asset returns
/// @param riskFreeRate Reserved risk-free rate
/// @return Arithmetic mean of the returns
template<typename PriceContainer>
double calculateSharpeRatio(
    const PriceContainer& returns,
    double riskFreeRate = 0.02);
```

------------------------------------------------------------------------

## 3. Initial Doxywizard Project Configuration

The working directory was configured as the root directory of the
project.

Example:

``` text
C:\Dev\Projects\EjemploDoxy
```

The basic project information was configured in:

``` text
Wizard -> Project
```

with values similar to:

``` text
Project name:        EjemploDoxy
Project synopsis:    Example C++ project documented with Doxygen
Project version:     1.0
```

The source directory was set to the project directory.

Recursive scanning was enabled so Doxygen can also process files if the
project is later organized into subdirectories such as:

``` text
src/
include/
tests/
```

The destination directory was configured as:

``` text
doc
```

Therefore, the generated HTML documentation is placed under:

``` text
doc/html/
```

------------------------------------------------------------------------

## 4. Documentation Mode

The project was initially configured to document entities that contain
Doxygen documentation.

The source language is C++.

The main output format enabled is:

``` text
HTML
```

LaTeX/PDF output has not been configured at this stage.

------------------------------------------------------------------------

## 5. The Doxyfile

The Doxygen configuration was saved in the project root as:

``` text
Doxyfile
```

This file contains all the configuration required to regenerate the
documentation.

The documentation can therefore be generated without opening Doxywizard:

``` powershell
doxygen Doxyfile
```

The normal workflow is:

``` text
C++ source files
      +
   README.md
      +
   Doxyfile
      |
      v
    Doxygen
      |
      v
 doc/html/
      |
      v
 index.html
```

------------------------------------------------------------------------

## 6. Opening the Generated Documentation

The generated documentation is a static HTML website.

The main entry point is:

``` text
doc/html/index.html
```

On Windows it can be opened directly by double-clicking `index.html`.

It can also be opened from PowerShell:

``` powershell
start .\doc\html\index.html
```

The many HTML, CSS, JavaScript, image and SVG files generated inside
`doc/html/` belong to the documentation website and should normally not
be opened individually.

Navigation should normally start from:

``` text
index.html
```

------------------------------------------------------------------------

## 7. Graphviz / Dot Integration

Graphviz support was enabled in Doxygen so that Doxygen can use the
`dot` program to generate diagrams.

The important Doxygen setting is:

``` text
HAVE_DOT = YES
```

Because `dot` is available through the Windows `PATH`, no explicit
`DOT_PATH` was required.

Conceptually:

``` text
Doxygen
   |
   v
 dot / Graphviz
   |
   v
 diagrams
   |
   v
 HTML documentation
```

------------------------------------------------------------------------

## 8. Class and Relationship Diagrams

Graph-related options were enabled, including the relevant class and
relationship diagrams.

The configuration includes options such as:

``` text
CLASS_GRAPH         = YES
COLLABORATION_GRAPH = YES
INCLUDE_GRAPH       = YES
INCLUDED_BY_GRAPH   = YES
```

These diagrams become more useful as the number of classes and
relationships in a project increases.

------------------------------------------------------------------------

## 9. Include Graphs

Include graphs were enabled.

They allow Doxygen to represent dependencies between source/header
files.

For example, a header may conceptually produce a graph such as:

``` text
ExampleClass.h
        |
        +----> vector
        +----> map
        +----> string
        +----> chrono
        +----> optional
```

The reverse graph can show which files include a particular file.

The relevant options are:

``` text
INCLUDE_GRAPH     = YES
INCLUDED_BY_GRAPH = YES
```

These diagrams are useful in larger C++ projects for understanding
header dependencies.

------------------------------------------------------------------------

## 10. Call Graphs

Call graphs were enabled:

``` text
CALL_GRAPH = YES
```

A call graph answers:

> Which functions does this function call?

For example, in a generic project:

``` text
processData()
     |
     v
 validateData()
```

because `generateEfficientFrontier()` contains a call similar to:

``` cpp
if (validateData()) {
    // Continue processing...
}
```

Another example is:

``` text
runApplication()
       |
       v
 processData()
```

Doxygen displays these relationships in the documentation with a section
such as:

``` text
Here is the call graph for this function:
```

Graphviz generates the graphical representation.

------------------------------------------------------------------------

## 11. Caller Graphs

Caller graphs were also enabled:

``` text
CALLER_GRAPH = YES
```

A caller graph answers the opposite question:

> Which functions call this function?

For example, from the point of view of `optimizePortfolio()`:

``` text
processData()
     |
     v
 validateData()
```

The same relationship is now interpreted as:

``` text
validateData() is called by processData()
```

Therefore:

``` text
Call Graph   -> Who do I call?
Caller Graph -> Who calls me?
```

Both are particularly useful when studying or maintaining a large
codebase.

------------------------------------------------------------------------

## 12. Source Browser

Enable SOURCE_BROWSER for complete files and INLINE_SOURCES for function bodies on API pages. Add a short Source code section near the top of each project README. Link directly to the generated source listings using relative HTML paths, for example [house.cpp](house_8cpp_source.html). Check the actual *_source.html names after generation and verify each link from index.html. In Files > File List, the icon opens the source and the filename opens the reference page.

Source-code browsing was enabled:

``` text
SOURCE_BROWSER = YES
INLINE_SOURCES = YES
```

This allows the generated documentation to provide navigation through
the project's source code.

It is useful for developer-oriented documentation because the
documentation can be used not only to inspect API descriptions but also
to navigate the implementation.

The source browser can be accessed through the generated file
documentation.

------------------------------------------------------------------------

## 13. Private Members

Private entities were enabled with:

``` text
EXTRACT_PRIVATE = YES
```

This means Doxygen can also document private members such as:

``` cpp
std::vector<int> internalData;
std::string configurationPath;
bool initialized;
```

This setting is useful for **internal developer documentation**.

For documentation intended strictly as a public API, private
implementation details would often be hidden instead.

------------------------------------------------------------------------

## 14. Markdown Files

Doxygen is configured to process Markdown files.

The `FILE_PATTERNS` configuration includes:

``` text
*.md
```

`FILE_PATTERNS` should not be confused with:

``` text
FILTER_PATTERNS
```

`FILTER_PATTERNS` is used to associate external filters with particular
file patterns and was not required for the `README.md`.

------------------------------------------------------------------------

## 15. README.md as the Main Page

A file named:

``` text
README.md
```

was created in the root directory of the project.

It contains a project overview with sections such as:

``` markdown
# EjemploDoxy

Example C++ project used to demonstrate source-code documentation with Doxygen.

## Overview

...

## Main Features

...

## Main Classes

- ExampleNamespace::ExampleClass
- ExampleNamespace::AnotherClass

## Requirements

- C++17 or later
- Doxygen
- Graphviz
```

The Doxygen configuration was then changed so this Markdown file becomes
the main documentation page:

``` text
USE_MDFILE_AS_MAINPAGE = README.md
```

After regenerating the documentation:

``` powershell
doxygen Doxyfile
```

the contents of `README.md` appear as the main page in:

``` text
doc/html/index.html
```

------------------------------------------------------------------------

## 16. Automatic Links to C++ Entities

A `README.md` can contain fully qualified class names such as:

``` markdown
## Main Classes

- ExampleNamespace::ExampleClass
- ExampleNamespace::AnotherClass
```

Doxygen recognizes these fully qualified C++ entity names and
automatically converts them into navigable links when it knows the
corresponding classes.

Therefore, it was not necessary to explicitly write:

``` text
@ref
```

for these class names.

An explicit `@ref` can still be useful when custom link text is
required.

For example:

``` text
@ref ExampleNamespace::ExampleClass "example class"
```

------------------------------------------------------------------------

## 17. Current Documentation Workflow

After modifying C++ documentation comments or `README.md`, the
documentation can be regenerated from the project root with:

``` powershell
doxygen Doxyfile
```

Then open or refresh:

``` text
doc/html/index.html
```

The complete workflow is therefore:

``` text
Edit source / README
        |
        v
doxygen Doxyfile
        |
        +----> parses /// comments
        +----> processes README.md
        +----> analyzes C++ entities
        +----> builds source navigation
        +----> invokes Graphviz/dot
        +----> creates call/caller graphs
        +----> creates include diagrams
        |
        v
doc/html/index.html
```

------------------------------------------------------------------------

## 18. Current Relevant Doxygen Settings

The most important settings configured so far are summarized below:

``` text
HTML output               = enabled
RECURSIVE                  = YES
HAVE_DOT                   = YES
CLASS_GRAPH                = YES
COLLABORATION_GRAPH        = YES
INCLUDE_GRAPH              = YES
INCLUDED_BY_GRAPH          = YES
CALL_GRAPH                 = YES
CALLER_GRAPH               = YES
SOURCE_BROWSER             = YES
EXTRACT_PRIVATE            = YES
USE_MDFILE_AS_MAINPAGE     = README.md
FILE_PATTERNS              includes *.md
```

The documentation output directory is:

``` text
doc/html/
```

and its entry point is:

``` text
doc/html/index.html
```

------------------------------------------------------------------------

## 19. Key Idea

The source files remain the primary source of API documentation through
comments such as:

``` cpp
/// @brief ...
/// @param ...
/// @return ...
```

while `README.md` provides the project-level introduction.

The `Doxyfile` defines how everything is processed and Graphviz adds
structural diagrams.

Together:

``` text
README.md                  -> Project-level documentation
C++ /// comments           -> Classes, methods and API documentation
Doxyfile                   -> Documentation configuration
Graphviz                   -> Diagrams
doc/html/index.html       -> Generated documentation website
```

## 20. Qt projects

- Distinguish C++ inheritance from QObject ownership. Explain who destroys each object and when the event loop starts or stops.
- For Widgets, describe relevant Designer controls, layouts and resources. Document the window, UI helper ownership and slots in the header.
- Keep EXTRACT_PRIVATE enabled for private slots. Expand only predefined macros. Preserve signals and slots so Doxygen can classify them.
- Describe the sender, signal, receiver and slot for important connections. Use an explicit dot diagram if runtime connections need illustration. Verify the diagram and slot classification in the HTML.
