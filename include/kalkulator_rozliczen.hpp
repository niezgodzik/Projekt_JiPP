#pragma once
#include "API.h"
#include <string>
#include <vector>
#include <map>

struct EXPORT_API Transakcja {
    std::string od_kogo;
    std::string do_kogo;
    double kwota = 0.0;
};

class EXPORT_API KalkulatorRozliczen {
private:
    std::map<std::string, double> wydatki_osob;

public:
    KalkulatorRozliczen() = default;

    void dodaj_wydana_kwote(const std::string& osoba, double kwota);
    std::vector<Transakcja> optymalizuj_dlugi();
    void resetuj();

    const std::map<std::string, double>& pobierz_wydatki() const;
};