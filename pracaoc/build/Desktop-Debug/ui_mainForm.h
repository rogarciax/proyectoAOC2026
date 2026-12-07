/********************************************************************************
** Form generated from reading UI file 'mainForm.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINFORM_H
#define UI_MAINFORM_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_QMainForm
{
public:
    QGridLayout *gridLayout_2;
    QScrollArea *paintScrollArea;
    QWidget *scrollAreaWidgetContents;
    QVBoxLayout *verticalLayout;
    QPushButton *pushButtonCargar;
    QPushButton *pushButtonGuardar;
    QPushButton *pushButtonPenColor;
    QPushButton *pushButtonBrushColor;
    QPushButton *pushButtonBorrar;
    QPushButton *pushButtonModoLibre;
    QPushButton *pushButtonLinea;
    QPushButton *pushButtonRectangulo;
    QPushButton *pushButtonCirculo;
    QPushButton *pushButtonRellenar;
    QPushButton *pushButtonCopiar;
    QPushButton *pushButtonCortar;
    QPushButton *pushButtonPegar;
    QPushButton *pushButtonPegarEspecial;
    QGridLayout *gridLayout;
    QLabel *label;
    QFrame *currentPenColor;
    QLabel *label_2;
    QFrame *currentBrushColor;
    QLabel *label_3;
    QLabel *label_4;
    QSlider *zoomHorizontalSlider;
    QSpinBox *penWidthSpinBox;

    void setupUi(QWidget *QMainForm)
    {
        if (QMainForm->objectName().isEmpty())
            QMainForm->setObjectName("QMainForm");
        QMainForm->resize(806, 577);
        gridLayout_2 = new QGridLayout(QMainForm);
        gridLayout_2->setObjectName("gridLayout_2");
        paintScrollArea = new QScrollArea(QMainForm);
        paintScrollArea->setObjectName("paintScrollArea");
        paintScrollArea->setMinimumSize(QSize(660, 500));
        paintScrollArea->setMouseTracking(false);
        paintScrollArea->setAutoFillBackground(false);
        paintScrollArea->setWidgetResizable(true);
        paintScrollArea->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignTop);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName("scrollAreaWidgetContents");
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 658, 498));
        paintScrollArea->setWidget(scrollAreaWidgetContents);

        gridLayout_2->addWidget(paintScrollArea, 0, 0, 1, 1);

        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        pushButtonCargar = new QPushButton(QMainForm);
        pushButtonCargar->setObjectName("pushButtonCargar");

        verticalLayout->addWidget(pushButtonCargar);

        pushButtonGuardar = new QPushButton(QMainForm);
        pushButtonGuardar->setObjectName("pushButtonGuardar");

        verticalLayout->addWidget(pushButtonGuardar);

        pushButtonPenColor = new QPushButton(QMainForm);
        pushButtonPenColor->setObjectName("pushButtonPenColor");

        verticalLayout->addWidget(pushButtonPenColor);

        pushButtonBrushColor = new QPushButton(QMainForm);
        pushButtonBrushColor->setObjectName("pushButtonBrushColor");

        verticalLayout->addWidget(pushButtonBrushColor);

        pushButtonBorrar = new QPushButton(QMainForm);
        pushButtonBorrar->setObjectName("pushButtonBorrar");

        verticalLayout->addWidget(pushButtonBorrar);

        pushButtonModoLibre = new QPushButton(QMainForm);
        pushButtonModoLibre->setObjectName("pushButtonModoLibre");
        pushButtonModoLibre->setCheckable(true);

        verticalLayout->addWidget(pushButtonModoLibre);

        pushButtonLinea = new QPushButton(QMainForm);
        pushButtonLinea->setObjectName("pushButtonLinea");
        pushButtonLinea->setCheckable(true);

        verticalLayout->addWidget(pushButtonLinea);

        pushButtonRectangulo = new QPushButton(QMainForm);
        pushButtonRectangulo->setObjectName("pushButtonRectangulo");
        pushButtonRectangulo->setCheckable(true);

        verticalLayout->addWidget(pushButtonRectangulo);

        pushButtonCirculo = new QPushButton(QMainForm);
        pushButtonCirculo->setObjectName("pushButtonCirculo");
        pushButtonCirculo->setCheckable(true);

        verticalLayout->addWidget(pushButtonCirculo);

        pushButtonRellenar = new QPushButton(QMainForm);
        pushButtonRellenar->setObjectName("pushButtonRellenar");
        pushButtonRellenar->setCheckable(true);

        verticalLayout->addWidget(pushButtonRellenar);

        pushButtonCopiar = new QPushButton(QMainForm);
        pushButtonCopiar->setObjectName("pushButtonCopiar");

        verticalLayout->addWidget(pushButtonCopiar);

        pushButtonCortar = new QPushButton(QMainForm);
        pushButtonCortar->setObjectName("pushButtonCortar");

        verticalLayout->addWidget(pushButtonCortar);

        pushButtonPegar = new QPushButton(QMainForm);
        pushButtonPegar->setObjectName("pushButtonPegar");
        pushButtonPegar->setCheckable(true);

        verticalLayout->addWidget(pushButtonPegar);

        pushButtonPegarEspecial = new QPushButton(QMainForm);
        pushButtonPegarEspecial->setObjectName("pushButtonPegarEspecial");
        pushButtonPegarEspecial->setCheckable(true);

        verticalLayout->addWidget(pushButtonPegarEspecial);


        gridLayout_2->addLayout(verticalLayout, 0, 1, 1, 1);

        gridLayout = new QGridLayout();
        gridLayout->setObjectName("gridLayout");
        label = new QLabel(QMainForm);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 2, 1);

        currentPenColor = new QFrame(QMainForm);
        currentPenColor->setObjectName("currentPenColor");
        currentPenColor->setMinimumSize(QSize(32, 32));
        currentPenColor->setMaximumSize(QSize(32, 32));
        currentPenColor->setFrameShape(QFrame::StyledPanel);
        currentPenColor->setFrameShadow(QFrame::Raised);

        gridLayout->addWidget(currentPenColor, 0, 1, 2, 1);

        label_2 = new QLabel(QMainForm);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 0, 2, 2, 1);

        currentBrushColor = new QFrame(QMainForm);
        currentBrushColor->setObjectName("currentBrushColor");
        currentBrushColor->setMinimumSize(QSize(32, 32));
        currentBrushColor->setMaximumSize(QSize(32, 32));
        currentBrushColor->setFrameShape(QFrame::StyledPanel);
        currentBrushColor->setFrameShadow(QFrame::Raised);

        gridLayout->addWidget(currentBrushColor, 0, 3, 2, 1);

        label_3 = new QLabel(QMainForm);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 0, 4, 1, 1);

        label_4 = new QLabel(QMainForm);
        label_4->setObjectName("label_4");

        gridLayout->addWidget(label_4, 0, 5, 1, 1);

        zoomHorizontalSlider = new QSlider(QMainForm);
        zoomHorizontalSlider->setObjectName("zoomHorizontalSlider");
        zoomHorizontalSlider->setMinimumSize(QSize(111, 21));
        zoomHorizontalSlider->setMinimum(1);
        zoomHorizontalSlider->setMaximum(8);
        zoomHorizontalSlider->setOrientation(Qt::Horizontal);

        gridLayout->addWidget(zoomHorizontalSlider, 1, 4, 1, 1);

        penWidthSpinBox = new QSpinBox(QMainForm);
        penWidthSpinBox->setObjectName("penWidthSpinBox");
        penWidthSpinBox->setMinimum(1);
        penWidthSpinBox->setMaximum(11);
        penWidthSpinBox->setSingleStep(2);

        gridLayout->addWidget(penWidthSpinBox, 1, 5, 1, 1);


        gridLayout_2->addLayout(gridLayout, 1, 0, 1, 1);


        retranslateUi(QMainForm);

        QMetaObject::connectSlotsByName(QMainForm);
    } // setupUi

    void retranslateUi(QWidget *QMainForm)
    {
        QMainForm->setWindowTitle(QCoreApplication::translate("QMainForm", "Painter", nullptr));
        pushButtonCargar->setText(QCoreApplication::translate("QMainForm", "Cargar", nullptr));
        pushButtonGuardar->setText(QCoreApplication::translate("QMainForm", "Guardar", nullptr));
        pushButtonPenColor->setText(QCoreApplication::translate("QMainForm", "Color de L\303\241piz", nullptr));
        pushButtonBrushColor->setText(QCoreApplication::translate("QMainForm", "Color de Relleno", nullptr));
        pushButtonBorrar->setText(QCoreApplication::translate("QMainForm", "Borrar", nullptr));
        pushButtonModoLibre->setText(QCoreApplication::translate("QMainForm", "Modo Libre", nullptr));
        pushButtonLinea->setText(QCoreApplication::translate("QMainForm", "L\303\255nea", nullptr));
        pushButtonRectangulo->setText(QCoreApplication::translate("QMainForm", "Rect\303\241ngulo", nullptr));
        pushButtonCirculo->setText(QCoreApplication::translate("QMainForm", "C\303\255rculo", nullptr));
        pushButtonRellenar->setText(QCoreApplication::translate("QMainForm", "Rellenar", nullptr));
        pushButtonCopiar->setText(QCoreApplication::translate("QMainForm", "Copiar", nullptr));
        pushButtonCortar->setText(QCoreApplication::translate("QMainForm", "Cortar", nullptr));
        pushButtonPegar->setText(QCoreApplication::translate("QMainForm", "Pegar", nullptr));
        pushButtonPegarEspecial->setText(QCoreApplication::translate("QMainForm", "Pegar Especial", nullptr));
        label->setText(QCoreApplication::translate("QMainForm", "Color de L\303\241piz", nullptr));
        label_2->setText(QCoreApplication::translate("QMainForm", "Color de Relleno", nullptr));
        label_3->setText(QCoreApplication::translate("QMainForm", "Zoom", nullptr));
        label_4->setText(QCoreApplication::translate("QMainForm", "Grosor del L\303\241piz", nullptr));
    } // retranslateUi

};

namespace Ui {
    class QMainForm: public Ui_QMainForm {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINFORM_H
