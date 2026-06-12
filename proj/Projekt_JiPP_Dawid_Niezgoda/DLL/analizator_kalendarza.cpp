#include "analizator_kalendarza.hpp"
#include <ctime>

// Funkcja pomocnicza: Konwertuje punkt w czasie na unikalny identyfikator dnia (YYYYMMDD)
long pobierz_id_dnia(std::chrono::system_clock::time_point tp) {
    time_t t = std::chrono::system_clock::to_time_t(tp);
    tm tm_czas; localtime_s(&tm_czas, &t);
    return (tm_czas.tm_year + 1900) * 10000 + (tm_czas.tm_mon + 1) * 100 + tm_czas.tm_mday;
}

// Sprawdza czy scisle godziny sie na siebie nakladaja (Czerwony konflikt)
bool czy_wydarzenia_sie_nakladaja(std::chrono::system_clock::time_point s1, std::chrono::system_clock::time_point k1,
    std::chrono::system_clock::time_point s2, std::chrono::system_clock::time_point k2) {
    return s1 < k2 && s2 < k1;
}

// Sprawdza czy dwa wydarzenia dziela ze soba choc jeden kalendarzowy dzien (Pomaranczowy konflikt)
bool czy_dziela_dzien(std::chrono::system_clock::time_point s1, std::chrono::system_clock::time_point k1,
    std::chrono::system_clock::time_point s2, std::chrono::system_clock::time_point k2) {
    long d_s1 = pobierz_id_dnia(s1);
    long d_k1 = pobierz_id_dnia(k1);
    long d_s2 = pobierz_id_dnia(s2);
    long d_k2 = pobierz_id_dnia(k2);

    // Srawdzenie nakladania sie przedzialow w dniach [d_s1, d_k1] i [d_s2, d_k2]
    return d_s1 <= d_k2 && d_s2 <= d_k1;
}

StanDnia AnalizatorKalendarza::sprawdz_stan_dnia(const std::vector<std::shared_ptr<Wydarzenie>>& wydarzenia, std::chrono::system_clock::time_point data) const {
    long id_dnia = pobierz_id_dnia(data);

    std::vector<std::shared_ptr<Wydarzenie>> wydarzenia_w_dniu;
    for (const auto& w : wydarzenia) {
        long w_s = pobierz_id_dnia(w->pobierz_czas_rozpoczecia());
        long w_k = pobierz_id_dnia(w->pobierz_czas_zakonczenia());
        if (id_dnia >= w_s && id_dnia <= w_k) {
            wydarzenia_w_dniu.push_back(w);
        }
    }

    if (wydarzenia_w_dniu.empty() || wydarzenia_w_dniu.size() == 1) return StanDnia::ZIELONY;

    for (size_t i = 0; i < wydarzenia_w_dniu.size(); ++i) {
        for (size_t j = i + 1; j < wydarzenia_w_dniu.size(); ++j) {
            if (czy_wydarzenia_sie_nakladaja(
                wydarzenia_w_dniu[i]->pobierz_czas_rozpoczecia(), wydarzenia_w_dniu[i]->pobierz_czas_zakonczenia(),
                wydarzenia_w_dniu[j]->pobierz_czas_rozpoczecia(), wydarzenia_w_dniu[j]->pobierz_czas_zakonczenia())) {
                return StanDnia::CZERWONY;
            }
        }
    }
    return StanDnia::POMARANCZOWY;
}

StanDnia AnalizatorKalendarza::sprawdz_stan_wydarzenia(const std::vector<std::shared_ptr<Wydarzenie>>& wydarzenia, const std::shared_ptr<Wydarzenie>& sprawdzane) const {
    bool ma_sasiadow_w_dniach = false;

    for (const auto& w : wydarzenia) {
        if (w == sprawdzane) continue;

        // Spotkanie wyklucza spotkanie
        if (czy_wydarzenia_sie_nakladaja(sprawdzane->pobierz_czas_rozpoczecia(), sprawdzane->pobierz_czas_zakonczenia(),
            w->pobierz_czas_rozpoczecia(), w->pobierz_czas_zakonczenia())) {
            return StanDnia::CZERWONY;
        }

        // Ten sam dzien
        if (czy_dziela_dzien(sprawdzane->pobierz_czas_rozpoczecia(), sprawdzane->pobierz_czas_zakonczenia(),
            w->pobierz_czas_rozpoczecia(), w->pobierz_czas_zakonczenia())) {
            ma_sasiadow_w_dniach = true;
        }
    }

    if (ma_sasiadow_w_dniach) return StanDnia::POMARANCZOWY;
    return StanDnia::ZIELONY;
}