#pragma once
#include "API.h"
#include "wydarzenie.hpp"

class EXPORT_API WydarzenieJednodniowe : public Wydarzenie {
protected:
    std::string nazwa_wydarzenia;
    std::chrono::system_clock::time_point czas_rozpoczecia;
    std::chrono::system_clock::time_point czas_zakonczenia;

public:
    WydarzenieJednodniowe(const std::string& nazwa, std::chrono::system_clock::time_point start);
    WydarzenieJednodniowe(const std::string& nazwa, std::chrono::system_clock::time_point start, std::chrono::system_clock::time_point koniec);

    std::string pobierz_nazwe() const override;
    std::chrono::system_clock::time_point pobierz_czas_rozpoczecia() const override;
    std::chrono::system_clock::time_point pobierz_czas_zakonczenia() const override;
    void wyswietl_szczegoly() const override;

    bool pobierz_nastepny_cel(std::chrono::system_clock::time_point teraz, std::string& nazwa_celu, std::chrono::system_clock::time_point& czas_celu) const override;

    void ustaw_nazwe(const std::string& nowa_nazwa) override;
    void ustaw_czas_rozpoczecia(std::chrono::system_clock::time_point start) override;
    void ustaw_czas_zakonczenia(std::chrono::system_clock::time_point koniec) override;
};