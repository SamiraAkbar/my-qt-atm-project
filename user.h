#ifndef USER_H
#define USER_H

#include <QString>
#include <QVector>

struct Transaction {
    QString type;
    double amount;
};

class User {
public:
    QString username;
    QString pin;
    double balance;
    QVector<Transaction> history;

    User() : balance(0) {}

    User(const QString& uname, const QString& pinCode)
        : username(uname), pin(pinCode), balance(0) {}

    void addTransaction(const QString& type, double amount) {
        history.append({type, amount});
    }
};

#endif // USER_H
