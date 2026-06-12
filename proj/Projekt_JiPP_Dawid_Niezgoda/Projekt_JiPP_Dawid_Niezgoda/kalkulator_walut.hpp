#pragma once
#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMap>
#include <QString>

class KalkulatorWalut : public QObject {
    Q_OBJECT
public:
    explicit KalkulatorWalut(QObject* parent = nullptr);
    void pobierz_kursy();

signals:
    void kursy_pobrane(const QMap<QString, double>& kursy);

private slots:
    void odpowiedz_z_sieci(QNetworkReply* reply);

private:
    QNetworkAccessManager* menadzer_sieci;
};