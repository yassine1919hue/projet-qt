#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), selectedId(-1)
{
    ui->setupUi(this);
    // Date min = 01/01/2026
    ui->dateEdit_creation->setMinimumDate(QDate(2026, 1, 1));
    ui->dateEdit_creation->setDate(QDate(2026, 1, 1));
    ui->dateEdit_creation->setDisplayFormat("dd/MM/yyyy");


    // Validation en temps réel : ID responsable (chiffres seulement)
    connect(ui->lineEdit_IDR, &QLineEdit::textChanged, [=](const QString& text) {
        QString filtered;
        for(QChar c : text) {
            if(c.isDigit()) filtered += c;
        }
        if(filtered != text) ui->lineEdit_IDR->setText(filtered);
    });

    // Validation en temps réel : Nb spécialités (chiffres seulement)
    connect(ui->lineEdit_nbrS, &QLineEdit::textChanged, [=](const QString& text) {
        QString filtered;
        for(QChar c : text) {
            if(c.isDigit()) filtered += c;
        }
        if(filtered != text) ui->lineEdit_nbrS->setText(filtered);
    });

    // Validation en temps réel : Nb chercheurs (chiffres seulement)
    connect(ui->lineEdit_NBRCH, &QLineEdit::textChanged, [=](const QString& text) {
        QString filtered;
        for(QChar c : text) {
            if(c.isDigit()) filtered += c;
        }
        if(filtered != text) ui->lineEdit_NBRCH->setText(filtered);
    });

    rafraichirTableau();
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::rafraichirTableau() {
    Laboratoire lab;
    QSqlQueryModel* model = lab.afficher();
    ui->tableView_lab->setModel(model);
    ui->tableView_lab->resizeColumnsToContents();
    ui->tableView_lab->horizontalHeader()->setStretchLastSection(true);
    ui->tableView_lab->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView_lab->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

void MainWindow::viderChamps() {
    ui->nomlabo->clear();
    ui->comboBoxDomaine->setCurrentIndex(0);
    ui->lineEdit_IDR->clear();
    ui->lineEdit_nbrS->clear();
    ui->lineEdit_NBRCH->clear();
    ui->dateEdit_creation->setDate(QDate(2026, 1, 1));
    ui->lineEdit_email->clear();
    selectedId = -1;
}

bool MainWindow::validerSaisie() {
    // Nom
    QString nom = ui->nomlabo->text().trimmed();
    if(!Laboratoire::validerNom(nom)) {
        afficherErreur("Nom invalide : minimum 3 lettres, lettres et espaces uniquement.");
        ui->nomlabo->setFocus();
        return false;
    }

    // Email
    QString email = ui->lineEdit_email->text().trimmed();
    if(!Laboratoire::validerEmail(email)) {
        afficherErreur("Email invalide : doit contenir '@' et '.'");
        ui->lineEdit_email->setFocus();
        return false;
    }

    // ID Responsable
    QString idrStr = ui->lineEdit_IDR->text().trimmed();
    if(idrStr.isEmpty()) {
        afficherErreur("L'ID Responsable est obligatoire.");
        ui->lineEdit_IDR->setFocus();
        return false;
    }
    int idr = idrStr.toInt();
    if(!Laboratoire::validerIdResponsable(idr)) {
        afficherErreur("ID Responsable invalide : cet ID n'existe pas dans la table Employés.");
        ui->lineEdit_IDR->setFocus();
        return false;
    }

    // Date
    QDate date = ui->dateEdit_creation->date();
    if(!Laboratoire::validerDate(date)) {
        afficherErreur("Date invalide : la date doit être à partir du 01/01/2026.");
        ui->dateEdit_creation->setFocus();
        return false;
    }

    // Nombre spécialités
    QString nbsStr = ui->lineEdit_nbrS->text().trimmed();
    if(nbsStr.isEmpty()) {
        afficherErreur("Le nombre de spécialités est obligatoire.");
        return false;
    }
    int nbs = nbsStr.toInt();
    if(!Laboratoire::validerNombreSpecialites(nbs)) {
        afficherErreur("Nombre de spécialités invalide : minimum 3.");
        ui->lineEdit_nbrS->setFocus();
        return false;
    }

    // Nombre chercheurs
    QString nbcStr = ui->lineEdit_NBRCH->text().trimmed();
    if(nbcStr.isEmpty()) {
        afficherErreur("Le nombre de chercheurs est obligatoire.");
        return false;
    }
    int nbc = nbcStr.toInt();
    if(!Laboratoire::validerNombreChercheurs(nbc)) {
        afficherErreur("Nombre de chercheurs invalide : minimum 5.");
        ui->lineEdit_NBRCH->setFocus();
        return false;
    }

    return true;
}

void MainWindow::afficherErreur(const QString& message) {
    QMessageBox::warning(this, "Erreur de saisie", message);
}

void MainWindow::on_pushButton_ajouterLAB_clicked() {
    if(!validerSaisie()) return;

    int nextId = Laboratoire::getNextId();

    Laboratoire lab(
        nextId,
        ui->nomlabo->text().trimmed(),
        ui->comboBoxDomaine->currentText(),
        ui->lineEdit_IDR->text().toInt(),
        ui->lineEdit_nbrS->text().toInt(),
        ui->lineEdit_NBRCH->text().toInt(),
        ui->dateEdit_creation->date(),
        ui->lineEdit_email->text().trimmed()
        );

    if(lab.ajouter()) {
        QMessageBox::information(this, "Succès", "Laboratoire ajouté avec succès !");
        viderChamps();
        rafraichirTableau();
    } else {
        afficherErreur("Erreur lors de l'ajout. Vérifiez vos données.");
    }
}

void MainWindow::on_pushButton_modifierLAB_clicked() {
    if(selectedId == -1) {
        afficherErreur("Veuillez sélectionner un laboratoire à modifier.");
        return;
    }
    if(!validerSaisie()) return;

    Laboratoire lab(
        selectedId,
        ui->nomlabo->text().trimmed(),
        ui->comboBoxDomaine->currentText(),
        ui->lineEdit_IDR->text().toInt(),
        ui->lineEdit_nbrS->text().toInt(),
        ui->lineEdit_NBRCH->text().toInt(),
        ui->dateEdit_creation->date(),
        ui->lineEdit_email->text().trimmed()
        );

    if(lab.modifier()) {
        QMessageBox::information(this, "Succès", "Laboratoire modifié avec succès !");
        viderChamps();
        rafraichirTableau();
    } else {
        afficherErreur("Erreur lors de la modification.");
    }
}

void MainWindow::on_pushButton_supprimerLAB_clicked() {
    if(selectedId == -1) {
        afficherErreur("Veuillez sélectionner un laboratoire à supprimer.");
        return;
    }

    QMessageBox::StandardButton rep = QMessageBox::question(
        this, "Confirmation",
        QString("Voulez-vous vraiment supprimer le laboratoire ID %1 ?").arg(selectedId),
        QMessageBox::Yes | QMessageBox::No
        );

    if(rep == QMessageBox::Yes) {
        Laboratoire lab;
        if(lab.supprimer(selectedId)) {
            QMessageBox::information(this, "Succès", "Laboratoire supprimé avec succès !");
            viderChamps();
            rafraichirTableau();
        } else {
            afficherErreur("Erreur lors de la suppression.");
        }
    }
}

void MainWindow::on_tableView_lab_clicked(const QModelIndex &index) {
    QSqlQueryModel* model = qobject_cast<QSqlQueryModel*>(ui->tableView_lab->model());
    if(!model) return;

    int row = index.row();

    selectedId = model->data(model->index(row, 0)).toInt();
    QString nom = model->data(model->index(row, 1)).toString();
    QString domaine = model->data(model->index(row, 2)).toString();
    int idResp = model->data(model->index(row, 3)).toInt();
    int nbSpec = model->data(model->index(row, 4)).toInt();
    int nbCherch = model->data(model->index(row, 5)).toInt();
    QString dateStr = model->data(model->index(row, 6)).toString();
    QString email = model->data(model->index(row, 7)).toString();

    ui->nomlabo->setText(nom);

    int idx = ui->comboBoxDomaine->findText(domaine);
    if(idx >= 0) ui->comboBoxDomaine->setCurrentIndex(idx);

    ui->lineEdit_IDR->setText(QString::number(idResp));
    ui->lineEdit_nbrS->setText(QString::number(nbSpec));
    ui->lineEdit_NBRCH->setText(QString::number(nbCherch));
    ui->dateEdit_creation->setDate(QDate::fromString(dateStr, "dd/MM/yyyy"));
    ui->lineEdit_email->setText(email);
}
