#include "laboratoire.h"

Laboratoire::Laboratoire() {
    id_laboratoire = 0;
    id_responsable = 0;
    nombre_specialites = 0;
    nombre_chercheurs = 0;
}

Laboratoire::Laboratoire(int id, QString nom, QString domaine, int id_resp,
                         int nb_spec, int nb_cherch, QDate date, QString email) {
    this->id_laboratoire = id;
    this->nom = nom;
    this->domaine = domaine;
    this->id_responsable = id_resp;
    this->nombre_specialites = nb_spec;
    this->nombre_chercheurs = nb_cherch;
    this->date_creation = date;
    this->email = email;
}

int Laboratoire::getNextId() {
    QSqlQuery q;
    q.exec("SELECT NVL(MAX(ID_LABORATOIRE), 0) + 1 FROM YASSINE.LABORATOIRE");
    if(q.next()) return q.value(0).toInt();
    return 1;
}

bool Laboratoire::ajouter() {
    QSqlQuery q;
    q.prepare("INSERT INTO YASSINE.LABORATOIRE (ID_LABORATOIRE, NOM, DOMAINE, ID_RESPONSABLE, "
              "NOMBRE_SPECIALITES, NOMBRE_CHERCHEURS, DATE_CREATION, EMAIL) "
              "VALUES (:id, :nom, :domaine, :id_resp, :nb_spec, :nb_cherch, TO_DATE(:date,'DD/MM/YYYY'), :email)");
    q.bindValue(":id", id_laboratoire);
    q.bindValue(":nom", nom);
    q.bindValue(":domaine", domaine);
    q.bindValue(":id_resp", id_responsable);
    q.bindValue(":nb_spec", nombre_specialites);
    q.bindValue(":nb_cherch", nombre_chercheurs);
    q.bindValue(":date", date_creation.toString("dd/MM/yyyy"));
    q.bindValue(":email", email);

    if(!q.exec()) {
        qDebug() << "Erreur ajout:" << q.lastError().text();
        return false;
    }
    return true;
}

bool Laboratoire::modifier() {
    QSqlQuery q;
    q.prepare("UPDATE YASSINE.LABORATOIRE SET NOM=:nom, DOMAINE=:domaine, ID_RESPONSABLE=:id_resp, "
              "NOMBRE_SPECIALITES=:nb_spec, NOMBRE_CHERCHEURS=:nb_cherch, "
              "DATE_CREATION=TO_DATE(:date,'DD/MM/YYYY'), EMAIL=:email "
              "WHERE ID_LABORATOIRE=:id");
    q.bindValue(":nom", nom);
    q.bindValue(":domaine", domaine);
    q.bindValue(":id_resp", id_responsable);
    q.bindValue(":nb_spec", nombre_specialites);
    q.bindValue(":nb_cherch", nombre_chercheurs);
    q.bindValue(":date", date_creation.toString("dd/MM/yyyy"));
    q.bindValue(":email", email);
    q.bindValue(":id", id_laboratoire);

    if(!q.exec()) {
        qDebug() << "Erreur modification:" << q.lastError().text();
        return false;
    }
    return true;
}

bool Laboratoire::supprimer(int id) {
    QSqlQuery q;
    q.prepare("DELETE FROM YASSINE.LABORATOIRE WHERE ID_LABORATOIRE=:id");
    q.bindValue(":id", id);
    if(!q.exec()) {
        qDebug() << "Erreur suppression:" << q.lastError().text();
        return false;
    }
    return true;
}

QSqlQueryModel* Laboratoire::afficher() {
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT ID_LABORATOIRE, NOM, DOMAINE, ID_RESPONSABLE, "
                    "NOMBRE_SPECIALITES, NOMBRE_CHERCHEURS, "
                    "TO_CHAR(DATE_CREATION,'DD/MM/YYYY') AS DATE_CREATION, EMAIL "
                    "FROM YASSINE.LABORATOIRE ORDER BY ID_LABORATOIRE");
    model->setHeaderData(0, Qt::Horizontal, "ID ");
    model->setHeaderData(1, Qt::Horizontal, "Nom");
    model->setHeaderData(2, Qt::Horizontal, "Domaine");
    model->setHeaderData(3, Qt::Horizontal, "ID Responsable");
    model->setHeaderData(4, Qt::Horizontal, "Nb Spécialités");
    model->setHeaderData(5, Qt::Horizontal, "Nb Chercheurs");
    model->setHeaderData(6, Qt::Horizontal, "Date Création");
    model->setHeaderData(7, Qt::Horizontal, "Email");
    return model;
}

bool Laboratoire::validerNom(const QString& nom) {
    if(nom.trimmed().length() < 3) return false;
    for(QChar c : nom) {
        if(!c.isLetter() && c != ' ') return false;
    }
    return true;
}

bool Laboratoire::validerEmail(const QString& email) {
    return email.contains('@') && email.contains('.');
}

bool Laboratoire::validerDate(const QDate& date) {
    QDate minDate(2026, 1, 1);
    return date >= minDate;
}

bool Laboratoire::validerNombreSpecialites(int nb) {
    return nb >= 3;
}

bool Laboratoire::validerNombreChercheurs(int nb) {
    return nb >= 5;
}

bool Laboratoire::validerIdResponsable(int id) {
    QSqlQuery q;
    q.prepare("SELECT COUNT(*) FROM YASSINE.EMPLOYES WHERE ID_EMPLOYE = :id");
    q.bindValue(":id", id);
    q.exec();
    if(q.next()) return q.value(0).toInt() > 0;
    return false;
}
