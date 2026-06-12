#include "interfejs_graficzny.hpp"
#include "okno_rozliczen.hpp"
#include "okno_zarzadzania.hpp"
#include "okno_walut.hpp" 
#include "wydarzenie_wielodniowe.hpp"
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QDialog>
#include <QtGui/QScreen>
#include <QtGui/QGuiApplication>
#include <QtGui/QColor>
#include <QtCore/QPointer>
#include <ctime>
#include <algorithm>

InterfejsGraficzny::InterfejsGraficzny(MenadzerWydarzen& menadzer_ref, QWidget* parent)
    : QMainWindow(parent), menadzer(menadzer_ref) {

    time_t t = time(nullptr);
    tm tm_czas;
    localtime_s(&tm_czas, &t);
    kalendarz_miesiac = tm_czas.tm_mon;
    kalendarz_rok = tm_czas.tm_year + 1900;

    inicjalizuj_ui();
    aplikuj_styl();
    odswiez_dane();

    timer_odliczania = new QTimer(this);
    connect(timer_odliczania, &QTimer::timeout, this, &InterfejsGraficzny::aktualizuj_licznik);
    timer_odliczania->start(1000);
    aktualizuj_licznik();
}

void InterfejsGraficzny::aktualizuj_licznik() {
    auto teraz = std::chrono::system_clock::now();
    auto wydarzenia = menadzer.pobierz_najblizsze();

    bool znaleziono_cel = false;
    std::chrono::system_clock::time_point najblizszy_czas = std::chrono::system_clock::time_point::max();
    std::string najblizsza_nazwa = "";

    for (const auto& w : wydarzenia) {
        std::string nazwa_celu;
        std::chrono::system_clock::time_point czas_celu;

        if (w->pobierz_nastepny_cel(teraz, nazwa_celu, czas_celu)) {
            if (czas_celu < najblizszy_czas) {
                najblizszy_czas = czas_celu;
                najblizsza_nazwa = nazwa_celu;
                znaleziono_cel = true;
            }
        }
    }

    if (znaleziono_cel) {
        QString prefix = "Pozosta\u0142o: ";
        if (najblizsza_nazwa.length() >= 3) {
            if (najblizsza_nazwa.substr(0, 3) == "[S]") {
                prefix = "Zacznie si\u0119 za: ";
                najblizsza_nazwa = najblizsza_nazwa.substr(3);
            }
            else if (najblizsza_nazwa.substr(0, 3) == "[K]") {
                prefix = "Koniec za: ";
                najblizsza_nazwa = najblizsza_nazwa.substr(3);
            }
        }

        auto roznica = std::chrono::duration_cast<std::chrono::seconds>(najblizszy_czas - teraz).count();
        int dni = roznica / (24 * 3600);
        roznica = roznica % (24 * 3600);
        int godziny = roznica / 3600;
        roznica %= 3600;
        int minuty = roznica / 60;
        int sekundy = roznica % 60;

        QString emotka_klepsydra = QString::fromUtf8("\xE2\x8F\xB3");

        QString tekst = QString("%1 %2\n%3%4 dni, %5 godz, %6 min, %7 sek")
            .arg(emotka_klepsydra)
            .arg(QString::fromStdString(najblizsza_nazwa))
            .arg(prefix)
            .arg(dni)
            .arg(godziny, 2, 10, QChar('0'))
            .arg(minuty, 2, 10, QChar('0'))
            .arg(sekundy, 2, 10, QChar('0'));

        etykieta_odliczania->setText(tekst);
    }
    else {
        etykieta_odliczania->setText("Brak nadchodz\u0105cych wydarze\u0144, mo\u017cna odpoczywa\u0107!");
    }
}

void InterfejsGraficzny::aplikuj_styl() {
    this->setStyleSheet(R"(
        QWidget#CentralWidget { background-color: #11111B; }
        QFrame#Card { background-color: #1E1E2E; border-radius: 20px; }
        QLabel { color: #CDD6F4; font-family: 'Segoe UI', Arial, sans-serif; }
        QLabel#Tytul { color: #CBA6F7; font-size: 24px; font-weight: bold; }
        QLabel#SubTytul { color: #A6ADC8; font-size: 16px; font-weight: bold; }
        QLabel#EtykietaOdliczania { background-color: #313244; color: #F9E2AF; font-size: 18px; font-weight: bold; border-radius: 12px; padding: 15px; }
        
        QPushButton { background-color: #CBA6F7; color: #11111B; border-radius: 12px; font-size: 15px; font-weight: bold; padding: 12px; }
        QPushButton:hover { background-color: #B4BEFE; }
        QPushButton:pressed { background-color: #89B4FA; }
        
        QPushButton#BtnNav { background-color: #313244; color: #CDD6F4; border-radius: 8px; font-size: 18px; font-weight: bold; }
        QPushButton#BtnNav:hover { background-color: #45475A; }
        
        QListWidget { background-color: #181825; border: none; border-radius: 12px; padding: 10px; font-size: 15px; font-weight: bold; outline: 0; color: #CDD6F4;}
        QListWidget:focus { outline: 0; border: none; }
        QListWidget::item { padding: 8px; border-radius: 8px; margin-bottom: 5px; background-color: #313244; border: none; }
        QListWidget::item:hover { background-color: #45475A; }
        QListWidget::item:selected { background-color: #585B70; border: none; outline: 0; }
        QListWidget::item:focus { outline: 0; border: none; }
        
        QTableWidget { background-color: transparent; border: none; color: #CDD6F4; gridline-color: transparent; font-size: 15px; font-weight: bold; outline: 0; }
        QTableWidget::item { border-radius: 10px; margin: 2px; }
        QHeaderView::section { background-color: transparent; color: #A6ADC8; font-weight: bold; border: none; font-size: 15px; }
    )");
}

void InterfejsGraficzny::inicjalizuj_ui() {
    this->setWindowTitle("Pomocnik Wydarzeniowy by niezgodzik");
    this->resize(1300, 750);

    QScreen* ekran = QGuiApplication::primaryScreen();
    if (ekran) {
        QRect wymiary_ekranu = ekran->geometry();
        int srodek_x = (wymiary_ekranu.width() - this->width()) / 2;
        int srodek_y = (wymiary_ekranu.height() - this->height()) / 2;
        this->move(srodek_x, srodek_y);
    }

    QWidget* centralny_widget = new QWidget(this);
    centralny_widget->setObjectName("CentralWidget");

    QHBoxLayout* glowny_layout = new QHBoxLayout(centralny_widget);
    glowny_layout->setContentsMargins(30, 30, 30, 30);
    glowny_layout->setSpacing(25);

    rysuj_lewy_panel(glowny_layout);
    rysuj_srodkowy_panel(glowny_layout);
    rysuj_prawy_panel(glowny_layout);

    this->setCentralWidget(centralny_widget);
}

void InterfejsGraficzny::rysuj_lewy_panel(QHBoxLayout* glowny_layout) {
    QFrame* karta_lewa = new QFrame();
    karta_lewa->setObjectName("Card");
    QVBoxLayout* layout = new QVBoxLayout(karta_lewa);
    layout->setContentsMargins(25, 40, 25, 40);
    layout->setSpacing(20);

    QLabel* tytul = new QLabel("Pomocnik\nWydarzeniowy");
    tytul->setObjectName("Tytul");
    tytul->setAlignment(Qt::AlignCenter);
    layout->addWidget(tytul);
    layout->addSpacing(40);

    QPushButton* btn_rozliczenia = new QPushButton("Pomocnik Rozliczania");
    connect(btn_rozliczenia, &QPushButton::clicked, this, [this]() { otworz_okno_rozliczen(); });
    layout->addWidget(btn_rozliczenia);

    QPushButton* btn_zarzadzaj = new QPushButton("Zarz\u0105dzaj Wydarzeniami");
    connect(btn_zarzadzaj, &QPushButton::clicked, this, [this]() { otworz_okno_dodawania(); });
    layout->addWidget(btn_zarzadzaj);

    QPushButton* btn_waluty = new QPushButton("Kalkulator Walut");
    connect(btn_waluty, &QPushButton::clicked, this, [this]() {
        OknoWalut okno(this);
        okno.exec();
        });
    layout->addWidget(btn_waluty);

    layout->addStretch();
    glowny_layout->addWidget(karta_lewa, 1);
}

void InterfejsGraficzny::rysuj_srodkowy_panel(QHBoxLayout* glowny_layout) {
    QFrame* karta_srodek = new QFrame();
    karta_srodek->setObjectName("Card");
    QVBoxLayout* layout = new QVBoxLayout(karta_srodek);
    layout->setContentsMargins(25, 30, 25, 30);
    layout->setSpacing(20);

    QLabel* tytul = new QLabel("Najbli\u017csze Wydarzenia");
    tytul->setObjectName("SubTytul");
    tytul->setAlignment(Qt::AlignCenter);
    layout->addWidget(tytul);

    lista_wydarzen = new QListWidget();
    layout->addWidget(lista_wydarzen);

    QFrame* ramka_legendy = new QFrame();
    ramka_legendy->setStyleSheet("background-color: #181825; border-radius: 12px; padding: 10px;");
    QVBoxLayout* lay_legenda = new QVBoxLayout(ramka_legendy);
    lay_legenda->setContentsMargins(15, 10, 15, 10);
    lay_legenda->setSpacing(8);

    QLabel* l1 = new QLabel("<span style='color: #A6E3A1;'>\xE2\x97\x8F</span> Nic innego nie zaplanowano na ten dzie\u0144");
    QLabel* l2 = new QLabel("<span style='color: #FAB387;'>\xE2\x97\x8F</span> W tym dniu s\u0105 te\u017c inne wydarzenia (inna godzina)");
    QLabel* l3 = new QLabel("<span style='color: #F38BA8;'>\xE2\x97\x8F</span> Uwaga: Wydarzenia nak\u0142adaj\u0105 si\u0119 na siebie!");

    QString styl_etykiet = "font-size: 13px; color: #A6ADC8; border: none; background: transparent; font-weight: bold;";
    l1->setStyleSheet(styl_etykiet);
    l2->setStyleSheet(styl_etykiet);
    l3->setStyleSheet(styl_etykiet);

    lay_legenda->addWidget(l1);
    lay_legenda->addWidget(l2);
    lay_legenda->addWidget(l3);

    layout->addWidget(ramka_legendy);

    glowny_layout->addWidget(karta_srodek, 2);
}

void InterfejsGraficzny::rysuj_prawy_panel(QHBoxLayout* glowny_layout) {
    QFrame* karta_prawa = new QFrame();
    karta_prawa->setObjectName("Card");
    QVBoxLayout* layout = new QVBoxLayout(karta_prawa);
    layout->setContentsMargins(30, 30, 30, 30);
    layout->setSpacing(20);

    QHBoxLayout* kalendarz_nawigacja = new QHBoxLayout();
    QPushButton* btn_lewo = new QPushButton("<");
    btn_lewo->setObjectName("BtnNav");
    btn_lewo->setFixedSize(40, 40);

    QPushButton* btn_prawo = new QPushButton(">");
    btn_prawo->setObjectName("BtnNav");
    btn_prawo->setFixedSize(40, 40);

    etykieta_miesiaca = new QLabel("Miesi\u0105c Rok");
    etykieta_miesiaca->setObjectName("SubTytul");
    etykieta_miesiaca->setAlignment(Qt::AlignCenter);

    connect(btn_lewo, &QPushButton::clicked, this, [this]() {
        kalendarz_miesiac--; if (kalendarz_miesiac < 0) { kalendarz_miesiac = 11; kalendarz_rok--; }
        odswiez_dane();
        });
    connect(btn_prawo, &QPushButton::clicked, this, [this]() {
        kalendarz_miesiac++; if (kalendarz_miesiac > 11) { kalendarz_miesiac = 0; kalendarz_rok++; }
        odswiez_dane();
        });

    kalendarz_nawigacja->addWidget(btn_lewo);
    kalendarz_nawigacja->addWidget(etykieta_miesiaca);
    kalendarz_nawigacja->addWidget(btn_prawo);
    layout->addLayout(kalendarz_nawigacja);

    tabela_kalendarza = new QTableWidget(6, 7);
    tabela_kalendarza->setHorizontalHeaderLabels({ "Po", "Wt", "\u015Ar", "Cz", "Pt", "So", "Ni" });
    tabela_kalendarza->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabela_kalendarza->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabela_kalendarza->verticalHeader()->setVisible(false);
    tabela_kalendarza->setSelectionMode(QAbstractItemView::NoSelection);
    tabela_kalendarza->setFocusPolicy(Qt::NoFocus);
    tabela_kalendarza->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(tabela_kalendarza, 2);

    connect(tabela_kalendarza, &QTableWidget::cellClicked, this, [this](int row, int col) {
        QTableWidgetItem* komorka = tabela_kalendarza->item(row, col);
        if (!komorka || komorka->text().isEmpty()) return;

        int dzien = komorka->text().toInt();
        tm czas_dnia = {};
        czas_dnia.tm_year = kalendarz_rok - 1900;
        czas_dnia.tm_mon = kalendarz_miesiac;
        czas_dnia.tm_mday = dzien;
        czas_dnia.tm_hour = 12;
        czas_dnia.tm_isdst = -1;

        tm czas_dnia_start = czas_dnia; czas_dnia_start.tm_hour = 0; czas_dnia_start.tm_min = 0; czas_dnia_start.tm_sec = 0;
        czas_dnia_start.tm_isdst = -1;
        tm czas_dnia_koniec = czas_dnia; czas_dnia_koniec.tm_hour = 23; czas_dnia_koniec.tm_min = 59; czas_dnia_koniec.tm_sec = 59;
        czas_dnia_koniec.tm_isdst = -1;
        auto start_kratki = std::chrono::system_clock::from_time_t(mktime(&czas_dnia_start));
        auto koniec_kratki = std::chrono::system_clock::from_time_t(mktime(&czas_dnia_koniec));

        auto wydarzenia = menadzer.pobierz_najblizsze();
        QString pinezka = QString::fromUtf8("\xF0\x9F\x93\x8C");

        static QPointer<QDialog> aktywny_dialog;
        if (aktywny_dialog) {
            aktywny_dialog->close();
        }

        QDialog* dialog = new QDialog(this);
        aktywny_dialog = dialog;
        dialog->setAttribute(Qt::WA_DeleteOnClose);

        dialog->setWindowTitle(QString("Wydarzenia - %1.%2.%3").arg(dzien, 2, 10, QChar('0')).arg(kalendarz_miesiac + 1, 2, 10, QChar('0')).arg(kalendarz_rok));
        dialog->setMinimumWidth(380);

        dialog->setStyleSheet(R"(
            QDialog { background-color: #1E1E2E; }
            QLabel { color: #CDD6F4; font-family: 'Segoe UI', Arial, sans-serif; font-size: 16px; font-weight: bold; }
            QPushButton { background-color: #CBA6F7; color: #11111B; border-radius: 8px; font-size: 14px; font-weight: bold; padding: 8px; }
            QPushButton:hover { background-color: #B4BEFE; }
            QListWidget { background-color: #181825; border: none; border-radius: 8px; padding: 10px; font-size: 14px; font-weight: bold; outline: 0; color: #CDD6F4;}
            QListWidget::item { padding: 6px; }
        )");

        QVBoxLayout* lay_dialog = new QVBoxLayout(dialog);

        QLabel* tytul_dialog = new QLabel(dialog->windowTitle());
        tytul_dialog->setAlignment(Qt::AlignCenter);
        lay_dialog->addWidget(tytul_dialog);

        QListWidget* lista_dialog = new QListWidget();
        lista_dialog->setSelectionMode(QAbstractItemView::NoSelection);
        lista_dialog->setFocusPolicy(Qt::NoFocus);

        bool znaleziono_cokolwiek = false;

        for (const auto& w : wydarzenia) {
            if (w->pobierz_czas_rozpoczecia() <= koniec_kratki && w->pobierz_czas_zakonczenia() >= start_kratki) {
                znaleziono_cokolwiek = true;

                QListWidgetItem* item = new QListWidgetItem(pinezka + " " + QString::fromStdString(w->pobierz_nazwe()));
                StanDnia stan = analizator.sprawdz_stan_wydarzenia(wydarzenia, w);
                if (stan == StanDnia::ZIELONY) item->setForeground(QColor("#A6E3A1"));
                else if (stan == StanDnia::POMARANCZOWY) item->setForeground(QColor("#FAB387"));
                else if (stan == StanDnia::CZERWONY) item->setForeground(QColor("#F38BA8"));
                lista_dialog->addItem(item);

                auto wielodniowe = std::dynamic_pointer_cast<WydarzenieWielodniowe>(w);
                if (wielodniowe) {
                    auto podwydarzenia = wielodniowe->pobierz_podwydarzenia();

                    std::sort(podwydarzenia.begin(), podwydarzenia.end(), [](const PodWydarzenie& a, const PodWydarzenie& b) {
                        return a.czas < b.czas;
                        });

                    for (const auto& pw : podwydarzenia) {
                        if (pw.czas >= start_kratki && pw.czas <= koniec_kratki) {
                            time_t tpw = std::chrono::system_clock::to_time_t(pw.czas);
                            tm tmpw; localtime_s(&tmpw, &tpw);
                            char bpw[100]; strftime(bpw, sizeof(bpw), "%H:%M", &tmpw);

                            QListWidgetItem* sub_item = new QListWidgetItem(QString("      \xE2\x94\x94 %1: %2").arg(bpw).arg(QString::fromStdString(pw.nazwa)));
                            sub_item->setForeground(QColor("#A6ADC8"));
                            lista_dialog->addItem(sub_item);
                        }
                    }
                }
            }
        }

        if (!znaleziono_cokolwiek) {
            QListWidgetItem* pusty = new QListWidgetItem("Brak wydarze\u0144 w tym dniu.");
            pusty->setForeground(QColor("#A6ADC8"));
            pusty->setTextAlignment(Qt::AlignCenter);
            lista_dialog->addItem(pusty);
        }

        lay_dialog->addWidget(lista_dialog);

        QPushButton* btn_ok = new QPushButton("Zamknij");
        connect(btn_ok, &QPushButton::clicked, dialog, &QDialog::accept);
        lay_dialog->addWidget(btn_ok);

        dialog->show();
        });

    layout->addSpacing(10);

    etykieta_odliczania = new QLabel("Brak nadchodz\u0105cych wydarze\u0144");
    etykieta_odliczania->setObjectName("EtykietaOdliczania");
    etykieta_odliczania->setAlignment(Qt::AlignCenter);
    layout->addWidget(etykieta_odliczania);

    glowny_layout->addWidget(karta_prawa, 2);
}

void InterfejsGraficzny::odswiez_dane() {
    auto wydarzenia = menadzer.pobierz_najblizsze();
    lista_wydarzen->clear();

    for (const auto& w : wydarzenia) {
        time_t t_start = std::chrono::system_clock::to_time_t(w->pobierz_czas_rozpoczecia());
        tm tm_start; localtime_s(&tm_start, &t_start);
        char buf_start_date[100]; strftime(buf_start_date, sizeof(buf_start_date), "%d.%m.%Y", &tm_start);
        char buf_start_time[100]; strftime(buf_start_time, sizeof(buf_start_time), "%H:%M", &tm_start);

        time_t t_koniec = std::chrono::system_clock::to_time_t(w->pobierz_czas_zakonczenia());
        tm tm_koniec; localtime_s(&tm_koniec, &t_koniec);
        char buf_koniec_date[100]; strftime(buf_koniec_date, sizeof(buf_koniec_date), "%d.%m.%Y", &tm_koniec);
        char buf_koniec_time[100]; strftime(buf_koniec_time, sizeof(buf_koniec_time), "%H:%M", &tm_koniec);

        QString tekst;

        if (strcmp(buf_start_date, buf_koniec_date) == 0) {
            tekst = QString::fromStdString(w->pobierz_nazwe()) + "\n" + QString(buf_start_date) + " " + QString(buf_start_time) + " - " + QString(buf_koniec_time);
        }
        else {
            tekst = QString::fromStdString(w->pobierz_nazwe()) + "\n" + QString(buf_start_date) + " " + QString(buf_start_time) + " - " + QString(buf_koniec_date) + " " + QString(buf_koniec_time);
        }

        QListWidgetItem* item = new QListWidgetItem(tekst);

        StanDnia stan = analizator.sprawdz_stan_wydarzenia(wydarzenia, w);
        if (stan == StanDnia::ZIELONY) item->setForeground(QColor("#A6E3A1"));
        else if (stan == StanDnia::POMARANCZOWY) item->setForeground(QColor("#FAB387"));
        else if (stan == StanDnia::CZERWONY) item->setForeground(QColor("#F38BA8"));

        item->setTextAlignment(Qt::AlignCenter);
        lista_wydarzen->addItem(item);
    }

    const char* nazwy_miesiecy[] = { "Stycze\u0144", "Luty", "Marzec", "Kwiecie\u0144", "Maj", "Czerwiec", "Lipiec", "Sierpie\u0144", "Wrzesie\u0144", "Pa\u017Adziernik", "Listopad", "Grudzie\u0144" };
    etykieta_miesiaca->setText(QString("%1 %2").arg(nazwy_miesiecy[kalendarz_miesiac]).arg(kalendarz_rok));

    tabela_kalendarza->clearContents();
    int dni_w_miesiacu[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if ((kalendarz_rok % 4 == 0 && kalendarz_rok % 100 != 0) || (kalendarz_rok % 400 == 0)) dni_w_miesiacu[1] = 29;

    tm czas_start = {}; czas_start.tm_year = kalendarz_rok - 1900; czas_start.tm_mon = kalendarz_miesiac; czas_start.tm_mday = 1;
    czas_start.tm_isdst = -1;
    mktime(&czas_start);
    int puste_kratki = (czas_start.tm_wday + 6) % 7;

    int dzien = 1;
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 7; c++) {
            if (r == 0 && c < puste_kratki) continue;
            if (dzien <= dni_w_miesiacu[kalendarz_miesiac]) {
                QTableWidgetItem* item = new QTableWidgetItem(QString::number(dzien));
                item->setTextAlignment(Qt::AlignCenter);

                tm czas_dnia = {}; czas_dnia.tm_year = kalendarz_rok - 1900; czas_dnia.tm_mon = kalendarz_miesiac; czas_dnia.tm_mday = dzien; czas_dnia.tm_hour = 12;
                czas_dnia.tm_isdst = -1;
                auto data_kratki = std::chrono::system_clock::from_time_t(mktime(&czas_dnia));

                StanDnia stan = analizator.sprawdz_stan_dnia(wydarzenia, data_kratki);

                int wyd_count = 0;
                bool ma_podwydarzenie = false;

                tm czas_dnia_start = czas_dnia; czas_dnia_start.tm_hour = 0; czas_dnia_start.tm_min = 0; czas_dnia_start.tm_sec = 0;
                czas_dnia_start.tm_isdst = -1;
                tm czas_dnia_koniec = czas_dnia; czas_dnia_koniec.tm_hour = 23; czas_dnia_koniec.tm_min = 59; czas_dnia_koniec.tm_sec = 59;
                czas_dnia_koniec.tm_isdst = -1;
                auto start_kratki = std::chrono::system_clock::from_time_t(mktime(&czas_dnia_start));
                auto koniec_kratki = std::chrono::system_clock::from_time_t(mktime(&czas_dnia_koniec));

                for (const auto& w : wydarzenia) {
                    if (w->pobierz_czas_rozpoczecia() <= koniec_kratki && w->pobierz_czas_zakonczenia() >= start_kratki) {
                        wyd_count++;

                        auto wielodniowe = std::dynamic_pointer_cast<WydarzenieWielodniowe>(w);
                        if (wielodniowe) {
                            for (const auto& pw : wielodniowe->pobierz_podwydarzenia()) {
                                if (pw.czas >= start_kratki && pw.czas <= koniec_kratki) {
                                    ma_podwydarzenie = true;
                                }
                            }
                        }
                    }
                }

                if (wyd_count > 0) {
                    if (stan == StanDnia::ZIELONY) {
                        item->setBackground(QColor(166, 227, 161, 80));
                        item->setForeground(QColor("#A6E3A1"));
                    }
                    else if (stan == StanDnia::POMARANCZOWY) {
                        item->setBackground(QColor(250, 179, 135, 80));
                        item->setForeground(QColor("#FAB387"));
                    }
                    else if (stan == StanDnia::CZERWONY) {
                        item->setBackground(QColor(243, 139, 168, 80));
                        item->setForeground(QColor("#F38BA8"));
                    }

                    if (ma_podwydarzenie) {
                        QFont font = item->font();
                        font.setUnderline(true);
                        font.setBold(true);
                        item->setFont(font);
                    }
                }
                else {
                    item->setBackground(QColor("#313244"));
                }

                tabela_kalendarza->setItem(r, c, item);
                dzien++;
            }
        }
    }
}

void InterfejsGraficzny::otworz_okno_rozliczen() {
    OknoRozliczen okno(this);
    okno.exec();
}

void InterfejsGraficzny::otworz_okno_dodawania() {
    OknoZarzadzania okno(menadzer, this);
    okno.exec();

    odswiez_dane();
    aktualizuj_licznik();
}