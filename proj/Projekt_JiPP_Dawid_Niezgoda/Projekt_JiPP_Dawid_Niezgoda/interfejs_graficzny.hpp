#pragma once
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QLabel>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QListWidget>
#include <QtCore/QTimer>

#include "menadzer_wydarzen.hpp"
#include "analizator_kalendarza.hpp"

class InterfejsGraficzny : public QMainWindow {
private:
    MenadzerWydarzen& menadzer;
    AnalizatorKalendarza analizator;

    int kalendarz_miesiac;
    int kalendarz_rok;

    QListWidget* lista_wydarzen;
    QTableWidget* tabela_kalendarza;
    QLabel* etykieta_miesiaca;
    QLabel* etykieta_odliczania;

    QTimer* timer_odliczania;

    void inicjalizuj_ui();
    void aplikuj_styl();
    void odswiez_dane();
    void aktualizuj_licznik();

    void rysuj_lewy_panel(QHBoxLayout* glowny_layout);
    void rysuj_srodkowy_panel(QHBoxLayout* glowny_layout);
    void rysuj_prawy_panel(QHBoxLayout* glowny_layout);

    void otworz_okno_rozliczen();
    void otworz_okno_dodawania();

public:
    explicit InterfejsGraficzny(MenadzerWydarzen& menadzer_ref, QWidget* parent = nullptr);
};