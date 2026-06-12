#include "okno_zarzadzania.hpp"
#include "wydarzenie_jednodniowe.hpp"
#include "wydarzenie_wielodniowe.hpp"
#include "analizator_kalendarza.hpp"
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QMessageBox>
#include <QtCore/QDateTime>
#include <QtGui/QClipboard>
#include <QtGui/QGuiApplication>
#include <QtCore/QTimer>
#include <algorithm>

std::chrono::system_clock::time_point qdatetime_do_chrono(const QDateTime& qdt) {
    return std::chrono::system_clock::from_time_t(qdt.toSecsSinceEpoch());
}

OknoZarzadzania::OknoZarzadzania(MenadzerWydarzen& menadzer_ref, QWidget* parent)
    : QDialog(parent), menadzer(menadzer_ref) {
    edytowana_nazwa = "";
    inicjalizuj_ui();
    odswiez_liste_wydarzen();
}

void OknoZarzadzania::inicjalizuj_ui() {
    this->setWindowTitle("Zarz\u0105dzaj Wydarzeniami");
    this->resize(1000, 650);

    this->setStyleSheet(R"(
        QDialog { background-color: #1E1E2E; }
        QLabel { color: #CDD6F4; font-family: 'Segoe UI', Arial, sans-serif; font-size: 14px; font-weight: bold; }
        QLineEdit, QDateTimeEdit, QComboBox { background-color: #181825; color: #CDD6F4; border: 2px solid #313244; border-radius: 8px; padding: 6px; font-size: 14px; }
        QLineEdit:focus, QDateTimeEdit:focus, QComboBox:focus { border: 2px solid #CBA6F7; }
        
        QDateTimeEdit[calendarPopup="true"]::up-button, QDateTimeEdit[calendarPopup="true"]::down-button {
            width: 0px;
            height: 0px;
            border: none;
            background: transparent;
            subcontrol-origin: border;
            subcontrol-position: left top; 
        }

        QPushButton { background-color: #CBA6F7; color: #11111B; border-radius: 10px; font-size: 14px; font-weight: bold; padding: 10px; }
        QPushButton:hover { background-color: #B4BEFE; }
        QPushButton#BtnDelete { background-color: #F38BA8; color: #11111B; }
        QPushButton#BtnDelete:hover { background-color: #F5A8C0; }
        QPushButton#BtnReset { background-color: #FAB387; color: #11111B; }
        QPushButton#BtnReset:hover { background-color: #FCD0B4; }
        
        QListWidget { background-color: #181825; border: none; border-radius: 12px; padding: 10px; font-size: 14px; font-weight: bold; outline: 0; color: #CDD6F4; }
        QListWidget::item { padding: 8px; border-radius: 8px; margin-bottom: 5px; background-color: #313244; border: none; }
        QListWidget::item:hover { background-color: #45475A; }
        QListWidget::item:selected { background-color: #585B70; }
    )");

    QHBoxLayout* glowny_layout = new QHBoxLayout(this);
    glowny_layout->setContentsMargins(20, 20, 20, 20);
    glowny_layout->setSpacing(25);

    QVBoxLayout* lewa_kolumna = new QVBoxLayout();
    lewa_kolumna->setContentsMargins(0, 0, 0, 0);

    QVBoxLayout* prawa_kolumna = new QVBoxLayout();
    prawa_kolumna->setContentsMargins(0, 0, 0, 0);
    prawa_kolumna->setSpacing(10);

    QVBoxLayout* lay_lewa_baza = new QVBoxLayout();
    lay_lewa_baza->setContentsMargins(0, 0, 0, 0);

    QFormLayout* form = new QFormLayout();
    form->setVerticalSpacing(15);
    form->setFormAlignment(Qt::AlignTop);

    combo_typ_wydarzenia = new QComboBox();
    combo_typ_wydarzenia->addItem("Wydarzenie Jednodniowe");
    combo_typ_wydarzenia->addItem("Wydarzenie Wielodniowe");

    pole_nazwa = new QLineEdit();
    pole_nazwa->setPlaceholderText("Wpisz nazw\u0119 wydarzenia...");

    data_rozpoczecia = new QDateTimeEdit(QDateTime::currentDateTime());
    data_rozpoczecia->setCalendarPopup(true);
    data_rozpoczecia->setButtonSymbols(QAbstractSpinBox::NoButtons);
    data_rozpoczecia->setDisplayFormat("dd.MM.yyyy HH:mm");
    data_rozpoczecia->setFixedHeight(36);

    stos_zakonczenia = new QStackedWidget();
    stos_zakonczenia->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    stos_zakonczenia->setFixedHeight(36);

    czas_zakonczenia_jednodniowe = new QDateTimeEdit(QDateTime::currentDateTime());
    czas_zakonczenia_jednodniowe->setDisplayFormat("HH:mm");
    czas_zakonczenia_jednodniowe->setCalendarPopup(false);
    czas_zakonczenia_jednodniowe->setTime(QTime(23, 59));
    czas_zakonczenia_jednodniowe->setFixedHeight(36);

    data_zakonczenia_wielodniowe = new QDateTimeEdit(QDateTime::currentDateTime());
    data_zakonczenia_wielodniowe->setDisplayFormat("dd.MM.yyyy HH:mm");
    data_zakonczenia_wielodniowe->setCalendarPopup(true);
    data_zakonczenia_wielodniowe->setButtonSymbols(QAbstractSpinBox::NoButtons);
    data_zakonczenia_wielodniowe->setFixedHeight(36);

    stos_zakonczenia->addWidget(czas_zakonczenia_jednodniowe);
    stos_zakonczenia->addWidget(data_zakonczenia_wielodniowe);

    form->addRow("Typ:", combo_typ_wydarzenia);
    form->addRow("Nazwa:", pole_nazwa);
    form->addRow("Start:", data_rozpoczecia);
    form->addRow("Koniec:", stos_zakonczenia);

    lay_lewa_baza->addLayout(form);

    panel_podwydarzen = new QWidget();
    QVBoxLayout* lay_pod = new QVBoxLayout(panel_podwydarzen);
    lay_pod->setContentsMargins(0, 10, 0, 0);
    lay_pod->setSpacing(10);

    QFormLayout* form_pod = new QFormLayout();
    pole_nazwa_podwydarzenia = new QLineEdit();
    pole_nazwa_podwydarzenia->setPlaceholderText("Np. Przyjazd do hotelu, Zebranie...");

    data_podwydarzenia = new QDateTimeEdit(QDateTime::currentDateTime());
    data_podwydarzenia->setCalendarPopup(true);
    data_podwydarzenia->setButtonSymbols(QAbstractSpinBox::NoButtons);
    data_podwydarzenia->setDisplayFormat("dd.MM.yyyy HH:mm");
    data_podwydarzenia->setFixedHeight(36);

    form_pod->addRow("Mniejsze wydarzenie:", pole_nazwa_podwydarzenia);
    form_pod->addRow("Termin:", data_podwydarzenia);

    lista_podwydarzen = new QListWidget();
    lista_podwydarzen->setMinimumHeight(150);

    QPushButton* btn_usun_pod = new QPushButton("Usu\u0144 wybrane wydarzenie");
    btn_usun_pod->setObjectName("BtnDelete");
    btn_usun_pod->setMinimumHeight(40);
    connect(btn_usun_pod, &QPushButton::clicked, this, &OknoZarzadzania::usun_podwydarzenie_ui);

    QPushButton* btn_dodaj_pod = new QPushButton("Dodaj wydarzenie do osi czasu");
    btn_dodaj_pod->setMinimumHeight(45);
    connect(btn_dodaj_pod, &QPushButton::clicked, this, &OknoZarzadzania::dodaj_podwydarzenie_ui);

    lay_pod->addLayout(form_pod);
    lay_pod->addWidget(lista_podwydarzen, 1);
    lay_pod->addWidget(btn_usun_pod);
    lay_pod->addWidget(btn_dodaj_pod);

    panel_podwydarzen->setVisible(false);
    lay_lewa_baza->addWidget(panel_podwydarzen);

    lay_lewa_baza->addStretch();
    lewa_kolumna->addLayout(lay_lewa_baza);

    lista_wydarzen = new QListWidget();
    prawa_kolumna->addWidget(lista_wydarzen, 1);

    QHBoxLayout* lay_akcje = new QHBoxLayout();
    lay_akcje->setContentsMargins(0, 0, 0, 0);
    lay_akcje->setSpacing(10);

    btn_kopiuj = new QPushButton("Kopiuj Wybrane");
    btn_kopiuj->setMinimumHeight(40);
    connect(btn_kopiuj, &QPushButton::clicked, this, &OknoZarzadzania::kopiuj_wydarzenie);

    QPushButton* btn_edytuj = new QPushButton("Edytuj Wybrane");
    btn_edytuj->setObjectName("BtnReset");
    btn_edytuj->setMinimumHeight(40);
    connect(btn_edytuj, &QPushButton::clicked, this, &OknoZarzadzania::edytuj_wydarzenie);

    QPushButton* btn_usun = new QPushButton("Usu\u0144 Wybrane");
    btn_usun->setObjectName("BtnDelete");
    btn_usun->setMinimumHeight(40);
    connect(btn_usun, &QPushButton::clicked, this, &OknoZarzadzania::usun_wydarzenie);

    lay_akcje->addWidget(btn_kopiuj);
    lay_akcje->addWidget(btn_edytuj);
    lay_akcje->addWidget(btn_usun);
    prawa_kolumna->addLayout(lay_akcje);

    btn_dodaj = new QPushButton("Dodaj Wydarzenie do Kalendarza");
    btn_dodaj->setMinimumHeight(45);
    connect(btn_dodaj, &QPushButton::clicked, this, &OknoZarzadzania::dodaj_wydarzenie);
    prawa_kolumna->addWidget(btn_dodaj);

    glowny_layout->addLayout(lewa_kolumna, 1);
    glowny_layout->addLayout(prawa_kolumna, 1);

    connect(combo_typ_wydarzenia, &QComboBox::currentIndexChanged, this, &OknoZarzadzania::przelacz_tryb_wydarzenia);
    przelacz_tryb_wydarzenia();
}

void OknoZarzadzania::kopiuj_wydarzenie() {
    QListWidgetItem* item = lista_wydarzen->currentItem();
    if (!item) {
        QMessageBox::warning(this, "Brak wyboru", "Zaznacz wydarzenie na li\u015bcie, aby je skopiowa\u0107.");
        return;
    }

    std::string nazwa = item->data(Qt::UserRole).toString().toStdString();
    auto wszystkie = menadzer.pobierz_najblizsze();
    std::shared_ptr<Wydarzenie> znalezione = nullptr;
    for (const auto& w : wszystkie) {
        if (w->pobierz_nazwe() == nazwa) { znalezione = w; break; }
    }

    if (znalezione) {
        QString tekst_schowka = QString::fromUtf8("\xF0\x9F\x93\x85 WYDARZENIE: ") + QString::fromStdString(znalezione->pobierz_nazwe()) + "\n";

        time_t t_start = std::chrono::system_clock::to_time_t(znalezione->pobierz_czas_rozpoczecia());
        tm tm_start; localtime_s(&tm_start, &t_start);
        char buf_start[100]; strftime(buf_start, sizeof(buf_start), "%d.%m.%Y %H:%M", &tm_start);

        time_t t_koniec = std::chrono::system_clock::to_time_t(znalezione->pobierz_czas_zakonczenia());
        tm tm_koniec; localtime_s(&tm_koniec, &t_koniec);
        char buf_koniec[100]; strftime(buf_koniec, sizeof(buf_koniec), "%d.%m.%Y %H:%M", &tm_koniec);
        char buf_koniec_czas[100]; strftime(buf_koniec_czas, sizeof(buf_koniec_czas), "%H:%M", &tm_koniec);

        auto wielodniowe = std::dynamic_pointer_cast<WydarzenieWielodniowe>(znalezione);
        if (wielodniowe) {
            tekst_schowka += QString::fromUtf8("\xE2\x8F\xB0 KIEDY: ") + QString(buf_start) + " - " + QString(buf_koniec) + "\n";

            auto podwydarzenia = wielodniowe->pobierz_podwydarzenia();
            if (!podwydarzenia.empty()) {
                tekst_schowka += QString::fromUtf8("\n\xF0\x9F\x93\x8C TERMINY:\n");

                std::sort(podwydarzenia.begin(), podwydarzenia.end(), [](const PodWydarzenie& a, const PodWydarzenie& b) {
                    return a.czas < b.czas;
                    });

                for (const auto& pw : podwydarzenia) {
                    time_t tpw = std::chrono::system_clock::to_time_t(pw.czas);
                    tm tmpw; localtime_s(&tmpw, &tpw);
                    char bpw[100]; strftime(bpw, sizeof(bpw), "%d.%m.%Y %H:%M", &tmpw);

                    tekst_schowka += QString(" - %1: %2\n").arg(bpw).arg(QString::fromStdString(pw.nazwa));
                }
            }
        }
        else {
            tekst_schowka += QString::fromUtf8("\xE2\x8F\xB0 KIEDY: ") + QString(buf_start) + " - " + QString(buf_koniec_czas) + "\n";
        }

        QGuiApplication::clipboard()->setText(tekst_schowka);

        QPushButton* btn = btn_kopiuj;
        btn->setText("Skopiowano! \xE2\x9C\x94");
        QTimer::singleShot(2000, this, [btn]() {
            btn->setText("Kopiuj Wybrane");
            });
    }
}

void OknoZarzadzania::przelacz_tryb_wydarzenia() {
    bool to_wielodniowe = (combo_typ_wydarzenia->currentIndex() == 1);
    panel_podwydarzen->setVisible(to_wielodniowe);
    if (to_wielodniowe) {
        stos_zakonczenia->setCurrentIndex(1);
    }
    else {
        stos_zakonczenia->setCurrentIndex(0);
    }
}

void OknoZarzadzania::odswiez_liste_podwydarzen() {
    std::sort(tymczasowe_podwydarzenia.begin(), tymczasowe_podwydarzenia.end(), [](const PodWydarzenie& a, const PodWydarzenie& b) {
        return a.czas < b.czas;
        });

    lista_podwydarzen->clear();
    for (const auto& pw : tymczasowe_podwydarzenia) {
        time_t t = std::chrono::system_clock::to_time_t(pw.czas);
        tm tm_czas; localtime_s(&tm_czas, &t);
        char bufor[100]; strftime(bufor, sizeof(bufor), "%d.%m.%Y %H:%M", &tm_czas);
        QString pinezka = QString::fromUtf8("\xF0\x9F\x93\x8C");
        QString tekst = QString("%1 [%2] %3").arg(pinezka).arg(bufor).arg(QString::fromStdString(pw.nazwa));
        lista_podwydarzen->addItem(tekst);
    }
}

void OknoZarzadzania::dodaj_podwydarzenie_ui() {
    QString nazwa_pod = pole_nazwa_podwydarzenia->text();
    if (nazwa_pod.isEmpty()) return;

    for (const auto& pw : tymczasowe_podwydarzenia) {
        if (pw.nazwa == nazwa_pod.toStdString()) {
            QMessageBox::warning(this, "Nazwa zaj\u0119ta", "Mniejsze wydarzenie o nazwie \"" + nazwa_pod + "\" ju\u017c istnieje!\nMusisz u\u017cy\u0107 innej nazwy.");
            return;
        }
    }

    auto czas_pod = qdatetime_do_chrono(data_podwydarzenia->dateTime());
    auto start_glowne = qdatetime_do_chrono(data_rozpoczecia->dateTime());
    auto koniec_glowne = qdatetime_do_chrono(data_zakonczenia_wielodniowe->dateTime());

    if (czas_pod < start_glowne || czas_pod > koniec_glowne) {
        QMessageBox::warning(this, "B\u0142\u0105d czasu", "Termin mniejszego wydarzenia musi mie\u015bci\u0107 si\u0119 pomi\u0119dzy startem a ko\u0144cem g\u0142\u00f3wnego wyjazdu!");
        return;
    }

    tymczasowe_podwydarzenia.push_back({ nazwa_pod.toStdString(), czas_pod });
    pole_nazwa_podwydarzenia->clear();
    odswiez_liste_podwydarzen();
}

void OknoZarzadzania::usun_podwydarzenie_ui() {
    int wiersz = lista_podwydarzen->currentRow();
    if (wiersz >= 0 && wiersz < tymczasowe_podwydarzenia.size()) {
        tymczasowe_podwydarzenia.erase(tymczasowe_podwydarzenia.begin() + wiersz);
        odswiez_liste_podwydarzen();
    }
    else {
        QMessageBox::warning(this, "Brak wyboru", "Zaznacz mniejsze wydarzenie na li\u015bcie, aby je usun\u0105\u0107.");
    }
}

void OknoZarzadzania::odswiez_liste_wydarzen() {
    lista_wydarzen->clear();
    AnalizatorKalendarza analizator;
    auto wydarzenia = menadzer.pobierz_najblizsze();

    for (const auto& w : wydarzenia) {
        time_t t_start = std::chrono::system_clock::to_time_t(w->pobierz_czas_rozpoczecia());
        tm tm_start; localtime_s(&tm_start, &t_start);
        char buf_start_date[100]; strftime(buf_start_date, sizeof(buf_start_date), "%d.%m.%Y", &tm_start);
        char buf_start_time[100]; strftime(buf_start_time, sizeof(buf_start_time), "%H:%M", &tm_start);

        time_t t_koniec = std::chrono::system_clock::to_time_t(w->pobierz_czas_zakonczenia());
        tm tm_koniec; localtime_s(&tm_koniec, &t_koniec);
        char buf_koniec_date[100]; strftime(buf_koniec_date, sizeof(buf_koniec_date), "%d.%m.%Y", &tm_koniec);
        char buf_koniec_time[100]; strftime(buf_koniec_time, sizeof(buf_koniec_time), "%H:%M", &tm_koniec);

        QString tekst_wyswietlany;
        if (strcmp(buf_start_date, buf_koniec_date) == 0) {
            tekst_wyswietlany = QString("%1 (%2 %3 - %4)")
                .arg(QString::fromStdString(w->pobierz_nazwe()))
                .arg(buf_start_date).arg(buf_start_time).arg(buf_koniec_time);
        }
        else {
            tekst_wyswietlany = QString("%1 (%2 %3 - %4 %5)")
                .arg(QString::fromStdString(w->pobierz_nazwe()))
                .arg(buf_start_date).arg(buf_start_time).arg(buf_koniec_date).arg(buf_koniec_time);
        }

        QListWidgetItem* item = new QListWidgetItem(tekst_wyswietlany);
        item->setData(Qt::UserRole, QString::fromStdString(w->pobierz_nazwe()));

        StanDnia stan = analizator.sprawdz_stan_wydarzenia(wydarzenia, w);
        if (stan == StanDnia::ZIELONY) item->setForeground(QColor("#A6E3A1"));
        else if (stan == StanDnia::POMARANCZOWY) item->setForeground(QColor("#FAB387"));
        else if (stan == StanDnia::CZERWONY) item->setForeground(QColor("#F38BA8"));

        lista_wydarzen->addItem(item);
    }
}

void OknoZarzadzania::edytuj_wydarzenie() {
    QListWidgetItem* item = lista_wydarzen->currentItem();
    if (!item) {
        QMessageBox::warning(this, "Brak wyboru", "Zaznacz wydarzenie na li\u015bcie, aby je edytowa\u0107.");
        return;
    }

    std::string nazwa = item->data(Qt::UserRole).toString().toStdString();
    auto wszystkie = menadzer.pobierz_najblizsze();
    std::shared_ptr<Wydarzenie> znalezione = nullptr;
    for (const auto& w : wszystkie) {
        if (w->pobierz_nazwe() == nazwa) { znalezione = w; break; }
    }

    if (znalezione) {
        bool stareStart = data_rozpoczecia->blockSignals(true);
        pole_nazwa->setText(QString::fromStdString(znalezione->pobierz_nazwe()));

        time_t start_tt = std::chrono::system_clock::to_time_t(znalezione->pobierz_czas_rozpoczecia());
        data_rozpoczecia->setDateTime(QDateTime::fromSecsSinceEpoch(start_tt));

        time_t koniec_tt = std::chrono::system_clock::to_time_t(znalezione->pobierz_czas_zakonczenia());
        QDateTime koniec_dt = QDateTime::fromSecsSinceEpoch(koniec_tt);

        auto wielodniowe = std::dynamic_pointer_cast<WydarzenieWielodniowe>(znalezione);
        if (wielodniowe) {
            combo_typ_wydarzenia->setCurrentIndex(1);
            data_zakonczenia_wielodniowe->setDateTime(koniec_dt);
            tymczasowe_podwydarzenia = wielodniowe->pobierz_podwydarzenia();
        }
        else {
            combo_typ_wydarzenia->setCurrentIndex(0);
            czas_zakonczenia_jednodniowe->setTime(koniec_dt.time());
            tymczasowe_podwydarzenia.clear();
        }

        odswiez_liste_podwydarzen();
        edytowana_nazwa = nazwa;
        btn_dodaj->setText("Zapisz Zmodyfikowane Wydarzenie");
        data_rozpoczecia->blockSignals(stareStart);
    }
}

void OknoZarzadzania::dodaj_wydarzenie() {
    QString nowa_nazwa = pole_nazwa->text();
    if (nowa_nazwa.isEmpty()) {
        QMessageBox::warning(this, "B\u0142\u0105d", "Nazwa wydarzenia nie mo\u017ce by\u0107 pusta!");
        return;
    }

    auto wszystkie = menadzer.pobierz_najblizsze();
    for (const auto& w : wszystkie) {
        if (QString::fromStdString(w->pobierz_nazwe()) == nowa_nazwa) {
            if (edytowana_nazwa != nowa_nazwa.toStdString()) {
                QMessageBox::warning(this, "Nazwa zaj\u0119ta", "Wydarzenie o nazwie \"" + nowa_nazwa + "\" ju\u017c istnieje!\nMusisz u\u017cy\u0107 innej nazwy.");
                return;
            }
        }
    }

    auto start = qdatetime_do_chrono(data_rozpoczecia->dateTime());
    std::chrono::system_clock::time_point koniec;
    std::shared_ptr<Wydarzenie> nowe_wydarzenie;

    if (combo_typ_wydarzenia->currentIndex() == 1) {
        koniec = qdatetime_do_chrono(data_zakonczenia_wielodniowe->dateTime());
        if (start > koniec) {
            QMessageBox::warning(this, "B\u0142\u0105d czasu", "Koniec musi by\u0107 p\u00f3\u017aniej lub o tej samej porze co start!");
            return;
        }
        auto wielodniowe = std::make_shared<WydarzenieWielodniowe>(nowa_nazwa.toStdString(), start, koniec);
        for (const auto& pw : tymczasowe_podwydarzenia) { wielodniowe->dodaj_podwydarzenie(pw.nazwa, pw.czas); }
        nowe_wydarzenie = wielodniowe;
    }
    else {
        QDateTime dt_koniec = data_rozpoczecia->dateTime();
        dt_koniec.setTime(czas_zakonczenia_jednodniowe->time());
        koniec = qdatetime_do_chrono(dt_koniec);

        if (start > koniec) {
            QMessageBox::warning(this, "B\u0142\u0105d czasu", "Godzina zako\u0144czenia musi by\u0107 p\u00f3\u017aniej lub o tej samej porze co rozpocz\u0119cia!");
            return;
        }
        nowe_wydarzenie = std::make_shared<WydarzenieJednodniowe>(nowa_nazwa.toStdString(), start, koniec);
    }

    if (!edytowana_nazwa.empty()) {
        menadzer.usun_wydarzenie(edytowana_nazwa);
        edytowana_nazwa = "";
        btn_dodaj->setText("Dodaj Wydarzenie do Kalendarza");
    }

    menadzer.dodaj_wydarzenie(nowe_wydarzenie);

    pole_nazwa->clear();
    tymczasowe_podwydarzenia.clear();
    lista_podwydarzen->clear();
    combo_typ_wydarzenia->setCurrentIndex(0);

    data_rozpoczecia->setDateTime(QDateTime::currentDateTime());
    data_zakonczenia_wielodniowe->setDateTime(QDateTime::currentDateTime());
    czas_zakonczenia_jednodniowe->setTime(QTime(23, 59));

    odswiez_liste_wydarzen();
}

void OknoZarzadzania::usun_wydarzenie() {
    QListWidgetItem* item = lista_wydarzen->currentItem();
    if (item) {
        std::string nazwa_do_usuniecia = item->data(Qt::UserRole).toString().toStdString();
        menadzer.usun_wydarzenie(nazwa_do_usuniecia);
        odswiez_liste_wydarzen();
    }
    else {
        QMessageBox::warning(this, "Brak wyboru", "Zaznacz wydarzenie na li\u015bcie.");
    }
}