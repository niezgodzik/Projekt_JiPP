#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QMap>
#include <QString>
#include "kalkulator_walut.hpp"

class OknoWalut : public QDialog {
    Q_OBJECT
public:
    explicit OknoWalut(QWidget* parent = nullptr);

private slots:
    void przelicz();
    void aktualizuj_kursy(const QMap<QString, double>& kursy);

private:
    void inicjalizuj_ui();
    QLineEdit* pole_kwota;
    QComboBox* combo_kierunek;
    QComboBox* combo_waluta;
    QLabel* etykieta_wynik;
    KalkulatorWalut* kalkulator;

    QMap<QString, double> dostepne_kursy;
};