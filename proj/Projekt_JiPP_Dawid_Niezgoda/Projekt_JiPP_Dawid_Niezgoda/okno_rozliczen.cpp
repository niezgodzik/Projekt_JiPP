#include "okno_rozliczen.hpp"
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QProgressBar>
#include <QtGui/QRegularExpressionValidator>
#include <QtGui/QClipboard>
#include <QtGui/QGuiApplication>
#include <QtCore/QTimer>
#include <fstream>
#include <algorithm>

OknoRozliczen::OknoRozliczen(QWidget* parent) : QDialog(parent) {
    inicjalizuj_ui();
    wczytaj_dane_z_pliku();
    odswiez_liste_osob();
}

void OknoRozliczen::inicjalizuj_ui() {
    this->setWindowTitle("Kalkulator Rozlicze\u0144");
    this->resize(650, 750);

    this->setStyleSheet(R"(
        QDialog { background-color: #1E1E2E; }
        QLabel { color: #CDD6F4; font-family: 'Segoe UI', Arial, sans-serif; font-size: 14px; }
        QLabel#SubTytul { color: #A6ADC8; font-size: 16px; font-weight: bold; margin-top: 10px; margin-bottom: 5px; }
        
        QPushButton { background-color: #CBA6F7; color: #11111B; border-radius: 12px; font-size: 15px; font-weight: bold; padding: 12px; }
        QPushButton:hover { background-color: #B4BEFE; }
        QPushButton:pressed { background-color: #89B4FA; }
        
        QPushButton#BtnDelete { background-color: #F38BA8; color: #11111B; }
        QPushButton#BtnDelete:hover { background-color: #F5A8C0; }

        QPushButton#BtnReset { background-color: #FAB387; color: #11111B; }
        QPushButton#BtnReset:hover { background-color: #FCD0B4; }
        
        QLineEdit { background-color: #181825; color: #CDD6F4; border: 2px solid #313244; border-radius: 10px; padding: 10px; font-size: 14px; }
        QLineEdit:focus { border: 2px solid #CBA6F7; }
        
        QTabWidget::pane { border: none; background: #1E1E2E; }
        QTabBar::tab { background: #181825; color: #A6ADC8; padding: 12px 25px; border-top-left-radius: 10px; border-top-right-radius: 10px; margin-right: 5px; font-weight: bold; outline: 0; }
        QTabBar::tab:selected { background: #CBA6F7; color: #11111B; }
        QTabBar::tab:focus { outline: 0; }
        
        QListWidget { background-color: #181825; border: none; border-radius: 12px; padding: 10px; font-size: 15px; font-weight: bold; outline: 0; color: #CDD6F4;}
        QListWidget:focus { outline: 0; border: none; }
        QListWidget::item { padding: 8px; border-radius: 8px; margin-bottom: 5px; background-color: #313244; border: none; }
        QListWidget::item:hover { background-color: #45475A; }
        QListWidget::item:selected { background-color: #585B70; border: none; outline: 0; }
        
        QProgressBar { background-color: #11111B; border: none; border-radius: 4px; }
        QProgressBar::chunk { background-color: #A6E3A1; border-radius: 4px; }
        
        QMessageBox { background-color: #1E1E2E; }
        QMessageBox QLabel { color: #CDD6F4; font-size: 15px; font-weight: bold; }
    )");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(20, 20, 20, 20);

    tab_widget = new QTabWidget();

    QWidget* tab_dodaj = new QWidget();
    QVBoxLayout* layout_dodaj = new QVBoxLayout(tab_dodaj);
    layout_dodaj->setContentsMargins(20, 15, 20, 15);
    layout_dodaj->setSpacing(10);

    QFormLayout* form_layout = new QFormLayout();
    pole_imie = new QLineEdit();
    pole_imie->setPlaceholderText("Wpisz imi\u0119 uczestnika...");

    pole_kwota = new QLineEdit();
    pole_kwota->setPlaceholderText("np. 50.00 PLN");

    QRegularExpression rx("^[0-9]*[.,]?[0-9]{0,2}$");
    QRegularExpressionValidator* walidator = new QRegularExpressionValidator(rx, this);
    pole_kwota->setValidator(walidator);
    pole_kwota->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    form_layout->addRow("Imi\u0119 uczestnika:", pole_imie);
    form_layout->addRow("Wydatki \u0142\u0105czne:", pole_kwota);

    QPushButton* btn_dodaj = new QPushButton("Dodaj Osob\u0119 do Puli");
    connect(btn_dodaj, &QPushButton::clicked, this, &OknoRozliczen::dodaj_osobe);
    form_layout->addRow(btn_dodaj);
    layout_dodaj->addLayout(form_layout);

    QLabel* etykieta_lista = new QLabel("Aktualni uczestnicy i ich wydatki:");
    etykieta_lista->setObjectName("SubTytul");
    layout_dodaj->addWidget(etykieta_lista);

    lista_osob = new QListWidget();
    layout_dodaj->addWidget(lista_osob);

    QHBoxLayout* layout_akcje = new QHBoxLayout();
    QPushButton* btn_usun = new QPushButton("Cofnij wybran\u0105 wp\u0142at\u0119");
    btn_usun->setObjectName("BtnDelete");
    connect(btn_usun, &QPushButton::clicked, this, &OknoRozliczen::usun_wybrana_osobe);

    QPushButton* btn_reset = new QPushButton("Ca\u0142kowity Reset");
    btn_reset->setObjectName("BtnReset");
    connect(btn_reset, &QPushButton::clicked, this, &OknoRozliczen::zresetuj_wszystko);

    layout_akcje->addWidget(btn_usun);
    layout_akcje->addWidget(btn_reset);
    layout_dodaj->addLayout(layout_akcje);

    QPushButton* btn_oblicz = new QPushButton("OBLICZ OPTYMALNE PRZELEWY");
    connect(btn_oblicz, &QPushButton::clicked, this, &OknoRozliczen::oblicz_optymalne_przelewy);
    layout_dodaj->addWidget(btn_oblicz);

    QWidget* tab_wyniki = new QWidget();
    QVBoxLayout* layout_wyniki = new QVBoxLayout(tab_wyniki);
    layout_wyniki->setContentsMargins(20, 20, 20, 20);

    lista_wynikow = new QListWidget();
    lista_wynikow->setSelectionMode(QAbstractItemView::NoSelection);
    lista_wynikow->setFocusPolicy(Qt::NoFocus);
    layout_wyniki->addWidget(lista_wynikow);

    btn_kopiuj_wyniki = new QPushButton("Kopiuj podsumowanie do schowka");
    btn_kopiuj_wyniki->setMinimumHeight(45);
    btn_kopiuj_wyniki->setVisible(false);
    connect(btn_kopiuj_wyniki, &QPushButton::clicked, this, &OknoRozliczen::kopiuj_wyniki);
    layout_wyniki->addWidget(btn_kopiuj_wyniki);

    tab_widget->addTab(tab_dodaj, "1. Dodaj Wydatki");
    tab_widget->addTab(tab_wyniki, "2. Wyniki Przelew\u00f3w");

    layout->addWidget(tab_widget);
}

void OknoRozliczen::wczytaj_dane_z_pliku() {
    std::ifstream plik("wydatki_zapis.bin", std::ios::binary);
    if (plik.is_open()) {
        size_t ilosc = 0;
        if (plik.read(reinterpret_cast<char*>(&ilosc), sizeof(ilosc))) {
            for (size_t i = 0; i < ilosc; ++i) {
                size_t dlugosc_imienia = 0;
                plik.read(reinterpret_cast<char*>(&dlugosc_imienia), sizeof(dlugosc_imienia));

                std::string osoba(dlugosc_imienia, '\0');
                if (dlugosc_imienia > 0) {
                    plik.read(&osoba[0], dlugosc_imienia);
                }

                double kwota = 0.0;
                plik.read(reinterpret_cast<char*>(&kwota), sizeof(kwota));

                kalkulator.dodaj_wydana_kwote(osoba, kwota);
            }
        }
        plik.close();
    }
}

void OknoRozliczen::zapisz_stan_do_pliku() {
    std::ofstream plik("wydatki_zapis.bin", std::ios::binary | std::ios::trunc);
    if (plik.is_open()) {
        auto wydatki = kalkulator.pobierz_wydatki();
        size_t ilosc = wydatki.size();

        plik.write(reinterpret_cast<const char*>(&ilosc), sizeof(ilosc));

        for (const auto& para : wydatki) {
            size_t dlugosc_imienia = para.first.size();
            plik.write(reinterpret_cast<const char*>(&dlugosc_imienia), sizeof(dlugosc_imienia));

            if (dlugosc_imienia > 0) {
                plik.write(para.first.c_str(), dlugosc_imienia);
            }

            double kwota = para.second;
            plik.write(reinterpret_cast<const char*>(&kwota), sizeof(kwota));
        }
        plik.close();
    }
}

void OknoRozliczen::odswiez_liste_osob() {
    lista_osob->clear();
    auto wydatki = kalkulator.pobierz_wydatki();

    if (wydatki.empty()) {
        QListWidgetItem* pusty = new QListWidgetItem("Nikt jeszcze nic nie wyda\u0142.");
        pusty->setData(Qt::UserRole, "");
        lista_osob->addItem(pusty);
    }
    else {
        std::vector<std::pair<std::string, double>> posortowane(wydatki.begin(), wydatki.end());
        std::sort(posortowane.begin(), posortowane.end(), [](const auto& a, const auto& b) {
            return a.second > b.second;
            });

        double suma = 0.0;
        double max_kwota = posortowane.empty() ? 0.0 : posortowane.front().second;

        for (const auto& para : posortowane) {
            suma += para.second;
        }

        double srednia = suma / posortowane.size();

        for (const auto& para : posortowane) {
            std::string osoba = para.first;
            double kwota = para.second;

            QListWidgetItem* item = new QListWidgetItem(lista_osob);
            item->setSizeHint(QSize(0, 60));
            item->setData(Qt::UserRole, QString::fromStdString(osoba));

            QWidget* widget = new QWidget();
            QVBoxLayout* w_layout = new QVBoxLayout(widget);
            w_layout->setContentsMargins(10, 5, 10, 5);
            w_layout->setSpacing(5);

            QString ikona = QString::fromUtf8("\xF0\x9F\x91\xA4");
            QLabel* label = new QLabel(QString("%1 %2  |  %3 PLN").arg(ikona).arg(QString::fromStdString(osoba)).arg(kwota, 0, 'f', 2));
            label->setStyleSheet("font-weight: bold; font-size: 14px; color: #CDD6F4; background: transparent;");

            QProgressBar* bar = new QProgressBar();
            bar->setRange(0, static_cast<int>(max_kwota * 100));
            bar->setValue(static_cast<int>(kwota * 100));
            bar->setTextVisible(false);
            bar->setFixedHeight(8);

            w_layout->addWidget(label);
            w_layout->addWidget(bar);

            lista_osob->setItemWidget(item, widget);
        }

        QListWidgetItem* spacer = new QListWidgetItem(lista_osob);
        spacer->setSizeHint(QSize(0, 10));
        spacer->setFlags(Qt::NoItemFlags);

        QListWidgetItem* item_suma = new QListWidgetItem(lista_osob);
        item_suma->setSizeHint(QSize(0, 65));
        item_suma->setFlags(Qt::NoItemFlags);

        QWidget* widget_suma = new QWidget();
        QVBoxLayout* lay_suma = new QVBoxLayout(widget_suma);
        lay_suma->setContentsMargins(10, 5, 10, 5);
        lay_suma->setSpacing(5);

        QString ikona_kasa = QString::fromUtf8("\xF0\x9F\x92\xB0");
        QString ikona_wykres = QString::fromUtf8("\xF0\x9F\x93\x88");

        QLabel* label_suma = new QLabel(QString("%1 \u0141\u0104CZNY KOSZT: %2 PLN").arg(ikona_kasa).arg(suma, 0, 'f', 2));
        label_suma->setStyleSheet("font-weight: bold; font-size: 15px; color: #F9E2AF; background: transparent;");

        QLabel* label_srednia = new QLabel(QString("%1  \u015AREDNIO NA OSOB\u0118: %2 PLN").arg(ikona_wykres).arg(srednia, 0, 'f', 2));
        label_srednia->setStyleSheet("font-weight: bold; font-size: 13px; color: #89B4FA; background: transparent;");

        lay_suma->addWidget(label_suma);
        lay_suma->addWidget(label_srednia);

        lista_osob->setItemWidget(item_suma, widget_suma);
    }
}

void OknoRozliczen::dodaj_osobe() {
    if (!pole_imie->text().isEmpty() && !pole_kwota->text().isEmpty()) {
        QString tekst_kwoty = pole_kwota->text();
        tekst_kwoty.replace(",", ".");

        kalkulator.dodaj_wydana_kwote(pole_imie->text().toStdString(), tekst_kwoty.toDouble());
        zapisz_stan_do_pliku();

        pole_imie->clear();
        pole_kwota->clear();
        odswiez_liste_osob();
        pole_imie->setFocus();
    }
}

void OknoRozliczen::usun_wybrana_osobe() {
    QListWidgetItem* item = lista_osob->currentItem();
    if (item && !item->data(Qt::UserRole).toString().isEmpty()) {
        QString imie_do_usuniecia = item->data(Qt::UserRole).toString();

        auto wydatki = kalkulator.pobierz_wydatki();
        wydatki.erase(imie_do_usuniecia.toStdString());

        kalkulator.resetuj();
        for (const auto& para : wydatki) {
            kalkulator.dodaj_wydana_kwote(para.first, para.second);
        }
        zapisz_stan_do_pliku();

        odswiez_liste_osob();
        lista_wynikow->clear();
        btn_kopiuj_wyniki->setVisible(false);
    }
    else {
        QMessageBox::warning(this, "Brak wyboru", "Zaznacz osob\u0119 na li\u015bcie, aby cofn\u0105\u0107 jej wp\u0142at\u0119.");
    }
}

void OknoRozliczen::zresetuj_wszystko() {
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Potwierdzenie");
    msgBox.setText("Czy na pewno chcesz zresetowa\u0107 ca\u0142y kalkulator?");

    QPushButton* btnTak = msgBox.addButton("Tak", QMessageBox::AcceptRole);
    QPushButton* btnNie = msgBox.addButton("Nie", QMessageBox::RejectRole);

    msgBox.exec();

    if (msgBox.clickedButton() == btnTak) {
        kalkulator.resetuj();
        zapisz_stan_do_pliku();

        odswiez_liste_osob();
        lista_wynikow->clear();
        btn_kopiuj_wyniki->setVisible(false);
    }
}

void OknoRozliczen::oblicz_optymalne_przelewy() {
    lista_wynikow->clear();
    auto wyniki = kalkulator.optymalizuj_dlugi();

    if (wyniki.empty()) {
        QListWidgetItem* item = new QListWidgetItem("Wszyscy s\u0105 w pe\u0142ni rozliczeni!");
        item->setTextAlignment(Qt::AlignCenter);
        item->setForeground(QColor("#A6E3A1"));
        item->setSizeHint(QSize(0, 40));
        item->setFlags(Qt::NoItemFlags);
        lista_wynikow->addItem(item);
        btn_kopiuj_wyniki->setVisible(false);
    }
    else {
        for (const auto& w : wyniki) {
            QListWidgetItem* item = new QListWidgetItem(lista_wynikow);
            item->setSizeHint(QSize(0, 50));
            item->setFlags(Qt::ItemIsEnabled);

            QWidget* widget = new QWidget();
            QHBoxLayout* w_layout = new QHBoxLayout(widget);
            w_layout->setContentsMargins(10, 0, 10, 0);

            QString ikona = QString::fromUtf8("\xF0\x9F\x92\xB8");
            QString tekst = QString("%4 <span style='color: #F38BA8;'>%1</span> musi przela\u0107 <span style='color: #F9E2AF;'>%3 PLN</span> dla: <span style='color: #A6E3A1;'>%2</span>")
                .arg(QString::fromStdString(w.od_kogo))
                .arg(QString::fromStdString(w.do_kogo))
                .arg(w.kwota, 0, 'f', 2)
                .arg(ikona);

            QLabel* label = new QLabel(tekst);
            label->setStyleSheet("font-weight: bold; font-size: 15px; background: transparent;");

            w_layout->addWidget(label);
            lista_wynikow->setItemWidget(item, widget);
        }
        btn_kopiuj_wyniki->setVisible(true);
    }
    tab_widget->setCurrentIndex(1);
}

void OknoRozliczen::kopiuj_wyniki() {
    auto wyniki = kalkulator.optymalizuj_dlugi();
    if (wyniki.empty()) return;

    QString tekst_schowka = QString::fromUtf8("\xF0\x9F\x92\xB8 PODSUMOWANIE ROZLICZE\u0143 \xF0\x9F\x92\xB8\n");
    tekst_schowka += "-------------------------------------------\n";

    for (const auto& w : wyniki) {
        tekst_schowka += QString("%1 musi przela\u0107 %2 PLN dla %3\n")
            .arg(QString::fromStdString(w.od_kogo))
            .arg(w.kwota, 0, 'f', 2)
            .arg(QString::fromStdString(w.do_kogo));
    }
    tekst_schowka += "-------------------------------------------\n";

    QGuiApplication::clipboard()->setText(tekst_schowka);

    QPushButton* btn = btn_kopiuj_wyniki;
    btn->setText("Skopiowano do schowka! \xE2\x9C\x94");
    QTimer::singleShot(2000, this, [btn]() {
        btn->setText("Kopiuj podsumowanie do schowka");
        });
}