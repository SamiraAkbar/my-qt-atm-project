#include "user.h"

User::User() : balance(0) {}

User::User(const QString &name, const QString &mobile, const QString &pin, double balance)
    : name(name), mobile(mobile), pin(pin), balance(balance) {}

bool User::validatePin(const QString &enteredPin) const {
    return pin == enteredPin;
}

void User::deposit(double amount) {
    balance += amount;
    history.append("Deposited ৳" + QString::number(amount));
}

bool User::withdraw(double amount) {
    if (balance >= amount) {
        balance -= amount;
        history.append("Withdrew ৳" + QString::number(amount));
        return true;
    }
    return false;
}

void User::setPin(const QString &newPin) {
    pin = newPin;
    history.append("PIN changed.");
}

QString User::toString() const {
    return name + "," + mobile + "," + pin + "," + QString::number(balance);
}

User User::fromString(const QString &line) {
    QStringList parts = line.split(",");
    if (parts.size() >= 4) {
        return User(parts[0], parts[1], parts[2], parts[3].toDouble());
    }
    return User();
}
