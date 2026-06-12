#pragma once
#include <QtWidgets/QDialog>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QDateTimeEdit>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QPushButton>
#include "menadzer_wydarzen.hpp"
#include "wydarzenie_wielodniowe.hpp"

class OknoZarzadzania : public QDialog {
    Q_OBJECT
public:
    explicit OknoZarzadzania(MenadzerWydarzen& menadzer_ref, QWidget* parent = nullptr);

private slots:
    void przelacz_tryb_wydarzenia();
    void dodaj_podwydarzenie_ui();
    void usun_podwydarzenie_ui();
    void dodaj_wydarzenie();
    void usun_wydarzenie();
    void edytuj_wydarzenie();
    void kopiuj_wydarzenie();

private:
    MenadzerWydarzen& menadzer;

    QListWidget* lista_wydarzen;
    QLineEdit* pole_nazwa;
    QDateTimeEdit* data_rozpoczecia;

    QStackedWidget* stos_zakonczenia;
    QDateTimeEdit* czas_zakonczenia_jednodniowe;
    QDateTimeEdit* data_zakonczenia_wielodniowe;

    QComboBox* combo_typ_wydarzenia;

    QPushButton* btn_dodaj;
    QPushButton* btn_kopiuj;
    std::string edytowana_nazwa;

    QWidget* panel_podwydarzen;
    QListWidget* lista_podwydarzen;
    QLineEdit* pole_nazwa_podwydarzenia;
    QDateTimeEdit* data_podwydarzenia;

    std::vector<PodWydarzenie> tymczasowe_podwydarzenia;

    void inicjalizuj_ui();
    void odswiez_liste_wydarzen();
    void odswiez_liste_podwydarzen();
};