#include "wyjatek_aplikacji.hpp"

WyjatekAplikacji::WyjatekAplikacji(const std::string& wiadomosc) : wiadomosc_bledu(wiadomosc) {}

const char* WyjatekAplikacji::what() const noexcept {
    return wiadomosc_bledu.c_str();
}

BladOdczytuPliku::BladOdczytuPliku(const std::string& sciezka_do_pliku)
    : WyjatekAplikacji("Nie udalo sie otworzyc pliku binarnego: " + sciezka_do_pliku) {
}

BladLogikiCzasu::BladLogikiCzasu(const std::string& detale)
    : WyjatekAplikacji("Blad logiki czasu: " + detale) {
}