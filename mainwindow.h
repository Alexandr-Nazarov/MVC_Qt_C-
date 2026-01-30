#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class MyModel;
namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

private:
    /**
     * @brief Установка MVC
     */
    void mvc();
    /**
     * @brief Меню
     */
    void createmenu();
    /**
     * @brief Сигналы-слоты
     */
    void connections();
private slots:
    /**
    * @brief Сохранить в файл
    */
    void saveToFile();
    /**
     * @brief Загрузить из файла
     */
    void loadFromFile();

private:
    Ui::MainWindow *ui;
    MyModel        *model_;
    QMenu          *menu_;
    QAction        *saveFile_;
    QAction        *loadFile_;
};

#endif // MAINWINDOW_H
