#include <QPixmap>
#include <QIcon>
#include <QFile>
#include <QMessageBox>
#include <QTextStream>
#include "mymodel.h"

//-------------------------------------------------------------------
//
MyModel::MyModel(QObject *parent) : QAbstractTableModel(parent),
  vectorRect_(0),
  headerData_{"Color", "Style", "Pen Width", "Left", "Top", "Width", "Height"}
{
}

//-------------------------------------------------------------------
//
int MyModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : vectorRect_.size();
}

//-------------------------------------------------------------------
//
int MyModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return COLUMN_COUNT;//headerData_.size();
}

//-------------------------------------------------------------------
//
QVariant MyModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();

    int row = index.row();
    int column = index.column();

    switch (column)
    {
    case PEN_COLOR:
        switch (role)
        {
        case Qt::DecorationRole:
        {
            QPixmap px(32, 32);
           px.fill(vectorRect_.at(row).color());
            return QIcon(px);
        }
        case Qt::DisplayRole:
        {
           return  vectorRect_.at(row).color();
        }
        case Qt::EditRole:
        {
            return  vectorRect_.at(row).color();
        }
        default:
            break;
        }
    case PEN_STYLE:
        switch (role) {
        case Qt::DisplayRole:
        {
            const QStringList styles = {"NoPen", "Solid", "Dash", "Dot", "DashDot"};
           //return static_cast<int>(vectorRect_.at(row).penStyle());
           return styles.at(static_cast<int>(vectorRect_.at(row).penStyle()));
        }
        case Qt::EditRole:
        {
            return static_cast<int>(vectorRect_.at(row).penStyle());
        }
        default:
            break;
        }
    case PEN_WIDTH:
        switch (role) {
        case Qt::DisplayRole:
        {
            return vectorRect_.at(row).penWidth();
        }
        case Qt::EditRole:
        {
            return vectorRect_.at(row).penWidth();
        }
        default:
            break;
        }
    case X:
        switch (role) {
        case Qt::DisplayRole:
        {
           return vectorRect_.at(row).rect().x();
        }
        case Qt::EditRole:
        {
           return vectorRect_.at(row).rect().x();
        }
        default:
            break;
        }
    case Y:
        switch (role) {
        case Qt::DisplayRole:
        {
            return vectorRect_.at(row).rect().y();
        }
        case Qt::EditRole:
        {
             return vectorRect_.at(row).rect().y();
        }
        default:
            break;
        }
    case WIDTH:
        switch (role) {
        case Qt::DisplayRole:
        {
           return vectorRect_.at(row).rect().width();
        }
        case Qt::EditRole:
        {
            return vectorRect_.at(row).rect().width();
        }
        default:
            break;
        }
    case HEIGHT:
        switch (role) {
        case Qt::DisplayRole:
        {
            return vectorRect_.at(row).rect().height();
        }
        case Qt::EditRole:
        {
            return vectorRect_.at(row).rect().height();
        }
        default:
            break;
        }
    default:
        break;
    }
    return QVariant();
}

//-------------------------------------------------------------------
//
bool MyModel::insertRows(int row, int count, const QModelIndex &parent)
{
  Q_UNUSED(parent)
    beginInsertRows(QModelIndex(), row, row + count - 1);
    vectorRect_.insert(row, count, MyRect());
    endInsertRows();
    return true;
}

//-------------------------------------------------------------------
//
QVariant MyModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role == Qt::DisplayRole)
    {
        if (orientation == Qt::Horizontal)
            if (section < headerData_.size())
                return headerData_.at(section);

        if (orientation == Qt::Vertical)
            if (section < vectorRect_.size())
                return QString::number(section);
    }

    return QVariant();
}

//-------------------------------------------------------------------
//
bool MyModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid())
        return false;

    int row = index.row();
    int column = index.column();
    if (role == Qt::EditRole)
    {
        switch (column)
        {
        case PEN_COLOR:
        {
            vectorRect_[row].setColor(value.value<QColor>());
            break;
        }
        case PEN_STYLE:
        {
            vectorRect_[row].setStyle(value.value<Qt::PenStyle>());
            break;
        }
        case PEN_WIDTH:
        {
            vectorRect_[row].setPenWidth(value.value<int>());
            break;
        }
        case X:
        {
            vectorRect_[row].setLeft(value.value<int>());
            break;
        }
        case Y:
        {
            vectorRect_[row].setTop(value.value<int>());
            break;
        }
        case WIDTH:
        {
            vectorRect_[row].setWidth(value.value<int>());
            break;
        }
        case HEIGHT:
        {
            vectorRect_[row].setHeight(value.value<int>());
            break;
        }
        default:
            break;
        emit dataChanged(index, index);
        return true;
        }
    }
   return false;
}

//-------------------------------------------------------------------
//
Qt::ItemFlags MyModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;

    Qt::ItemFlags currentFlags = QAbstractTableModel::flags(index);
    currentFlags |= Qt::ItemIsEditable;
    return  currentFlags;
}

//-------------------------------------------------------------------
//
bool MyModel::saveToFile(const QString &fileName) const
{
    QFile file(fileName);
//    if(!file.open(QIODevice::WriteOnly))
//    {
//        QMessageBox::warning(this, "Ошибка", "Ошибка сохранения", QMessageBox::Ok);
//        return;
//    }
        if(!file.open(QIODevice::WriteOnly))
        {
            return false;
        }

    QTextStream stream(&file);

    for (int row = 0; row < vectorRect_.size(); ++row)
    {
        QStringList list;
        for (int column = 0; column < MyModel::COLUMN_COUNT; ++column)
        {
            QModelIndex index = this->index(row, column);
            if (index.isValid())
                list << this->data(index, Qt::EditRole).toString();
        }
        stream << list.join("\t") << "\n";
    }
    file.close();
    return true;
}

//-------------------------------------------------------------------
//
bool MyModel::loadFromFile(const QString &fileName)
{
    QFile file(fileName);
    if(!file.open(QIODevice::ReadOnly))
    {
        return false;
    }

    QTextStream stream(&file);
    vectorRect_.clear();
    while(!stream.atEnd())
    {
        QStringList item = stream.readLine().split('\t');
        //MyRect(QColor color, Qt::PenStyle style, int penWidth, int x, int y, int width, int height);
        MyRect rect (static_cast<QColor>(item.at(0)), static_cast<Qt::PenStyle>(item.at(1).toInt()), item.at(2).toInt(),
                     item.at(3).toInt(), item.at(4).toInt(), item.at(5).toInt(), item.at(6).toInt());
        slotAddData(rect);
    }
    file.close();
    return true;
}

//-------------------------------------------------------------------
//
void MyModel::test()
{
    slotAddData (MyRect (QColor (Qt::red), Qt::SolidLine, 2, 100, 100, 100, 100));
    slotAddData (MyRect (QColor (Qt::green), Qt::DotLine, 3, 10, 10, 100, 200));

}

//-------------------------------------------------------------------
//
void MyModel::slotAddData(const MyRect &rect)
{
    insertRows(vectorRect_.size(), 1);
    vectorRect_[vectorRect_.size() - 1] = rect;
}
//-------------------------------------------------------------------
//
