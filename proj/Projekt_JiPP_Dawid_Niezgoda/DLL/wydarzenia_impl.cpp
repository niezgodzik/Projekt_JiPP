#include "wydarzenie_jednodniowe.hpp"
#include "wydarzenie_wielodniowe.hpp"
#include "wyjatek_aplikacji.hpp"
#include <iostream>
#include <ctime>

// Wydarzenie Jednodniowe
WydarzenieJednodniowe::WydarzenieJednodniowe(const std::string& nazwa, std::chrono::system_clock::time_point start)
    : nazwa_wydarzenia(nazwa), czas_rozpoczecia(start), czas_zakonczenia(start) {
}

WydarzenieJednodniowe::WydarzenieJednodniowe(const std::string& nazwa, std::chrono::system_clock::time_point start, std::chrono::system_clock::time_point koniec)
    : nazwa_wydarzenia(nazwa), czas_rozpoczecia(start), czas_zakonczenia(koniec) {
    if (start > koniec) throw BladLogikiCzasu("Koniec musi byc pozniej lub o tej samej porze co start!");
}

std::string WydarzenieJednodniowe::pobierz_nazwe() const { return nazwa_wydarzenia; }
std::chrono::system_clock::time_point WydarzenieJednodniowe::pobierz_czas_rozpoczecia() const { return czas_rozpoczecia; }
std::chrono::system_clock::time_point WydarzenieJednodniowe::pobierz_czas_zakonczenia() const { return czas_zakonczenia; }

void WydarzenieJednodniowe::ustaw_nazwe(const std::string& nowa_nazwa) { nazwa_wydarzenia = nowa_nazwa; }
void WydarzenieJednodniowe::ustaw_czas_rozpoczecia(std::chrono::system_clock::time_point start) { czas_rozpoczecia = start; }
void WydarzenieJednodniowe::ustaw_czas_zakonczenia(std::chrono::system_clock::time_point koniec) { czas_zakonczenia = koniec; }

void WydarzenieJednodniowe::wyswietl_szczegoly() const {}

bool WydarzenieJednodniowe::pobierz_nastepny_cel(std::chrono::system_clock::time_point teraz, std::string& nazwa_celu, std::chrono::system_clock::time_point& czas_celu) const {
    if (teraz < czas_rozpoczecia) {
        nazwa_celu = "[S]" + nazwa_wydarzenia;
        czas_celu = czas_rozpoczecia;
        return true;
    }
    if (teraz >= czas_rozpoczecia && teraz <= czas_zakonczenia) {
        nazwa_celu = "[K]" + nazwa_wydarzenia;
        czas_celu = czas_zakonczenia;
        return true;
    }
    return false;
}

// Wydarzenie Wielodniowe
WydarzenieWielodniowe::WydarzenieWielodniowe(const std::string& nazwa, std::chrono::system_clock::time_point start, std::chrono::system_clock::time_point koniec)
    : WydarzenieJednodniowe(nazwa, start, koniec) {
}

void WydarzenieWielodniowe::dodaj_podwydarzenie(const std::string& nazwa, std::chrono::system_clock::time_point czas) {
    pod_wydarzenia.push_back({ nazwa, czas });
}

std::vector<PodWydarzenie> WydarzenieWielodniowe::pobierz_podwydarzenia() const {
    return pod_wydarzenia;
}

void WydarzenieWielodniowe::wyswietl_szczegoly() const {}

bool WydarzenieWielodniowe::pobierz_nastepny_cel(std::chrono::system_clock::time_point teraz, std::string& nazwa_celu, std::chrono::system_clock::time_point& czas_celu) const {
    if (teraz < czas_rozpoczecia) {
        nazwa_celu = "[S]" + nazwa_wydarzenia;
        czas_celu = czas_rozpoczecia;
        return true;
    }

    if (teraz >= czas_rozpoczecia && teraz <= czas_zakonczenia) {
        std::chrono::system_clock::time_point najblizszy_czas = std::chrono::system_clock::time_point::max();
        bool znaleziono_podwydarzenie = false;

        for (const auto& pw : pod_wydarzenia) {
            if (pw.czas > teraz && pw.czas < najblizszy_czas) {
                najblizszy_czas = pw.czas;
                nazwa_celu = "[S]" + pw.nazwa + " (" + nazwa_wydarzenia + ")";
                czas_celu = pw.czas;
                znaleziono_podwydarzenie = true;
            }
        }

        if (znaleziono_podwydarzenie) {
            return true;
        }

        nazwa_celu = "[K]" + nazwa_wydarzenia;
        czas_celu = czas_zakonczenia;
        return true;
    }

    return false;
}