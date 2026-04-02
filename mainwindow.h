#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include <QSqlQueryModel>
#include <QModelIndex>
#include "laboratoire.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButton_ajouterLAB_clicked();
    void on_pushButton_modifierLAB_clicked();
    void on_pushButton_supprimerLAB_clicked();
    void on_tableView_lab_clicked(const QModelIndex &index);

private:
    Ui::MainWindow *ui;
    int selectedId;

    void rafraichirTableau();
    void viderChamps();
    bool validerSaisie();
    void afficherErreur(const QString& message);
};

#endif // MAINWINDOW_H
