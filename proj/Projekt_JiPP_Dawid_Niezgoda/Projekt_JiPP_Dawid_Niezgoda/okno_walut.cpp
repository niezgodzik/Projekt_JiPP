#include "okno_walut.hpp"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QtGui/QRegularExpressionValidator>

OknoWalut::OknoWalut(QWidget* parent) : QDialog(parent) {
    kalkulator = new KalkulatorWalut(this);
    connect(kalkulator, &KalkulatorWalut::kursy_pobrane, this, &OknoWalut::aktualizuj_kursy);

    inicjalizuj_ui();
    kalkulator->pobierz_kursy();
}

void OknoWalut::inicjalizuj_ui() {
    this->setWindowTitle("Kalkulator Walut (Live NBP)");
    this->resize(450, 380);
    this->setStyleSheet(R"(
        QDialog { background-color: #1E1E2E; }
        QLabel { color: #CDD6F4; font-family: 'Segoe UI', sans-serif; font-size: 14px; font-weight: bold; }
        QLabel#Wynik { color: #A6E3A1; font-size: 18px; margin-top: 15px; }
        QLineEdit, QComboBox { background-color: #181825; color: #CDD6F4; border: 2px solid #313244; border-radius: 8px; padding: 8px; font-size: 14px; }
        QLineEdit:focus, QComboBox:focus { border: 2px solid #CBA6F7; }
        QPushButton { background-color: #CBA6F7; color: #11111B; border-radius: 10px; font-size: 15px; font-weight: bold; padding: 12px; margin-top: 10px; }
        QPushButton:hover { background-color: #B4BEFE; }
        QPushButton:disabled { background-color: #45475A; color: #A6ADC8; }
    )");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(25, 25, 25, 25);
    layout->setSpacing(15);

    QFormLayout* form = new QFormLayout();
    form->setVerticalSpacing(15);

    combo_kierunek = new QComboBox();
    combo_kierunek->addItem("Z obcej waluty na z\u0142ot\u00f3wki (PLN)");
    combo_kierunek->addItem("Ze z\u0142ot\u00f3wek (PLN) na obc\u0105 walut\u0119");

    combo_waluta = new QComboBox();
    combo_waluta->addItem("Pobieranie listy z NBP...");
    combo_waluta->setEnabled(false);

    pole_kwota = new QLineEdit();
    pole_kwota->setPlaceholderText("Np. 100.99");
    pole_kwota->setAlignment(Qt::AlignRight);

    QRegularExpression rx("^[0-9]*[.,]?[0-9]{0,2}$");
    QRegularExpressionValidator* walidator = new QRegularExpressionValidator(rx, this);
    pole_kwota->setValidator(walidator);

    form->addRow("Kierunek:", combo_kierunek);
    form->addRow("Waluta docelowa:", combo_waluta);
    form->addRow("Kwota:", pole_kwota);

    layout->addLayout(form);

    QPushButton* btn_oblicz = new QPushButton("Przelicz");
    connect(btn_oblicz, &QPushButton::clicked, this, &OknoWalut::przelicz);
    layout->addWidget(btn_oblicz);

    etykieta_wynik = new QLabel("Trwa \u0142\u0105czenie z baz\u0105 NBP...");
    etykieta_wynik->setObjectName("Wynik");
    etykieta_wynik->setAlignment(Qt::AlignCenter);
    layout->addWidget(etykieta_wynik);

    layout->addStretch();
}

void OknoWalut::aktualizuj_kursy(const QMap<QString, double>& kursy) {
    dostepne_kursy = kursy;

    combo_waluta->clear();
    combo_waluta->setEnabled(true);

    if (kursy.contains("EUR")) combo_waluta->addItem("EUR (Euro)");
    if (kursy.contains("USD")) combo_waluta->addItem("USD (Dolar ameryka\u0144ski)");
    if (kursy.contains("GBP")) combo_waluta->addItem("GBP (Funt szterling)");
    if (kursy.contains("CHF")) combo_waluta->addItem("CHF (Frank szwajcarski)");
    if (kursy.contains("CZK")) combo_waluta->addItem("CZK (Korona czeska)");

    combo_waluta->insertSeparator(combo_waluta->count());

    for (auto it = kursy.begin(); it != kursy.end(); ++it) {
        combo_waluta->addItem(it.key());
    }

    etykieta_wynik->setText("Pobrano najnowsze kursy. Gotowe!");
    etykieta_wynik->setStyleSheet("color: #A6ADC8; font-size: 14px;");
}

void OknoWalut::przelicz() {
    QString wpisana_kwota = pole_kwota->text();
    wpisana_kwota.replace(",", ".");
    double kwota = wpisana_kwota.toDouble();

    if (kwota <= 0) {
        etykieta_wynik->setText("Wpisz poprawn\u0105 kwot\u0119!");
        etykieta_wynik->setStyleSheet("color: #F38BA8; font-weight: bold; font-size: 16px;");
        return;
    }

    QString pelna_nazwa = combo_waluta->currentText();
    QString kod_waluty = pelna_nazwa.left(3);

    if (!dostepne_kursy.contains(kod_waluty)) {
        etykieta_wynik->setText("Poczekaj na pobranie kurs\u00f3w!");
        etykieta_wynik->setStyleSheet("color: #FAB387; font-weight: bold; font-size: 16px;");
        return;
    }

    double kurs = dostepne_kursy[kod_waluty];
    bool z_obcej_na_pln = (combo_kierunek->currentIndex() == 0);

    etykieta_wynik->setStyleSheet("color: #A6E3A1; font-weight: bold; font-size: 18px;");

    if (z_obcej_na_pln) {
        double wynik = kwota * kurs;
        etykieta_wynik->setText(QString("%1 %2 = %3 PLN\n\n(Oficjalny kurs NBP: %4)")
            .arg(kwota, 0, 'f', 2)
            .arg(kod_waluty)
            .arg(wynik, 0, 'f', 2)
            .arg(kurs, 0, 'f', 4));
    }
    else {
        double wynik = kwota / kurs;
        etykieta_wynik->setText(QString("%1 PLN = %2 %3\n\n(Oficjalny kurs NBP: %4)")
            .arg(kwota, 0, 'f', 2)
            .arg(wynik, 0, 'f', 2)
            .arg(kod_waluty)
            .arg(kurs, 0, 'f', 4));
    }
}