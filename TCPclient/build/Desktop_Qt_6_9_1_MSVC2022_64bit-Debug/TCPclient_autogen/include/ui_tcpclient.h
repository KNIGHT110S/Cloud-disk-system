/********************************************************************************
** Form generated from reading UI file 'tcpclient.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TCPCLIENT_H
#define UI_TCPCLIENT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_TCPclient
{
public:
    QVBoxLayout *verticalLayout;
    QGroupBox *connectionGroupBox;
    QHBoxLayout *connectionLayout;
    QLabel *ipLabel;
    QLineEdit *ipLineEdit;
    QLabel *portLabel;
    QLineEdit *portLineEdit;
    QPushButton *connectButton;
    QPushButton *disconnectButton;
    QPushButton *saveConfigButton;
    QPushButton *loginButton;
    QPushButton *logoutButton;
    QSpacerItem *horizontalSpacer;
    QLabel *statusLabel;
    QGroupBox *messageGroupBox;
    QVBoxLayout *messageLayout;
    QLabel *receiveLabel;
    QTextEdit *receiveTextEdit;
    QHBoxLayout *sendLayout;
    QLabel *sendLabel;
    QLineEdit *sendLineEdit;
    QPushButton *sendButton;
    QGroupBox *optionsGroupBox;
    QHBoxLayout *optionsLayout;
    QPushButton *clearButton;
    QPushButton *sendFileButton;
    QPushButton *saveLogButton;
    QSpacerItem *horizontalSpacer_2;
    QLabel *infoLabel;

    void setupUi(QWidget *TCPclient)
    {
        if (TCPclient->objectName().isEmpty())
            TCPclient->setObjectName("TCPclient");
        TCPclient->resize(900, 700);
        TCPclient->setStyleSheet(QString::fromUtf8("QWidget {\n"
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
"QTextEdit {\n"
"    border: 2px solid #e9ecef;\n"
"    border-radius: 8px;\n"
"    padding: 8px;\n"
"    background-color: white;\n"
"    selection-background-color: #4da"
                        "bf7;\n"
"    font-size: 13px;\n"
"}\n"
"\n"
"QTextEdit:focus {\n"
"    border-color: #4dabf7;\n"
"    background-color: #f8f9fa;\n"
"    box-shadow: 0 0 0 3px rgba(77, 171, 247, 0.15);\n"
"}\n"
"\n"
"QLabel {\n"
"    color: #495057;\n"
"    font-weight: 500;\n"
"    font-size: 13px;\n"
"}\n"
"\n"
"#statusLabel {\n"
"    font-weight: bold;\n"
"    padding: 6px 12px;\n"
"    border-radius: 6px;\n"
"    background-color: #fa5252;\n"
"    color: white;\n"
"    font-size: 13px;\n"
"    box-shadow: 0 2px 4px rgba(0, 0, 0, 0.1);\n"
"}\n"
"\n"
"#statusLabel[connected=\"true\"] {\n"
"    background-color: #40c057;\n"
"}\n"
"\n"
"QTabWidget::pane {\n"
"    border: 1px solid #dee2e6;\n"
"    border-radius: 8px;\n"
"    background-color: white;\n"
"    top: -1px;\n"
"}\n"
"\n"
"QTabBar::tab {\n"
"    background-color: #e9ecef;\n"
"    border: 1px solid #dee2e6;\n"
"    border-bottom: none;\n"
"    border-top-left-radius: 6px;\n"
"    border-top-right-radius: 6px;\n"
"    padding: 8px 16px;\n"
"    margin-right: 2px;\n"
" "
                        "   color: #495057;\n"
"    font-weight: 500;\n"
"}\n"
"\n"
"QTabBar::tab:selected {\n"
"    background-color: white;\n"
"    border-bottom: 1px solid white;\n"
"    color: #4dabf7;\n"
"}\n"
"\n"
"QTabBar::tab:hover:!selected {\n"
"    background-color: #f1f3f5;\n"
"}\n"
"\n"
"QScrollBar:vertical {\n"
"    border: none;\n"
"    background: #f1f3f5;\n"
"    width: 10px;\n"
"    border-radius: 5px;\n"
"    margin: 0;\n"
"}\n"
"\n"
"QScrollBar::handle:vertical {\n"
"    background: #ced4da;\n"
"    border-radius: 5px;\n"
"    min-height: 20px;\n"
"}\n"
"\n"
"QScrollBar::handle:vertical:hover {\n"
"    background: #adb5bd;\n"
"}\n"
"\n"
"QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {\n"
"    height: 0px;\n"
"}"));
        verticalLayout = new QVBoxLayout(TCPclient);
        verticalLayout->setSpacing(15);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(20, 20, 20, 20);
        connectionGroupBox = new QGroupBox(TCPclient);
        connectionGroupBox->setObjectName("connectionGroupBox");
        connectionLayout = new QHBoxLayout(connectionGroupBox);
        connectionLayout->setObjectName("connectionLayout");
        ipLabel = new QLabel(connectionGroupBox);
        ipLabel->setObjectName("ipLabel");

        connectionLayout->addWidget(ipLabel);

        ipLineEdit = new QLineEdit(connectionGroupBox);
        ipLineEdit->setObjectName("ipLineEdit");

        connectionLayout->addWidget(ipLineEdit);

        portLabel = new QLabel(connectionGroupBox);
        portLabel->setObjectName("portLabel");

        connectionLayout->addWidget(portLabel);

        portLineEdit = new QLineEdit(connectionGroupBox);
        portLineEdit->setObjectName("portLineEdit");
        portLineEdit->setMaximumSize(QSize(100, 16777215));

        connectionLayout->addWidget(portLineEdit);

        connectButton = new QPushButton(connectionGroupBox);
        connectButton->setObjectName("connectButton");

        connectionLayout->addWidget(connectButton);

        disconnectButton = new QPushButton(connectionGroupBox);
        disconnectButton->setObjectName("disconnectButton");
        disconnectButton->setEnabled(false);

        connectionLayout->addWidget(disconnectButton);

        saveConfigButton = new QPushButton(connectionGroupBox);
        saveConfigButton->setObjectName("saveConfigButton");

        connectionLayout->addWidget(saveConfigButton);

        loginButton = new QPushButton(connectionGroupBox);
        loginButton->setObjectName("loginButton");

        connectionLayout->addWidget(loginButton);

        logoutButton = new QPushButton(connectionGroupBox);
        logoutButton->setObjectName("logoutButton");
        logoutButton->setEnabled(false);

        connectionLayout->addWidget(logoutButton);

        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        connectionLayout->addItem(horizontalSpacer);

        statusLabel = new QLabel(connectionGroupBox);
        statusLabel->setObjectName("statusLabel");
        statusLabel->setAlignment(Qt::AlignmentFlag::AlignCenter);

        connectionLayout->addWidget(statusLabel);


        verticalLayout->addWidget(connectionGroupBox);

        messageGroupBox = new QGroupBox(TCPclient);
        messageGroupBox->setObjectName("messageGroupBox");
        messageLayout = new QVBoxLayout(messageGroupBox);
        messageLayout->setObjectName("messageLayout");
        receiveLabel = new QLabel(messageGroupBox);
        receiveLabel->setObjectName("receiveLabel");

        messageLayout->addWidget(receiveLabel);

        receiveTextEdit = new QTextEdit(messageGroupBox);
        receiveTextEdit->setObjectName("receiveTextEdit");
        receiveTextEdit->setReadOnly(true);

        messageLayout->addWidget(receiveTextEdit);

        sendLayout = new QHBoxLayout();
        sendLayout->setObjectName("sendLayout");
        sendLabel = new QLabel(messageGroupBox);
        sendLabel->setObjectName("sendLabel");

        sendLayout->addWidget(sendLabel);

        sendLineEdit = new QLineEdit(messageGroupBox);
        sendLineEdit->setObjectName("sendLineEdit");

        sendLayout->addWidget(sendLineEdit);

        sendButton = new QPushButton(messageGroupBox);
        sendButton->setObjectName("sendButton");
        sendButton->setEnabled(false);

        sendLayout->addWidget(sendButton);


        messageLayout->addLayout(sendLayout);


        verticalLayout->addWidget(messageGroupBox);

        optionsGroupBox = new QGroupBox(TCPclient);
        optionsGroupBox->setObjectName("optionsGroupBox");
        optionsLayout = new QHBoxLayout(optionsGroupBox);
        optionsLayout->setObjectName("optionsLayout");
        clearButton = new QPushButton(optionsGroupBox);
        clearButton->setObjectName("clearButton");

        optionsLayout->addWidget(clearButton);

        sendFileButton = new QPushButton(optionsGroupBox);
        sendFileButton->setObjectName("sendFileButton");

        optionsLayout->addWidget(sendFileButton);

        saveLogButton = new QPushButton(optionsGroupBox);
        saveLogButton->setObjectName("saveLogButton");

        optionsLayout->addWidget(saveLogButton);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        optionsLayout->addItem(horizontalSpacer_2);

        infoLabel = new QLabel(optionsGroupBox);
        infoLabel->setObjectName("infoLabel");

        optionsLayout->addWidget(infoLabel);


        verticalLayout->addWidget(optionsGroupBox);


        retranslateUi(TCPclient);

        QMetaObject::connectSlotsByName(TCPclient);
    } // setupUi

    void retranslateUi(QWidget *TCPclient)
    {
        TCPclient->setWindowTitle(QCoreApplication::translate("TCPclient", "TCP\345\256\242\346\210\267\347\253\257 ", nullptr));
        connectionGroupBox->setTitle(QCoreApplication::translate("TCPclient", "\350\277\236\346\216\245\350\256\276\347\275\256", nullptr));
        ipLabel->setStyleSheet(QCoreApplication::translate("TCPclient", "QLabel {\n"
"    font-size: 13px;\n"
"    font-weight: 500;\n"
"    color: #495057;\n"
"    margin-right: 10px;\n"
"}", nullptr));
        ipLabel->setText(QCoreApplication::translate("TCPclient", "\346\234\215\345\212\241\345\231\250IP:", nullptr));
        ipLineEdit->setStyleSheet(QCoreApplication::translate("TCPclient", "QLineEdit {\n"
"    background-color: #ffffff;\n"
"    border: 2px solid #e9ecef;\n"
"    border-radius: 8px;\n"
"    padding: 10px 12px;\n"
"    font-size: 13px;\n"
"    color: #343a40;\n"
"}\n"
"QLineEdit:focus {\n"
"    border-color: #4dabf7;\n"
"    background-color: #f8f9fa;\n"
"    box-shadow: 0 0 0 3px rgba(77, 171, 247, 0.15);\n"
"}\n"
"QLineEdit:hover {\n"
"    border-color: #ced4da;\n"
"}", nullptr));
        ipLineEdit->setPlaceholderText(QCoreApplication::translate("TCPclient", "\350\257\267\350\276\223\345\205\245\346\234\215\345\212\241\345\231\250IP\345\234\260\345\235\200", nullptr));
        portLabel->setStyleSheet(QCoreApplication::translate("TCPclient", "QLabel {\n"
"    font-size: 13px;\n"
"    font-weight: 500;\n"
"    color: #495057;\n"
"    margin-right: 10px;\n"
"}", nullptr));
        portLabel->setText(QCoreApplication::translate("TCPclient", "\347\253\257\345\217\243:", nullptr));
        portLineEdit->setStyleSheet(QCoreApplication::translate("TCPclient", "QLineEdit {\n"
"    background-color: #ffffff;\n"
"    border: 2px solid #e9ecef;\n"
"    border-radius: 8px;\n"
"    padding: 10px 12px;\n"
"    font-size: 13px;\n"
"    color: #343a40;\n"
"}\n"
"QLineEdit:focus {\n"
"    border-color: #4dabf7;\n"
"    background-color: #f8f9fa;\n"
"    box-shadow: 0 0 0 3px rgba(77, 171, 247, 0.15);\n"
"}\n"
"QLineEdit:hover {\n"
"    border-color: #ced4da;\n"
"}", nullptr));
        portLineEdit->setPlaceholderText(QCoreApplication::translate("TCPclient", "8888", nullptr));
        connectButton->setText(QCoreApplication::translate("TCPclient", "\350\277\236\346\216\245", nullptr));
        disconnectButton->setText(QCoreApplication::translate("TCPclient", "\346\226\255\345\274\200", nullptr));
        saveConfigButton->setText(QCoreApplication::translate("TCPclient", "\344\277\235\345\255\230\351\205\215\347\275\256", nullptr));
        loginButton->setText(QCoreApplication::translate("TCPclient", "\347\231\273\345\275\225", nullptr));
        logoutButton->setText(QCoreApplication::translate("TCPclient", "\346\263\250\351\224\200", nullptr));
        statusLabel->setText(QCoreApplication::translate("TCPclient", "\346\234\252\350\277\236\346\216\245", nullptr));
        messageGroupBox->setTitle(QCoreApplication::translate("TCPclient", "\346\266\210\346\201\257\351\200\232\344\277\241", nullptr));
        receiveLabel->setText(QCoreApplication::translate("TCPclient", "\346\216\245\346\224\266\346\266\210\346\201\257:", nullptr));
        receiveTextEdit->setPlaceholderText(QCoreApplication::translate("TCPclient", "\346\216\245\346\224\266\345\210\260\347\232\204\346\266\210\346\201\257\345\260\206\346\230\276\347\244\272\345\234\250\350\277\231\351\207\214...", nullptr));
        sendLabel->setText(QCoreApplication::translate("TCPclient", "\345\217\221\351\200\201\346\266\210\346\201\257:", nullptr));
        sendLineEdit->setStyleSheet(QCoreApplication::translate("TCPclient", "QLineEdit {\n"
"     background-color: #ffffff;\n"
"     border: 2px solid #e0e0e0;\n"
"     border-radius: 6px;\n"
"     padding: 8px 12px;\n"
"     font-size: 14px;\n"
"     font-weight: 500;\n"
"     color: #333333;\n"
" }\n"
" QLineEdit:focus {\n"
"     border-color: #2196F3;\n"
"     background-color: #f0f8ff;\n"
" }\n"
" QLineEdit:hover {\n"
"     border-color: #c0c0c0;\n"
" }", nullptr));
        sendLineEdit->setPlaceholderText(QCoreApplication::translate("TCPclient", "\350\276\223\345\205\245\350\246\201\345\217\221\351\200\201\347\232\204\346\266\210\346\201\257...", nullptr));
        sendButton->setText(QCoreApplication::translate("TCPclient", "\345\217\221\351\200\201", nullptr));
        optionsGroupBox->setTitle(QCoreApplication::translate("TCPclient", "\351\200\211\351\241\271", nullptr));
        clearButton->setText(QCoreApplication::translate("TCPclient", "\346\270\205\347\251\272\346\266\210\346\201\257", nullptr));
        sendFileButton->setText(QCoreApplication::translate("TCPclient", "\345\217\221\351\200\201\346\226\207\344\273\266", nullptr));
        saveLogButton->setText(QCoreApplication::translate("TCPclient", "\344\277\235\345\255\230\346\227\245\345\277\227", nullptr));
        infoLabel->setText(QCoreApplication::translate("TCPclient", "\345\260\261\347\273\252", nullptr));
    } // retranslateUi

};

namespace Ui {
    class TCPclient: public Ui_TCPclient {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TCPCLIENT_H
