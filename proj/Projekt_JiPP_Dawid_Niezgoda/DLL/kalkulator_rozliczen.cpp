#include "kalkulator_rozliczen.hpp"
#include <cmath>
#include <algorithm>
#include <vector>

void KalkulatorRozliczen::dodaj_wydana_kwote(const std::string& osoba, double kwota) {
    wydatki_osob[osoba] += kwota;
}

void KalkulatorRozliczen::resetuj() {
    wydatki_osob.clear();
}

const std::map<std::string, double>& KalkulatorRozliczen::pobierz_wydatki() const {
    return wydatki_osob;
}

std::vector<Transakcja> KalkulatorRozliczen::optymalizuj_dlugi() {
    std::vector<Transakcja> transakcje;
    if (wydatki_osob.empty()) return transakcje;

    double suma = 0.0;
    for (const auto& para : wydatki_osob) {
        suma += para.second;
    }
    double srednia = suma / wydatki_osob.size();

    std::vector<std::pair<std::string, double>> do_oddania;
    std::vector<std::pair<std::string, double>> do_odebrania;

    for (const auto& para : wydatki_osob) {
        double bilans = para.second - srednia;
        if (bilans < -0.01) {
            do_oddania.push_back({ para.first, -bilans });
        }
        else if (bilans > 0.01) {
            do_odebrania.push_back({ para.first, bilans });
        }
    }

    size_t i = 0, j = 0;
    while (i < do_oddania.size() && j < do_odebrania.size()) {
        double m = std::min(do_oddania[i].second, do_odebrania[j].second);

        Transakcja t;
        t.od_kogo = do_oddania[i].first;
        t.do_kogo = do_odebrania[j].first;
        t.kwota = m;
        transakcje.push_back(t);

        do_oddania[i].second -= m;
        do_odebrania[j].second -= m;

        if (do_oddania[i].second < 0.01) i++;
        if (do_odebrania[j].second < 0.01) j++;
    }

    return transakcje;
}