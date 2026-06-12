#pragma once
#include <QtWidgets/QDialog>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QTabWidget>
#include "kalkulator_rozliczen.hpp"

class OknoRozliczen : public QDialog {
    Q_OBJECT
public:
    explicit OknoRozliczen(QWidget* parent = nullptr);

private slots:
    void dodaj_osobe();
    void usun_wybrana_osobe();
    void oblicz_optymalne_przelewy();
    void zresetuj_wszystko();
    void kopiuj_wyniki();

private:
    void inicjalizuj_ui();
    void odswiez_liste_osob();
    void wczytaj_dane_z_pliku();
    void zapisz_stan_do_pliku();

    QLineEdit* pole_imie;
    QLineEdit* pole_kwota;
    QListWidget* lista_osob;
    QListWidget* lista_wynikow;
    QTabWidget* tab_widget;
    QPushButton* btn_kopiuj_wyniki;

    KalkulatorRozliczen kalkulator;
};