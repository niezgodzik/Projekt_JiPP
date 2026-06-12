#include "kalkulator_walut.hpp"
#include <QNetworkRequest>
#include <QUrl>

KalkulatorWalut::KalkulatorWalut(QObject* parent) : QObject(parent) {
    menadzer_sieci = new QNetworkAccessManager(this);
    connect(menadzer_sieci, &QNetworkAccessManager::finished, this, &KalkulatorWalut::odpowiedz_z_sieci);
}

void KalkulatorWalut::pobierz_kursy() {
    QUrl url("https://api.nbp.pl/api/exchangerates/tables/a/?format=json");
    menadzer_sieci->get(QNetworkRequest(url));
}

void KalkulatorWalut::odpowiedz_z_sieci(QNetworkReply* reply) {
    if (reply->error() == QNetworkReply::NoError) {
        QByteArray dane = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(dane);
        QJsonArray tablica = doc.array();

        if (!tablica.isEmpty()) {
            QJsonObject obiekt = tablica[0].toObject();
            QJsonArray stawki = obiekt["rates"].toArray();

            QMap<QString, double> kursy;
            // Petla pobierajaca wszystkie dostepne waluty
            for (const QJsonValue& val : stawki) {
                QJsonObject rate = val.toObject();
                QString kod = rate["code"].toString();
                double mid = rate["mid"].toDouble();
                kursy.insert(kod, mid);
            }
            emit kursy_pobrane(kursy);
        }
    }
    reply->deleteLater();
}