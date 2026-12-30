/// @file main.cpp
/// @brief Traces four House lifetimes using local storage, manual deletion and smart pointers.
#include <QCoreApplication>
#include <QDebug>
#include <memory>
#include "house.h"

/// @brief Creates four houses and logs their descriptions and destruction order.
/// @details Each house has a null QObject parent. The raw pointer requires explicit
/// deletion. At scope exit the sole shared owner releases its house first, followed
/// by the unique owner and finally the local House.
void do_stuff() {
    // The local house survives until the end of this function.
    House h1(nullptr,"First");
    h1.print_info();

    // Delete this house before creating either smart pointer.
    House* p_h1 = new House(nullptr,"First");
    p_h1->print_info();
    delete p_h1;

    // The unique pointer is the only owner of the house named Second.
    std::unique_ptr<House> up_house_1 {new House(nullptr,"Second")};
    up_house_1->print_info();

    // No copies are made, so this is also the last shared owner.
    std::shared_ptr<House> shrd_ptr_1{ new House(nullptr,"Third") };
    shrd_ptr_1->print_info();
}

/// @brief Runs the ownership example before entering the Qt event loop.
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
