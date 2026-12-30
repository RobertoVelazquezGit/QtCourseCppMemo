/// @file main.cpp
/// @brief Demonstrates automatic cleanup of a QObject tree owned by a unique pointer.
#include <QCoreApplication>
#include <QDebug>
#include <memory>
#include "house.h"

/// @brief Creates a parent and two children whose lifetimes end at scope exit.
/// @details The unique pointer deletes the parent. Its QObject base destructor
/// then deletes both children before control returns to main().
void do_stuff() {

    // Alternative raw owner, paired with the commented delete below.
    //House* p_parent = new House(nullptr,"Parent");

    // get() gives each child the parent address while the unique pointer retains ownership.
    std::unique_ptr<House> p_parent{ new House(nullptr,"Parent") };

    House* p_house1 = new House(p_parent.get(), "House1");

    House* p_house2 = new House(p_parent.get(), "House2");

    //delete p_parent;
}

/// @brief Logs the lifetime example before starting the Qt event loop.
/// @param argc Number of command-line arguments.
/// @param argv Command-line argument strings.
/// @return Exit code from the Qt event loop.
int main(int argc, char* argv[])
{
    QCoreApplication a(argc, argv);
    qDebug() << "Starting...";
    do_stuff();
    qDebug() << "Ending...";

    return a.exec();
}
