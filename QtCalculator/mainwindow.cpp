#include "mainwindow.h"
#include <QFont>
#include <QMessageBox>
#include <stdexcept>
#include "Calculator.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("简易计算器");
    resize(320, 450);
    setFixedSize(320, 450);

    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setSpacing(8);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    edit_display = new QLineEdit(this);
    edit_display->setObjectName("edit_display");
    edit_display->setAlignment(Qt::AlignRight);
    edit_display->setReadOnly(true);
    edit_display->setFont(QFont("Consolas", 20));
    edit_display->setMinimumHeight(60);
    edit_display->setStyleSheet(
        "QLineEdit {"
        "  background-color: #F0F0F0;"
        "  border: 2px solid #CCCCCC;"
        "  border-radius: 5px;"
        "  padding: 5px 10px;"
        "}"
    );
    mainLayout->addWidget(edit_display);

    QGridLayout *gridLayout = new QGridLayout();
    gridLayout->setSpacing(6);

    gridLayout->addWidget(createButton("C"), 0, 0);
    gridLayout->addWidget(createButton("("), 0, 1);
    gridLayout->addWidget(createButton(")"), 0, 2);
    gridLayout->addWidget(createButton("/"), 0, 3);

    gridLayout->addWidget(createButton("7"), 1, 0);
    gridLayout->addWidget(createButton("8"), 1, 1);
    gridLayout->addWidget(createButton("9"), 1, 2);
    gridLayout->addWidget(createButton("*"), 1, 3);

    gridLayout->addWidget(createButton("4"), 2, 0);
    gridLayout->addWidget(createButton("5"), 2, 1);
    gridLayout->addWidget(createButton("6"), 2, 2);
    gridLayout->addWidget(createButton("-"), 2, 3);

    gridLayout->addWidget(createButton("1"), 3, 0);
    gridLayout->addWidget(createButton("2"), 3, 1);
    gridLayout->addWidget(createButton("3"), 3, 2);
    gridLayout->addWidget(createButton("+"), 3, 3);

    QPushButton *btn_zero = createButton("0");
    gridLayout->addWidget(btn_zero, 4, 0, 1, 2);
    gridLayout->addWidget(createButton("."), 4, 2);
    gridLayout->addWidget(createButton("="), 4, 3);

    mainLayout->addLayout(gridLayout);

    for (int row = 0; row < 5; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            QLayoutItem *item = gridLayout->itemAtPosition(row, col);
            if (item == nullptr)
                continue;
            QPushButton *btn = qobject_cast<QPushButton *>(item->widget());
            if (btn == nullptr)
                continue;
            QString btnText = btn->text();
            if (btnText == "=")
            {
                connect(btn, &QPushButton::clicked,
                        this, &MainWindow::onEqualClicked);
            }
            else
            {
                connect(btn, &QPushButton::clicked,
                        this, &MainWindow::onButtonClick);
            }
        }
    }
}

QPushButton *MainWindow::createButton(const QString &text)
{
    QPushButton *btn = new QPushButton(text, this);
    btn->setMinimumSize(65, 55);
    btn->setFont(QFont("Arial", 16));
    btn->setCursor(Qt::PointingHandCursor);

    if (text == "C")
    {
        btn->setStyleSheet(
            "QPushButton {"
            "  background-color: #E74C3C;"
            "  color: white;"
            "  border: none;"
            "  border-radius: 8px;"
            "  font-weight: bold;"
            "}"
            "QPushButton:hover { background-color: #C0392B; }"
            "QPushButton:pressed { background-color: #A93226; }"
        );
    }
    else if (text == "=")
    {
        btn->setStyleSheet(
            "QPushButton {"
            "  background-color: #3498DB;"
            "  color: white;"
            "  border: none;"
            "  border-radius: 8px;"
            "  font-weight: bold;"
            "}"
            "QPushButton:hover { background-color: #2980B9; }"
            "QPushButton:pressed { background-color: #2471A3; }"
        );
    }
    else if (text == "+" || text == "-" || text == "*" || text == "/" ||
             text == "(" || text == ")")
    {
        btn->setStyleSheet(
            "QPushButton {"
            "  background-color: #F39C12;"
            "  color: white;"
            "  border: none;"
            "  border-radius: 8px;"
            "}"
            "QPushButton:hover { background-color: #E67E22; }"
            "QPushButton:pressed { background-color: #D35400; }"
        );
    }
    else
    {
        btn->setStyleSheet(
            "QPushButton {"
            "  background-color: #ECF0F1;"
            "  color: #2C3E50;"
            "  border: none;"
            "  border-radius: 8px;"
            "}"
            "QPushButton:hover { background-color: #D5DBDB; }"
            "QPushButton:pressed { background-color: #BDC3C7; }"
        );
    }
    return btn;
}

void MainWindow::onButtonClick()
{
    QPushButton *btn = qobject_cast<QPushButton *>(sender());
    if (btn == nullptr)
        return;
    QString btnText = btn->text();
    if (btnText == "C")
    {
        edit_display->clear();
        return;
    }
    edit_display->insert(btnText);
}

void MainWindow::onEqualClicked()
{
    QString qstr_expr = edit_display->text();
    if (qstr_expr.isEmpty())
        return;
    std::string expr = qstr_expr.toStdString();

    try
    {
        std::string postfix = toPostfix(expr);
        double result = calculatePostfix(postfix);
        edit_display->setText(QString::number(result));
    }
    catch (const std::exception &e)
    {
        QString err = QString::fromStdString(e.what());
        QMessageBox::warning(this, "计算错误", err);
    }
}