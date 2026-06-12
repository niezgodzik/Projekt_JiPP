#pragma once
#include "API.h"
#include "wydarzenie.hpp"
#include "baza_danych_binarna.hpp"
#include <vector>
#include <memory>
#include <string>

class EXPORT_API MenadzerWydarzen {
private:
    // POLIMORFIZM: Kontener przechowuje wskaźniki na klasę bazową (Wydarzenie), ale w rzeczywistości
    // siedzą w nim obiekty klas pochodnych (Jednodniowe i Wielodniowe)
    std::vector<std::shared_ptr<Wydarzenie>> lista_wydarzen; //shared_ptr (SMART POINTER)
    BazaDanychBinarna baza_danych;

public:
    explicit MenadzerWydarzen(const std::string& plik_bazy);
    ~MenadzerWydarzen() = default;

    void dodaj_wydarzenie(std::shared_ptr<Wydarzenie> nowe_wydarzenie);
    void usun_wydarzenie(const std::string& nazwa);
    std::vector<std::shared_ptr<Wydarzenie>> pobierz_najblizsze() const;
    void zapisz_stan();

    size_t pobierz_liczbe_wydarzen() const { return lista_wydarzen.size(); }
    void edytuj_nazwe_wydarzenia(size_t indeks, const std::string& nowa_nazwa);
};