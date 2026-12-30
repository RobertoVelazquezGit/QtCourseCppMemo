/// @file main.cpp
/// @brief Compares automatic and dynamic storage duration in a Qt console application.
#include <QtCore/QCoreApplication>

#include <QDebug>
#include "house.h"


/// @brief Destroys a dynamically allocated House before the local House leaves scope.
void do_stuff() {
    //Stack memory    
    House h1(nullptr,"First"); // Stack object
    h1.print_info();
    

    //Heap memory
    House* p_h1 = new House(nullptr, "First");
    p_h1->print_info();
    delete p_h1;
}

/// @brief Runs the lifetime example before starting the Qt event loop.
/// @param argc Number of command-line arguments.
/// @param argv Command-line argument strings.
/// @return Exit code from the Qt event loop.
int main(int argc, char* argv[])
{
    QCoreApplication a(argc, argv);
    do_stuff();

    qDebug() << "Done!";

    return a.exec();
}
