#ifndef MYMODEL_H
#define MYMODEL_H

#include <QObject>
#include <QAbstractTableModel>
#include <QVector>
#include "myrect.h"

class MyModel : public QAbstractTableModel
{
    Q_OBJECT   

public:

    enum Column {
      PEN_COLOR,
      PEN_STYLE,
      PEN_WIDTH,
      X,
      Y,
      WIDTH,
      HEIGHT,
      COLUMN_COUNT
    };

    explicit MyModel(QObject *parent = nullptr);
    /**
     * @brief Количество строк
     * @param parent
     * @return
     */
    int rowCount(const QModelIndex &parent) const;
    /**
     * @brief Количество столбцов
     * @param parent
     * @return
     */
    int columnCount(const QModelIndex &parent) const;
    /**
     * @brief Получение данных из модели
     * @param index
     * @param role
     * @return
     */
    QVariant data(const QModelIndex &index, int role) const;
    /**
     * @brief Подгатавливает пустые строки таблицы
     * @param row
     * @param count
     * @param parent
     * @return
     */
    bool insertRows(int row, int count, const QModelIndex &parent = QModelIndex());
    /**
     * @brief Заголовки
     * @param section
     * @param orientation
     * @param role
     * @return
     */
    QVariant headerData(int section, Qt::Orientation orientation, int role) const;
    /**
     * @brief Установка данных в модели
     * @param index
     * @param value
     * @param role
     * @return
     */
    bool setData(const QModelIndex &index, const QVariant &value, int role);
    /**
     * @brief Настройка флагов для элементов таблицы
     * @param index
     * @return
     */
    Qt::ItemFlags flags(const QModelIndex &index) const;
    /**
     * @brief Сохранить данные в файл
     * @param fileName
     */
    bool saveToFile(const QString &fileName) const;

    bool loadFromFile(const QString &fileName);
     /**
     * @brief test
     */
    void test();

signals:

public slots:
    /**
     * @brief Добавляет данные в модель
     * @param rect
     */
    void slotAddData(const MyRect &rect);

private:

QVector<MyRect>   vectorRect_;    //контейнер прямоугольников
QStringList       headerData_;    //контейнер заголовка таблицы
};

#endif // MYMODEL_H
