#include "baza_danych_binarna.hpp"
#include "wyjatek_aplikacji.hpp"
#include "wydarzenie_jednodniowe.hpp"
#include "wydarzenie_wielodniowe.hpp"
#include <fstream>
#include <iostream>
#include <chrono>

const uint32_t SYGNATURA_BAZY = 0xABCDEF02;

// FUNKCJE POMOCNICZE DO BINARNEGO ZAPISU I ODCZYTU
void pisz_string(std::ostream& os, const std::string& str) {
    size_t size = str.size();
    os.write(reinterpret_cast<const char*>(&size), sizeof(size));
    if (size > 0) os.write(str.c_str(), size);
}

std::string czytaj_string(std::istream& is) {
    size_t size = 0;
    is.read(reinterpret_cast<char*>(&size), sizeof(size));
    if (size == 0) return "";

    std::string str(size, '\0');
    is.read(&str[0], size);
    return str;
}

void pisz_czas(std::ostream& os, std::chrono::system_clock::time_point tp) {
    time_t t = std::chrono::system_clock::to_time_t(tp);
    os.write(reinterpret_cast<const char*>(&t), sizeof(t));
}

std::chrono::system_clock::time_point czytaj_czas(std::istream& is) {
    time_t t;
    is.read(reinterpret_cast<char*>(&t), sizeof(t));
    return std::chrono::system_clock::from_time_t(t);
}

BazaDanychBinarna::BazaDanychBinarna(const std::string& plik) : sciezka_pliku(plik) {}

void BazaDanychBinarna::zapisz_prywatne(const std::vector<std::shared_ptr<Wydarzenie>>& wydarzenia) const {
    std::ofstream plik(sciezka_pliku, std::ios::binary | std::ios::trunc);
    if (!plik.is_open()) {
        throw BladOdczytuPliku(sciezka_pliku);
    }

    plik.write(reinterpret_cast<const char*>(&SYGNATURA_BAZY), sizeof(SYGNATURA_BAZY));

    size_t ilosc = wydarzenia.size();
    plik.write(reinterpret_cast<const char*>(&ilosc), sizeof(ilosc));

    for (const auto& w : wydarzenia) {
        auto wielodniowe = std::dynamic_pointer_cast<WydarzenieWielodniowe>(w);
        int typ_wydarzenia = wielodniowe ? 1 : 0;

        plik.write(reinterpret_cast<const char*>(&typ_wydarzenia), sizeof(typ_wydarzenia));

        pisz_string(plik, w->pobierz_nazwe());
        pisz_czas(plik, w->pobierz_czas_rozpoczecia());
        pisz_czas(plik, w->pobierz_czas_zakonczenia());

        if (typ_wydarzenia == 1) {
            auto podwydarzenia = wielodniowe->pobierz_podwydarzenia();
            size_t pod_ilosc = podwydarzenia.size();
            plik.write(reinterpret_cast<const char*>(&pod_ilosc), sizeof(pod_ilosc));

            for (const auto& p : podwydarzenia) {
                pisz_string(plik, p.nazwa);
                pisz_czas(plik, p.czas);
            }
        }
    }

    plik.close();
    std::cout << "Pomyslnie zapisano binarnie " << ilosc << " wydarzen.\n";
}

std::vector<std::shared_ptr<Wydarzenie>> BazaDanychBinarna::wczytaj_dane() const {
    std::vector<std::shared_ptr<Wydarzenie>> wynik;
    std::ifstream plik(sciezka_pliku, std::ios::binary);
    if (!plik.is_open()) {
        return wynik;
    }

    uint32_t sygnatura_odczytana = 0;
    if (!plik.read(reinterpret_cast<char*>(&sygnatura_odczytana), sizeof(sygnatura_odczytana)) || sygnatura_odczytana != SYGNATURA_BAZY) {
        std::cout << "Wykryto stary lub uszkodzony plik bazy! Zaczynam od nowa.\n";
        plik.close();
        return wynik;
    }

    size_t ilosc = 0;
    if (!plik.read(reinterpret_cast<char*>(&ilosc), sizeof(ilosc))) {
        return wynik;
    }

    for (size_t i = 0; i < ilosc; ++i) {
        int typ_wydarzenia = 0;
        plik.read(reinterpret_cast<char*>(&typ_wydarzenia), sizeof(typ_wydarzenia));

        std::string nazwa = czytaj_string(plik);
        auto start = czytaj_czas(plik);
        auto koniec = czytaj_czas(plik);

        if (typ_wydarzenia == 1) {
            auto w = std::make_shared<WydarzenieWielodniowe>(nazwa, start, koniec);

            size_t pod_ilosc = 0;
            plik.read(reinterpret_cast<char*>(&pod_ilosc), sizeof(pod_ilosc));
            for (size_t p = 0; p < pod_ilosc; ++p) {
                std::string p_nazwa = czytaj_string(plik);
                auto p_czas = czytaj_czas(plik);
                w->dodaj_podwydarzenie(p_nazwa, p_czas);
            }
            wynik.push_back(w);
        }
        else {
            auto w = std::make_shared<WydarzenieJednodniowe>(nazwa, start, koniec);
            wynik.push_back(w);
        }
    }

    plik.close();
    std::cout << "Wczytano binarnie " << wynik.size() << " wydarzen.\n";
    return wynik;
}