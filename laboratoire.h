#ifndef LABORATOIRE_H
#define LABORATOIRE_H

#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QSqlError>
#include <QDebug>
#include <QDate>

class Laboratoire {
private:
    int id_laboratoire;
    QString nom;
    QString domaine;
    int id_responsable;
    int nombre_specialites;
    int nombre_chercheurs;
    QDate date_creation;
    QString email;

public:
    Laboratoire();
    Laboratoire(int id, QString nom, QString domaine, int id_resp,
                int nb_spec, int nb_cherch, QDate date, QString email);

    // Getters
    int getId() const { return id_laboratoire; }
    QString getNom() const { return nom; }
    QString getDomaine() const { return domaine; }
    int getIdResponsable() const { return id_responsable; }
    int getNombreSpecialites() const { return nombre_specialites; }
    int getNombreChercheurs() const { return nombre_chercheurs; }
    QDate getDateCreation() const { return date_creation; }
    QString getEmail() const { return email; }

    // Setters
    void setId(int id) { this->id_laboratoire = id; }
    void setNom(QString n) { this->nom = n; }
    void setDomaine(QString d) { this->domaine = d; }
    void setIdResponsable(int id) { this->id_responsable = id; }
    void setNombreSpecialites(int nb) { this->nombre_specialites = nb; }
    void setNombreChercheurs(int nb) { this->nombre_chercheurs = nb; }
    void setDateCreation(QDate d) { this->date_creation = d; }
    void setEmail(QString e) { this->email = e; }

    // CRUD
    bool ajouter();
    bool modifier();
    bool supprimer(int id);
    QSqlQueryModel* afficher();

    // Validation
    static bool validerNom(const QString& nom);
    static bool validerEmail(const QString& email);
    static bool validerDate(const QDate& date);
    static bool validerNombreSpecialites(int nb);
    static bool validerNombreChercheurs(int nb);
    static bool validerIdResponsable(int id);

    // Next ID
    static int getNextId();
};

#endif // LABORATOIRE_H
