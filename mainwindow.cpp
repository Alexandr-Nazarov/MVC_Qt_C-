#include <QDebug>
#include <QFileDialog>
#include <QMessageBox>
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "mymodel.h"
#include "mydelegate.h"

//-------------------------------------------------------------------
//
MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    model_(new MyModel(parent)),
    menu_(new QMenu(this)),
    saveFile_(new QAction("Сохранить", this)),
    loadFile_(new QAction("Загрузить", this))
{
    ui->setupUi(this);
    this->setMinimumWidth(1500);

    mvc();
    createmenu();
    connections();
    model_->test();
}

//-------------------------------------------------------------------
//
MainWindow::~MainWindow()
{
    delete model_;
    delete ui;
}

//-------------------------------------------------------------------
//
void MainWindow::mvc()
{
    ui->tableView->setModel(model_);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);

    MyDelegate *delegate = new MyDelegate(ui->tableView);
    ui->tableView->setItemDelegate(delegate);
}

//-------------------------------------------------------------------
//
void MainWindow::createmenu()
{
    menu_ = menuBar()->addMenu("Файл");
    menu_->addAction(saveFile_);
    menu_->addAction(loadFile_);
}

//-------------------------------------------------------------------
//
void MainWindow::connections()
{
    connect(saveFile_, SIGNAL(triggered()), this, SLOT(saveToFile()));
    connect(loadFile_, SIGNAL(triggered()), this, SLOT(loadFromFile()));
}

//-------------------------------------------------------------------
//
void MainWindow::saveToFile()
{

    QString fileName = QFileDialog::getSaveFileName();
    if (!fileName.isEmpty())
    {
       // qDebug()<<"file"<<fileName;
        if (!model_->saveToFile(fileName))
            QMessageBox::warning(this, "Ошибка", "Ошибка сохранения", QMessageBox::Ok);
    }
}

//-------------------------------------------------------------------
//
void MainWindow::loadFromFile()
{
    QString fileName = QFileDialog::getOpenFileName();
    {
        //model_->loadFromFile(fileName);
        if (!model_->loadFromFile(fileName))
            QMessageBox::warning(this, "Ошибка", "Ошибка чтения из файла", QMessageBox::Ok);
    }
}

//-------------------------------------------------------------------
//
