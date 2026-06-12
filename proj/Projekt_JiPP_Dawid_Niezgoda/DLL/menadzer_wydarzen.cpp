#include "menadzer_wydarzen.hpp"
#include <algorithm>

MenadzerWydarzen::MenadzerWydarzen(const std::string& plik_bazy) : baza_danych(plik_bazy) {
    lista_wydarzen = baza_danych.wczytaj_dane();
}

// Przy dodawaniu: std::move, aby optymalnie przenieść własność wskaźnika
void MenadzerWydarzen::dodaj_wydarzenie(std::shared_ptr<Wydarzenie> nowe_wydarzenie) {
    lista_wydarzen.push_back(std::move(nowe_wydarzenie));
    zapisz_stan();
}

void MenadzerWydarzen::usun_wydarzenie(const std::string& nazwa) {
    lista_wydarzen.erase(std::remove_if(lista_wydarzen.begin(), lista_wydarzen.end(),
        [&nazwa](const std::shared_ptr<Wydarzenie>& w) { return w->pobierz_nazwe() == nazwa; }),
        lista_wydarzen.end());
    zapisz_stan();
}

std::vector<std::shared_ptr<Wydarzenie>> MenadzerWydarzen::pobierz_najblizsze() const {
    // Kopia wektora posortowana od najblizszego startu do najdalszego
    std::vector<std::shared_ptr<Wydarzenie>> posortowane = lista_wydarzen;
    std::sort(posortowane.begin(), posortowane.end(), [](const auto& a, const auto& b) {
        return a->pobierz_czas_rozpoczecia() < b->pobierz_czas_rozpoczecia();
        });
    return posortowane;
}

void MenadzerWydarzen::zapisz_stan() {
    baza_danych.zapisz_prywatne(lista_wydarzen);
}

// WYKORZYSTANIE PRZYJAŹNI
void MenadzerWydarzen::edytuj_nazwe_wydarzenia(size_t indeks, const std::string& nowa_nazwa) {
    if (indeks < lista_wydarzen.size()) {

        // Zmieniamy zmienną 'nazwa' bezpośrednio, mimo że w klasie Wydarzenie 
        // jest ona ukryta. Działa to tylko dzięki friend
        lista_wydarzen[indeks]->nazwa = nowa_nazwa;

        zapisz_stan();
    }
}