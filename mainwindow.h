#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QTextEdit>
#include "user.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    QStackedWidget *stack;
    QWidget *loginWidget, *registerWidget, *menuWidget, *transactionWidget, *changePinWidget, *historyWidget;

    // Login screen
    QLineEdit *loginUsernameEdit, *loginPinEdit;
    QPushButton *loginBtn, *goToRegisterBtn;
    QLabel *loginMsg;

    // Register screen
    QLineEdit *regUsernameEdit, *regPinEdit;
    QPushButton *registerBtn, *backToLoginBtn;
    QLabel *regMsg;

    // Menu
    QLabel *welcomeLabel, *menuMsg;
    QPushButton *depositBtn, *withdrawBtn, *changePinBtn, *transactionHistoryBtn, *logoutBtn;

    // Transaction
    QLineEdit *amountEdit;
    QPushButton *confirmDepositBtn, *confirmWithdrawBtn, *backToMenuBtn;
    QLabel *transactionMsg;

    // Change PIN
    QLineEdit *oldPinEdit, *newPinEdit;
    QPushButton *confirmChangePinBtn, *backToMenuFromPinBtn;
    QLabel *changePinMsg;

    // Transaction history
    QTextEdit *historyText;
    QPushButton *backToMenuFromHistoryBtn;

    // Logic
    QVector<User> users;
    User* currentUser;

    void loadUsers();
    void saveUsers();
    User* findUser(const QString& username);

private slots:
    void registerUser();
    void loginUser();
    void logoutUser();
    void depositMoney();
    void withdrawMoney();
    void changePin();
    void showTransactionHistory();
};

#endif // MAINWINDOW_H
