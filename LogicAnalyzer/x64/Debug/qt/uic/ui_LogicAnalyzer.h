/********************************************************************************
** Form generated from reading UI file 'LogicAnalyzer.ui'
**
** Created by: Qt User Interface Compiler version 5.14.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGICANALYZER_H
#define UI_LOGICANALYZER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_LogicAnalyzerClass
{
public:
    QPushButton *OpenSerialButton;
    QPushButton *ClearRButton;
    QPushButton *ClearSButton;
    QPushButton *SendButton;
    QComboBox *SerialSelect;
    QComboBox *BpsSelect;
    QLabel *label;
    QLabel *label_2;
    QPlainTextEdit *plainTextEdit_R;
    QTextEdit *textEdit_S;
    QComboBox *EncodingSelect;
    QLabel *label_3;

    void setupUi(QWidget *LogicAnalyzerClass)
    {
        if (LogicAnalyzerClass->objectName().isEmpty())
            LogicAnalyzerClass->setObjectName(QString::fromUtf8("LogicAnalyzerClass"));
        LogicAnalyzerClass->resize(1042, 509);
        OpenSerialButton = new QPushButton(LogicAnalyzerClass);
        OpenSerialButton->setObjectName(QString::fromUtf8("OpenSerialButton"));
        OpenSerialButton->setGeometry(QRect(870, 180, 93, 28));
        ClearRButton = new QPushButton(LogicAnalyzerClass);
        ClearRButton->setObjectName(QString::fromUtf8("ClearRButton"));
        ClearRButton->setGeometry(QRect(870, 220, 93, 28));
        ClearSButton = new QPushButton(LogicAnalyzerClass);
        ClearSButton->setObjectName(QString::fromUtf8("ClearSButton"));
        ClearSButton->setGeometry(QRect(870, 460, 93, 28));
        SendButton = new QPushButton(LogicAnalyzerClass);
        SendButton->setObjectName(QString::fromUtf8("SendButton"));
        SendButton->setGeometry(QRect(870, 420, 93, 28));
        SerialSelect = new QComboBox(LogicAnalyzerClass);
        SerialSelect->setObjectName(QString::fromUtf8("SerialSelect"));
        SerialSelect->setGeometry(QRect(870, 40, 87, 22));
        BpsSelect = new QComboBox(LogicAnalyzerClass);
        BpsSelect->addItem(QString());
        BpsSelect->addItem(QString());
        BpsSelect->setObjectName(QString::fromUtf8("BpsSelect"));
        BpsSelect->setGeometry(QRect(870, 90, 87, 22));
        label = new QLabel(LogicAnalyzerClass);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(870, 20, 68, 15));
        label_2 = new QLabel(LogicAnalyzerClass);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(870, 70, 81, 16));
        plainTextEdit_R = new QPlainTextEdit(LogicAnalyzerClass);
        plainTextEdit_R->setObjectName(QString::fromUtf8("plainTextEdit_R"));
        plainTextEdit_R->setGeometry(QRect(23, 16, 801, 231));
        textEdit_S = new QTextEdit(LogicAnalyzerClass);
        textEdit_S->setObjectName(QString::fromUtf8("textEdit_S"));
        textEdit_S->setGeometry(QRect(20, 280, 801, 211));
        EncodingSelect = new QComboBox(LogicAnalyzerClass);
        EncodingSelect->addItem(QString());
        EncodingSelect->addItem(QString());
        EncodingSelect->addItem(QString());
        EncodingSelect->setObjectName(QString::fromUtf8("EncodingSelect"));
        EncodingSelect->setGeometry(QRect(870, 370, 91, 31));
        label_3 = new QLabel(LogicAnalyzerClass);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(870, 350, 81, 16));

        retranslateUi(LogicAnalyzerClass);

        QMetaObject::connectSlotsByName(LogicAnalyzerClass);
    } // setupUi

    void retranslateUi(QWidget *LogicAnalyzerClass)
    {
        LogicAnalyzerClass->setWindowTitle(QCoreApplication::translate("LogicAnalyzerClass", "\351\200\273\350\276\221\345\210\206\346\236\220\344\273\252-\344\270\262\345\217\243\345\212\251\346\211\213", nullptr));
        OpenSerialButton->setText(QCoreApplication::translate("LogicAnalyzerClass", "\346\211\223\345\274\200\344\270\262\345\217\243", nullptr));
        ClearRButton->setText(QCoreApplication::translate("LogicAnalyzerClass", "\346\270\205\351\231\244\346\216\245\346\224\266", nullptr));
        ClearSButton->setText(QCoreApplication::translate("LogicAnalyzerClass", "\346\270\205\351\231\244\345\217\221\351\200\201", nullptr));
        SendButton->setText(QCoreApplication::translate("LogicAnalyzerClass", "\345\217\221\351\200\201", nullptr));
        BpsSelect->setItemText(0, QCoreApplication::translate("LogicAnalyzerClass", "9600", nullptr));
        BpsSelect->setItemText(1, QCoreApplication::translate("LogicAnalyzerClass", "115200", nullptr));

        label->setText(QCoreApplication::translate("LogicAnalyzerClass", "\344\270\262\345\217\243\351\200\211\346\213\251\357\274\232", nullptr));
        label_2->setText(QCoreApplication::translate("LogicAnalyzerClass", "\346\263\242\347\211\271\347\216\207bps\357\274\232", nullptr));
        EncodingSelect->setItemText(0, QCoreApplication::translate("LogicAnalyzerClass", "ASCII", nullptr));
        EncodingSelect->setItemText(1, QCoreApplication::translate("LogicAnalyzerClass", "HEX", nullptr));
        EncodingSelect->setItemText(2, QCoreApplication::translate("LogicAnalyzerClass", "GBK", nullptr));

        label_3->setText(QCoreApplication::translate("LogicAnalyzerClass", "\345\217\221\351\200\201\346\240\274\345\274\217\357\274\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LogicAnalyzerClass: public Ui_LogicAnalyzerClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGICANALYZER_H
