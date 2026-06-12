#pragma once
#include "API.h"
#include "wydarzenie_jednodniowe.hpp"
#include <vector>
#include <string>

struct EXPORT_API PodWydarzenie {
    std::string nazwa;
    std::chrono::system_clock::time_point czas;
};

class EXPORT_API WydarzenieWielodniowe : public WydarzenieJednodniowe {
private:
    std::vector<PodWydarzenie> pod_wydarzenia;

public:
    WydarzenieWielodniowe(const std::string& nazwa,
        std::chrono::system_clock::time_point start,
        std::chrono::system_clock::time_point koniec);

    void dodaj_podwydarzenie(const std::string& nazwa, std::chrono::system_clock::time_point czas);
    std::vector<PodWydarzenie> pobierz_podwydarzenia() const;

    bool pobierz_nastepny_cel(std::chrono::system_clock::time_point teraz, std::string& nazwa_celu, std::chrono::system_clock::time_point& czas_celu) const override;
    void wyswietl_szczegoly() const override;
};