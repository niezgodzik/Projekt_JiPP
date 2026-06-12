#pragma once
#include "API.h"
#include <exception>
#include <string>

// Klasa bazowa dla wszystkich wyjątków
class EXPORT_API WyjatekAplikacji : public std::exception {
protected:
    std::string wiadomosc_bledu;
public:
    explicit WyjatekAplikacji(const std::string& wiadomosc);
    const char* what() const noexcept override;
};

class EXPORT_API BladOdczytuPliku : public WyjatekAplikacji {
public:
    explicit BladOdczytuPliku(const std::string& sciezka_do_pliku);
};

// Wyjątek gdy plik .bin nie chce się otworzyć
class EXPORT_API BladLogikiCzasu : public WyjatekAplikacji {
public:
    explicit BladLogikiCzasu(const std::string& detale);
};