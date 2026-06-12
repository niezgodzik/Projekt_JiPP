#pragma once
#include "API.h"
#include <string>
#include <chrono>

class EXPORT_API Wydarzenie {
protected:
    std::string nazwa;
    std::string data;

public:
    Wydarzenie() = default;
    Wydarzenie(const std::string& n, const std::string& d) : nazwa(n), data(d) {}
    virtual ~Wydarzenie() = default;

    // DEKLARACJA PRZYJAŹNI (Enkapsulacja)
    friend class MenadzerWydarzen;
    friend class BazaDanychBinarna;

    // FUNKCJE WIRTUALNE
    virtual std::string pobierz_nazwe() const { return nazwa; }

    virtual std::chrono::system_clock::time_point pobierz_czas_rozpoczecia() const = 0;
    virtual std::chrono::system_clock::time_point pobierz_czas_zakonczenia() const = 0;
    virtual void wyswietl_szczegoly() const = 0;

    virtual bool pobierz_nastepny_cel(std::chrono::system_clock::time_point teraz, std::string& nazwa_celu, std::chrono::system_clock::time_point& czas_celu) const = 0;

    virtual void ustaw_nazwe(const std::string& nowa_nazwa) { nazwa = nowa_nazwa; }
    virtual void ustaw_czas_rozpoczecia(std::chrono::system_clock::time_point start) = 0;
    virtual void ustaw_czas_zakonczenia(std::chrono::system_clock::time_point koniec) = 0;
};