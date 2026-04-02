#ifndef CONNECTION_H
#define CONNECTION_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

class Connection {
public:
    Connection();
    bool createconnect();
};

#endif // CONNECTION_H
