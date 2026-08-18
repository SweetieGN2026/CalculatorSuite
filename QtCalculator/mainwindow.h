#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QGridLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <string>


class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() = default;

private:
    QLineEdit *edit_display;

private slots:
    void onButtonClick();
    void onEqualClicked();

private:
    QPushButton *createButton(const QString &text);
};
#endif // MAINWINDOW_H