/********************************************************************************
** Form generated from reading UI file 'tcpserver.ui'
**
** Created by: Qt User Interface Compiler version 6.9.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TCPSERVER_H
#define UI_TCPSERVER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_TCPserver
{
public:

    void setupUi(QWidget *TCPserver)
    {
        if (TCPserver->objectName().isEmpty())
            TCPserver->setObjectName("TCPserver");
        TCPserver->resize(800, 600);

        retranslateUi(TCPserver);

        QMetaObject::connectSlotsByName(TCPserver);
    } // setupUi

    void retranslateUi(QWidget *TCPserver)
    {
        TCPserver->setWindowTitle(QCoreApplication::translate("TCPserver", "TCPserver", nullptr));
    } // retranslateUi

};

namespace Ui {
    class TCPserver: public Ui_TCPserver {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TCPSERVER_H
