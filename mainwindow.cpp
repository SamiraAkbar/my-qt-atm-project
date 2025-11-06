
#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), currentUser(nullptr) {
    setWindowTitle("Mini ATM");

    stack = new QStackedWidget(this);
    setCentralWidget(stack);

    // --- Login Screen ---
    loginWidget = new QWidget;
    QVBoxLayout *loginLayout = new QVBoxLayout(loginWidget);
    loginUsernameEdit = new QLineEdit;
    loginUsernameEdit->setPlaceholderText("Username");
    loginPinEdit = new QLineEdit;
    loginPinEdit->setPlaceholderText("PIN");
    loginPinEdit->setEchoMode(QLineEdit::Password);
    loginBtn = new QPushButton("Login");
    goToRegisterBtn = new QPushButton("Register New User");
    loginMsg = new QLabel;
    loginMsg->setStyleSheet("color: red");

    loginLayout->addWidget(loginUsernameEdit);
    loginLayout->addWidget(loginPinEdit);
    loginLayout->addWidget(loginBtn);
    loginLayout->addWidget(goToRegisterBtn);
    loginLayout->addWidget(loginMsg);

    connect(loginBtn, &QPushButton::clicked, this, &MainWindow::loginUser);
    connect(goToRegisterBtn, &QPushButton::clicked, [this]{
        loginMsg->clear();
        stack->setCurrentWidget(registerWidget);
    });

    // --- Register Screen ---
    registerWidget = new QWidget;
    QVBoxLayout *regLayout = new QVBoxLayout(registerWidget);
    regUsernameEdit = new QLineEdit;
    regUsernameEdit->setPlaceholderText("Choose Username");
    regPinEdit = new QLineEdit;
    regPinEdit->setPlaceholderText("Choose PIN");
    regPinEdit->setEchoMode(QLineEdit::Password);
    registerBtn = new QPushButton("Register");
    backToLoginBtn = new QPushButton("Back to Login");
    regMsg = new QLabel;
    regMsg->setStyleSheet("color: red");

    regLayout->addWidget(regUsernameEdit);
    regLayout->addWidget(regPinEdit);
    regLayout->addWidget(registerBtn);
    regLayout->addWidget(backToLoginBtn);
    regLayout->addWidget(regMsg);

    connect(registerBtn, &QPushButton::clicked, this, &MainWindow::registerUser);
    connect(backToLoginBtn, &QPushButton::clicked, [this]{
        regMsg->clear();
        stack->setCurrentWidget(loginWidget);
    });

    // --- Main Menu ---
    menuWidget = new QWidget;
    QVBoxLayout *menuLayout = new QVBoxLayout(menuWidget);
    welcomeLabel = new QLabel;
    depositBtn = new QPushButton("Deposit Money");
    withdrawBtn = new QPushButton("Withdraw Money");
    changePinBtn = new QPushButton("Change PIN");
    transactionHistoryBtn = new QPushButton("Transaction History");
    logoutBtn = new QPushButton("Logout");
    menuMsg = new QLabel;
    menuMsg->setStyleSheet("color: green");

    menuLayout->addWidget(welcomeLabel);
    menuLayout->addWidget(depositBtn);
    menuLayout->addWidget(withdrawBtn);
    menuLayout->addWidget(changePinBtn);
    menuLayout->addWidget(transactionHistoryBtn);
    menuLayout->addWidget(logoutBtn);
    menuLayout->addWidget(menuMsg);

    connect(depositBtn, &QPushButton::clicked, [this]{
        if (!currentUser) return;
        transactionMsg->clear();
        amountEdit->clear();
        confirmDepositBtn->show();
        confirmWithdrawBtn->hide();
        stack->setCurrentWidget(transactionWidget);
    });
    connect(withdrawBtn, &QPushButton::clicked, [this]{
        if (!currentUser) return;
        transactionMsg->clear();
        amountEdit->clear();
        confirmDepositBtn->hide();
        confirmWithdrawBtn->show();
        stack->setCurrentWidget(transactionWidget);
    });
    connect(changePinBtn, &QPushButton::clicked, [this]{
        if (!currentUser) return;
        oldPinEdit->clear();
        newPinEdit->clear();
        changePinMsg->clear();
        stack->setCurrentWidget(changePinWidget);
    });
    connect(transactionHistoryBtn, &QPushButton::clicked, this, &MainWindow::showTransactionHistory);
    connect(logoutBtn, &QPushButton::clicked, this, &MainWindow::logoutUser);

    // --- Transaction Screen ---
    transactionWidget = new QWidget;
    QVBoxLayout *transLayout = new QVBoxLayout(transactionWidget);
    amountEdit = new QLineEdit;
    amountEdit->setPlaceholderText("Amount");
    confirmDepositBtn = new QPushButton("Confirm Deposit");
    confirmWithdrawBtn = new QPushButton("Confirm Withdraw");
    backToMenuBtn = new QPushButton("Back to Menu");
    transactionMsg = new QLabel;
    transactionMsg->setStyleSheet("color: red");

    transLayout->addWidget(amountEdit);
    transLayout->addWidget(confirmDepositBtn);
    transLayout->addWidget(confirmWithdrawBtn);
    transLayout->addWidget(backToMenuBtn);
    transLayout->addWidget(transactionMsg);

    connect(confirmDepositBtn, &QPushButton::clicked, this, &MainWindow::depositMoney);
    connect(confirmWithdrawBtn, &QPushButton::clicked, this, &MainWindow::withdrawMoney);
    connect(backToMenuBtn, &QPushButton::clicked, [this]{
        menuMsg->clear();
        stack->setCurrentWidget(menuWidget);
    });

    // --- Change PIN Screen ---
    changePinWidget = new QWidget;
    QVBoxLayout *changePinLayout = new QVBoxLayout(changePinWidget);
    oldPinEdit = new QLineEdit;
    oldPinEdit->setPlaceholderText("Old PIN");
    oldPinEdit->setEchoMode(QLineEdit::Password);
    newPinEdit = new QLineEdit;
    newPinEdit->setPlaceholderText("New PIN");
    newPinEdit->setEchoMode(QLineEdit::Password);
    confirmChangePinBtn = new QPushButton("Change PIN");
    backToMenuFromPinBtn = new QPushButton("Back to Menu");
    changePinMsg = new QLabel;
    changePinMsg->setStyleSheet("color: red");

    changePinLayout->addWidget(oldPinEdit);
    changePinLayout->addWidget(newPinEdit);
    changePinLayout->addWidget(confirmChangePinBtn);
    changePinLayout->addWidget(backToMenuFromPinBtn);
    changePinLayout->addWidget(changePinMsg);

    connect(confirmChangePinBtn, &QPushButton::clicked, this, &MainWindow::changePin);
    connect(backToMenuFromPinBtn, &QPushButton::clicked, [this]{
        menuMsg->clear();
        stack->setCurrentWidget(menuWidget);
    });

    // --- Transaction History Screen ---
    historyWidget = new QWidget;
    QVBoxLayout *historyLayout = new QVBoxLayout(historyWidget);
    historyText = new QTextEdit;
    historyText->setReadOnly(true);
    backToMenuFromHistoryBtn = new QPushButton("Back to Menu");

    historyLayout->addWidget(historyText);
    historyLayout->addWidget(backToMenuFromHistoryBtn);

    connect(backToMenuFromHistoryBtn, &QPushButton::clicked, [this]{
        menuMsg->clear();
        stack->setCurrentWidget(menuWidget);
    });

    stack->addWidget(loginWidget);
    stack->addWidget(registerWidget);
    stack->addWidget(menuWidget);
    stack->addWidget(transactionWidget);
    stack->addWidget(changePinWidget);
    stack->addWidget(historyWidget);

    loadUsers();
    stack->setCurrentWidget(loginWidget);
}

MainWindow::~MainWindow() {
    saveUsers();
}

void MainWindow::loadUsers() {
    users.clear();
    QFile file("users.txt");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        if (line.isEmpty()) continue;
        QStringList parts = line.split('|');
        if (parts.size() < 4) continue;

        User u(parts[0], parts[1]);
        u.balance = parts[2].toDouble();

        QStringList transList = parts[3].split(';', Qt::SkipEmptyParts);
        for (const QString& t : transList) {
            QStringList tparts = t.split(':');
            if (tparts.size() == 2) {
                u.history.append({tparts[0], tparts[1].toDouble()});
            }
        }
        users.append(u);
    }
}

void MainWindow::saveUsers() {
    QFile file("users.txt");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Cannot save user data.");
        return;
    }
    QTextStream out(&file);
    for (const User& u : users) {
        out << u.username << "|" << u.pin << "|" << u.balance << "|";
        for (const Transaction& t : u.history) {
            out << t.type << ":" << t.amount << ";";
        }
        out << "\n";
    }
}

User* MainWindow::findUser(const QString& username) {
    for (User &u : users) {
        if (u.username == username) {
            return &u;
        }
    }
    return nullptr;
}

void MainWindow::registerUser() {
    QString uname = regUsernameEdit->text().trimmed();
    QString pin = regPinEdit->text();

    if (uname.isEmpty() || pin.isEmpty()) {
        regMsg->setText("Please enter username and PIN");
        return;
    }
    if (findUser(uname)) {
        regMsg->setText("Username already exists");
        return;
    }
    if (pin.length() < 4) {
        regMsg->setText("PIN must be at least 4 characters");
        return;
    }

    users.append(User(uname, pin));
    saveUsers();

    regMsg->setStyleSheet("color: green");
    regMsg->setText("User registered successfully!");
    regUsernameEdit->clear();
    regPinEdit->clear();
}

void MainWindow::loginUser() {
    QString uname = loginUsernameEdit->text().trimmed();
    QString pin = loginPinEdit->text();

    User* u = findUser(uname);
    if (!u || u->pin != pin) {
        loginMsg->setText("Invalid username or PIN");
        return;
    }

    currentUser = u;
    welcomeLabel->setText("Welcome, " + currentUser->username + "\nBalance: " + QString::number(currentUser->balance, 'f', 2));
    loginMsg->clear();
    stack->setCurrentWidget(menuWidget);
}

void MainWindow::logoutUser() {
    currentUser = nullptr;
    loginUsernameEdit->clear();
    loginPinEdit->clear();
    stack->setCurrentWidget(loginWidget);
}

void MainWindow::depositMoney() {
    if (!currentUser) return;
    bool ok;
    double amt = amountEdit->text().toDouble(&ok);
    if (!ok || amt <= 0) {
        transactionMsg->setText("Enter a valid amount");
        return;
    }

    currentUser->balance += amt;
    currentUser->addTransaction("Deposit", amt);
    saveUsers();

    welcomeLabel->setText("Welcome, " + currentUser->username + "\nBalance: " + QString::number(currentUser->balance, 'f', 2));
    menuMsg->setText("Deposited successfully");
    stack->setCurrentWidget(menuWidget);
}

void MainWindow::withdrawMoney() {
    if (!currentUser) return;
    bool ok;
    double amt = amountEdit->text().toDouble(&ok);
    if (!ok || amt <= 0) {
        transactionMsg->setText("Enter a valid amount");
        return;
    }
    if (amt > currentUser->balance) {
        transactionMsg->setText("Insufficient balance");
        return;
    }

    currentUser->balance -= amt;
    currentUser->addTransaction("Withdraw", amt);
    saveUsers();

    welcomeLabel->setText("Welcome, " + currentUser->username + "\nBalance: " + QString::number(currentUser->balance, 'f', 2));
    menuMsg->setText("Withdrawn successfully");
    stack->setCurrentWidget(menuWidget);
}

void MainWindow::changePin() {
    if (!currentUser) return;
    QString oldPin = oldPinEdit->text();
    QString newPin = newPinEdit->text();

    if (oldPin != currentUser->pin) {
        changePinMsg->setText("Old PIN is incorrect");
        return;
    }
    if (newPin.length() < 4) {
        changePinMsg->setText("New PIN too short");
        return;
    }

    currentUser->pin = newPin;
    saveUsers();

    QMessageBox::information(this, "Success", "PIN changed successfully.");
    stack->setCurrentWidget(menuWidget);
}

void MainWindow::showTransactionHistory() {
    if (!currentUser) return;
    historyText->clear();

    if (currentUser->history.isEmpty()) {
        historyText->setText("No transactions found.");
    } else {
        for (const Transaction& t : currentUser->history) {
            historyText->append(t.type + ": " + QString::number(t.amount, 'f', 2));
        }
    }

    stack->setCurrentWidget(historyWidget);
}
