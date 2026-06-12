#pragma once
#include "API.h"
#include <string>
#include <vector>
#include <memory>

class Wydarzenie;

class EXPORT_API BazaDanychBinarna {
private:
    std::string sciezka_pliku;
    void zapisz_prywatne(const std::vector<std::shared_ptr<Wydarzenie>>& wydarzenia) const;

public:
    explicit BazaDanychBinarna(const std::string& plik);
    std::vector<std::shared_ptr<Wydarzenie>> wczytaj_dane() const;

    friend class MenadzerWydarzen;
};