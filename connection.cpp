#include "connection.h"

Connection::Connection() {}

bool Connection::createconnect() {
    if(QSqlDatabase::contains(QSqlDatabase::defaultConnection)) {
        QSqlDatabase db = QSqlDatabase::database();
        return db.isOpen();
    }

    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName("Source_Projet2A");
    db.setUserName("yassine");
    db.setPassword("1234");
    return db.open();
}
