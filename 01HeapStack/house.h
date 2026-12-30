/// @file house.h
/// @brief Declares the object used to trace construction and destruction.
#pragma once

#include <QObject>

/// @brief Logs lifetime events and stores a description for debug output.
class House : public QObject
{
    Q_OBJECT
public:
    /// @brief Constructs a house and logs its creation.
    /// @param parent Optional QObject owner. A null pointer leaves ownership with the caller.
    /// @param descr Description copied into the house for later messages.
    explicit House(QObject* parent = nullptr, const QString& descr = "");

    /// @brief Logs the description before the members are destroyed.
    ~House();

    /// @brief Writes the house description to the Qt debug stream.
    void print_info()const;

private:
    QString m_descr; ///< Description shown when printing or destroying this house.
};
