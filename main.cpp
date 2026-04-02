#include "mainwindow.h"
#include "connection.h"
#include <QApplication>
#include <QMessageBox>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    Connection c;
    if(!c.createconnect()) {
        QMessageBox::critical(nullptr, "Erreur de connexion",
                              "Impossible de se connecter à la base de données Oracle.\n"
                              "Vérifiez le DSN ODBC 'Source_projet2A'.");
        return -1;
    }

    MainWindow w;
    w.show();
    return a.exec();
}
