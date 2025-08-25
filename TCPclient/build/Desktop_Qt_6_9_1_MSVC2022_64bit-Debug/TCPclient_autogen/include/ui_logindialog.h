/********************************************************************************
** Form generated from reading UI file 'logindialog.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGINDIALOG_H
#define UI_LOGINDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_LoginDialog
{
public:
    QVBoxLayout *verticalLayout;
    QStackedWidget *stackedWidget;
    QWidget *loginPage;
    QVBoxLayout *verticalLayout_2;
    QLabel *loginTitleLabel;
    QSpacerItem *verticalSpacer;
    QFormLayout *loginFormLayout;
    QLabel *usernameLabel;
    QLineEdit *usernameLineEdit;
    QLabel *passwordLabel;
    QLineEdit *passwordLineEdit;
    QLabel *showPasswordLabel;
    QCheckBox *showPasswordCheckBox;
    QSpacerItem *verticalSpacer_2;
    QHBoxLayout *loginButtonLayout;
    QPushButton *loginButton;
    QPushButton *switchToRegisterButton;
    QWidget *registerPage;
    QVBoxLayout *verticalLayout_3;
    QLabel *registerTitleLabel;
    QSpacerItem *verticalSpacer_3;
    QFormLayout *registerFormLayout;
    QLabel *newUsernameLabel;
    QLineEdit *newUsernameLineEdit;
    QLabel *newPasswordLabel;
    QLineEdit *newPasswordLineEdit;
    QLabel *confirmPasswordLabel;
    QLineEdit *confirmPasswordLineEdit;
    QLabel *showRegisterPasswordLabel;
    QCheckBox *showRegisterPasswordCheckBox;
    QSpacerItem *verticalSpacer_4;
    QHBoxLayout *registerButtonLayout;
    QPushButton *registerButton;
    QPushButton *switchToLoginButton;

    void setupUi(QDialog *LoginDialog)
    {
        if (LoginDialog->objectName().isEmpty())
            LoginDialog->setObjectName("LoginDialog");
        LoginDialog->resize(400, 300);
        LoginDialog->setStyleSheet(QString::fromUtf8("QWidget {\n"
"    background-color: #f8f9fa;\n"
"    font-family: 'Microsoft YaHei UI', 'Segoe UI', Arial, sans-serif;\n"
"    color: #343a40;\n"
"}\n"
"\n"
"QGroupBox {\n"
"    font-weight: bold;\n"
"    border: 1px solid #dee2e6;\n"
"    border-radius: 10px;\n"
"    margin-top: 1.5ex;\n"
"    padding-top: 12px;\n"
"    background-color: white;\n"
"    box-shadow: 0 2px 5px rgba(0, 0, 0, 0.05);\n"
"}\n"
"\n"
"QGroupBox::title {\n"
"    subcontrol-origin: margin;\n"
"    left: 15px;\n"
"    padding: 0 8px;\n"
"    color: #495057;\n"
"    font-size: 14px;\n"
"}\n"
"\n"
"QPushButton {\n"
"    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #4dabf7, stop:1 #3b8fd8);\n"
"    border: none;\n"
"    color: white;\n"
"    padding: 10px 18px;\n"
"    border-radius: 8px;\n"
"    font-weight: bold;\n"
"    min-height: 22px;\n"
"    font-size: 13px;\n"
"    letter-spacing: 0.5px;\n"
"    box-shadow: 0 2px 4px rgba(0, 0, 0, 0.1);\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background: qlineargradient(x1:0, y1:0, "
                        "x2:0, y2:1, stop:0 #339af0, stop:1 #2b7fc7);\n"
"    box-shadow: 0 3px 6px rgba(0, 0, 0, 0.15);\n"
"}\n"
"\n"
"QPushButton:pressed {\n"
"    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #1c7ed6, stop:1 #1971c2);\n"
"    box-shadow: 0 1px 2px rgba(0, 0, 0, 0.1);\n"
"}\n"
"\n"
"QPushButton:disabled {\n"
"    background: #ced4da;\n"
"    color: #f8f9fa;\n"
"}\n"
"\n"
"QLineEdit {\n"
"    border: 2px solid #e9ecef;\n"
"    border-radius: 8px;\n"
"    padding: 10px;\n"
"    background-color: white;\n"
"    selection-background-color: #4dabf7;\n"
"    color: #343a40;\n"
"    font-size: 13px;\n"
"    transition: border 0.3s ease;\n"
"}\n"
"\n"
"QLineEdit:focus {\n"
"    border-color: #4dabf7;\n"
"    background-color: #f8f9fa;\n"
"    box-shadow: 0 0 0 3px rgba(77, 171, 247, 0.15);\n"
"}\n"
"\n"
"QLineEdit:hover {\n"
"    border-color: #ced4da;\n"
"}\n"
"\n"
"QLabel {\n"
"    color: #495057;\n"
"    font-weight: 500;\n"
"    font-size: 13px;\n"
"}\n"
"\n"
"QCheckBox {\n"
"    color: #495057;\n"
"    fon"
                        "t-size: 12px;\n"
"    spacing: 5px;\n"
"}\n"
"\n"
"QCheckBox::indicator {\n"
"    width: 18px;\n"
"    height: 18px;\n"
"    border: 2px solid #ced4da;\n"
"    border-radius: 4px;\n"
"    background-color: white;\n"
"}\n"
"\n"
"QCheckBox::indicator:checked {\n"
"    background-color: #4dabf7;\n"
"    border-color: #4dabf7;\n"
"    image: url(:/icons/check.png);\n"
"}\n"
"\n"
"QCheckBox::indicator:hover {\n"
"    border-color: #adb5bd;\n"
"}\n"
"\n"
"#loginTitleLabel, #registerTitleLabel {\n"
"    color: #4dabf7;\n"
"    font-size: 18px;\n"
"    font-weight: bold;\n"
"    margin-bottom: 15px;\n"
"    letter-spacing: 0.5px;\n"
"}\n"
"\n"
"#switchButton {\n"
"    background: transparent;\n"
"    color: #4dabf7;\n"
"    border: none;\n"
"    font-size: 12px;\n"
"    text-decoration: underline;\n"
"    padding: 5px;\n"
"}\n"
"\n"
"#switchButton:hover {\n"
"    color: #1c7ed6;\n"
"    background: transparent;\n"
"}"));
        verticalLayout = new QVBoxLayout(LoginDialog);
        verticalLayout->setObjectName("verticalLayout");
        stackedWidget = new QStackedWidget(LoginDialog);
        stackedWidget->setObjectName("stackedWidget");
        loginPage = new QWidget();
        loginPage->setObjectName("loginPage");
        verticalLayout_2 = new QVBoxLayout(loginPage);
        verticalLayout_2->setObjectName("verticalLayout_2");
        loginTitleLabel = new QLabel(loginPage);
        loginTitleLabel->setObjectName("loginTitleLabel");
        QFont font;
        font.setPointSize(12);
        font.setBold(true);
        loginTitleLabel->setFont(font);
        loginTitleLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(loginTitleLabel);

        verticalSpacer = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        verticalLayout_2->addItem(verticalSpacer);

        loginFormLayout = new QFormLayout();
        loginFormLayout->setObjectName("loginFormLayout");
        usernameLabel = new QLabel(loginPage);
        usernameLabel->setObjectName("usernameLabel");

        loginFormLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, usernameLabel);

        usernameLineEdit = new QLineEdit(loginPage);
        usernameLineEdit->setObjectName("usernameLineEdit");

        loginFormLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, usernameLineEdit);

        passwordLabel = new QLabel(loginPage);
        passwordLabel->setObjectName("passwordLabel");

        loginFormLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, passwordLabel);

        passwordLineEdit = new QLineEdit(loginPage);
        passwordLineEdit->setObjectName("passwordLineEdit");
        passwordLineEdit->setEchoMode(QLineEdit::Password);

        loginFormLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, passwordLineEdit);

        showPasswordLabel = new QLabel(loginPage);
        showPasswordLabel->setObjectName("showPasswordLabel");

        loginFormLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, showPasswordLabel);

        showPasswordCheckBox = new QCheckBox(loginPage);
        showPasswordCheckBox->setObjectName("showPasswordCheckBox");

        loginFormLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, showPasswordCheckBox);


        verticalLayout_2->addLayout(loginFormLayout);

        verticalSpacer_2 = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        verticalLayout_2->addItem(verticalSpacer_2);

        loginButtonLayout = new QHBoxLayout();
        loginButtonLayout->setObjectName("loginButtonLayout");
        loginButton = new QPushButton(loginPage);
        loginButton->setObjectName("loginButton");

        loginButtonLayout->addWidget(loginButton);

        switchToRegisterButton = new QPushButton(loginPage);
        switchToRegisterButton->setObjectName("switchToRegisterButton");

        loginButtonLayout->addWidget(switchToRegisterButton);


        verticalLayout_2->addLayout(loginButtonLayout);

        stackedWidget->addWidget(loginPage);
        registerPage = new QWidget();
        registerPage->setObjectName("registerPage");
        verticalLayout_3 = new QVBoxLayout(registerPage);
        verticalLayout_3->setObjectName("verticalLayout_3");
        registerTitleLabel = new QLabel(registerPage);
        registerTitleLabel->setObjectName("registerTitleLabel");
        registerTitleLabel->setFont(font);
        registerTitleLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_3->addWidget(registerTitleLabel);

        verticalSpacer_3 = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        verticalLayout_3->addItem(verticalSpacer_3);

        registerFormLayout = new QFormLayout();
        registerFormLayout->setObjectName("registerFormLayout");
        newUsernameLabel = new QLabel(registerPage);
        newUsernameLabel->setObjectName("newUsernameLabel");

        registerFormLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, newUsernameLabel);

        newUsernameLineEdit = new QLineEdit(registerPage);
        newUsernameLineEdit->setObjectName("newUsernameLineEdit");

        registerFormLayout->setWidget(0, QFormLayout::ItemRole::FieldRole, newUsernameLineEdit);

        newPasswordLabel = new QLabel(registerPage);
        newPasswordLabel->setObjectName("newPasswordLabel");

        registerFormLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, newPasswordLabel);

        newPasswordLineEdit = new QLineEdit(registerPage);
        newPasswordLineEdit->setObjectName("newPasswordLineEdit");
        newPasswordLineEdit->setEchoMode(QLineEdit::Password);

        registerFormLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, newPasswordLineEdit);

        confirmPasswordLabel = new QLabel(registerPage);
        confirmPasswordLabel->setObjectName("confirmPasswordLabel");

        registerFormLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, confirmPasswordLabel);

        confirmPasswordLineEdit = new QLineEdit(registerPage);
        confirmPasswordLineEdit->setObjectName("confirmPasswordLineEdit");
        confirmPasswordLineEdit->setEchoMode(QLineEdit::Password);

        registerFormLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, confirmPasswordLineEdit);

        showRegisterPasswordLabel = new QLabel(registerPage);
        showRegisterPasswordLabel->setObjectName("showRegisterPasswordLabel");

        registerFormLayout->setWidget(3, QFormLayout::ItemRole::LabelRole, showRegisterPasswordLabel);

        showRegisterPasswordCheckBox = new QCheckBox(registerPage);
        showRegisterPasswordCheckBox->setObjectName("showRegisterPasswordCheckBox");

        registerFormLayout->setWidget(3, QFormLayout::ItemRole::FieldRole, showRegisterPasswordCheckBox);


        verticalLayout_3->addLayout(registerFormLayout);

        verticalSpacer_4 = new QSpacerItem(20, 20, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Fixed);

        verticalLayout_3->addItem(verticalSpacer_4);

        registerButtonLayout = new QHBoxLayout();
        registerButtonLayout->setObjectName("registerButtonLayout");
        registerButton = new QPushButton(registerPage);
        registerButton->setObjectName("registerButton");

        registerButtonLayout->addWidget(registerButton);

        switchToLoginButton = new QPushButton(registerPage);
        switchToLoginButton->setObjectName("switchToLoginButton");

        registerButtonLayout->addWidget(switchToLoginButton);


        verticalLayout_3->addLayout(registerButtonLayout);

        stackedWidget->addWidget(registerPage);

        verticalLayout->addWidget(stackedWidget);


        retranslateUi(LoginDialog);

        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(LoginDialog);
    } // setupUi

    void retranslateUi(QDialog *LoginDialog)
    {
        LoginDialog->setWindowTitle(QCoreApplication::translate("LoginDialog", "\347\224\250\346\210\267\347\231\273\345\275\225", nullptr));
        loginTitleLabel->setText(QCoreApplication::translate("LoginDialog", "\347\224\250\346\210\267\347\231\273\345\275\225", nullptr));
        usernameLabel->setText(QCoreApplication::translate("LoginDialog", "\347\224\250\346\210\267\345\220\215\357\274\232", nullptr));
        usernameLineEdit->setPlaceholderText(QCoreApplication::translate("LoginDialog", "\350\257\267\350\276\223\345\205\245\347\224\250\346\210\267\345\220\215", nullptr));
        passwordLabel->setText(QCoreApplication::translate("LoginDialog", "\345\257\206\347\240\201\357\274\232", nullptr));
        passwordLineEdit->setPlaceholderText(QCoreApplication::translate("LoginDialog", "\350\257\267\350\276\223\345\205\245\345\257\206\347\240\201", nullptr));
        showPasswordLabel->setText(QString());
        showPasswordCheckBox->setText(QCoreApplication::translate("LoginDialog", "\346\230\276\347\244\272\345\257\206\347\240\201", nullptr));
        loginButton->setText(QCoreApplication::translate("LoginDialog", "\347\231\273\345\275\225", nullptr));
        switchToRegisterButton->setStyleSheet(QCoreApplication::translate("LoginDialog", "background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #40c057, stop:1 #2b9348);\n"
"            box-shadow: 0 2px 4px rgba(0, 0, 0, 0.1);", nullptr));
        switchToRegisterButton->setText(QCoreApplication::translate("LoginDialog", "\346\263\250\345\206\214\346\226\260\350\264\246\345\217\267", nullptr));
        registerTitleLabel->setText(QCoreApplication::translate("LoginDialog", "\347\224\250\346\210\267\346\263\250\345\206\214", nullptr));
        newUsernameLabel->setText(QCoreApplication::translate("LoginDialog", "\347\224\250\346\210\267\345\220\215\357\274\232", nullptr));
        newUsernameLineEdit->setPlaceholderText(QCoreApplication::translate("LoginDialog", "\350\257\267\350\276\223\345\205\245\346\226\260\347\224\250\346\210\267\345\220\215", nullptr));
        newPasswordLabel->setText(QCoreApplication::translate("LoginDialog", "\345\257\206\347\240\201\357\274\232", nullptr));
        newPasswordLineEdit->setPlaceholderText(QCoreApplication::translate("LoginDialog", "\350\257\267\350\276\223\345\205\245\345\257\206\347\240\201", nullptr));
        confirmPasswordLabel->setText(QCoreApplication::translate("LoginDialog", "\347\241\256\350\256\244\345\257\206\347\240\201\357\274\232", nullptr));
        confirmPasswordLineEdit->setPlaceholderText(QCoreApplication::translate("LoginDialog", "\350\257\267\345\206\215\346\254\241\350\276\223\345\205\245\345\257\206\347\240\201", nullptr));
        showRegisterPasswordLabel->setText(QString());
        showRegisterPasswordCheckBox->setText(QCoreApplication::translate("LoginDialog", "\346\230\276\347\244\272\345\257\206\347\240\201", nullptr));
        registerButton->setStyleSheet(QCoreApplication::translate("LoginDialog", "background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #40c057, stop:1 #2b9348);\n"
"            box-shadow: 0 2px 4px rgba(0, 0, 0, 0.1);", nullptr));
        registerButton->setText(QCoreApplication::translate("LoginDialog", "\346\263\250\345\206\214", nullptr));
        switchToLoginButton->setText(QCoreApplication::translate("LoginDialog", "\350\277\224\345\233\236\347\231\273\345\275\225", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LoginDialog: public Ui_LoginDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGINDIALOG_H
