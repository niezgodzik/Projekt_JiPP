#pragma once
#include "API.h"
#include "wydarzenie.hpp"
#include <vector>
#include <memory>

enum class StanDnia {
    ZIELONY,
    POMARANCZOWY,
    CZERWONY
};

class EXPORT_API AnalizatorKalendarza {
public:
    StanDnia sprawdz_stan_dnia(const std::vector<std::shared_ptr<Wydarzenie>>& wydarzenia, std::chrono::system_clock::time_point data) const;
    StanDnia sprawdz_stan_wydarzenia(const std::vector<std::shared_ptr<Wydarzenie>>& wydarzenia, const std::shared_ptr<Wydarzenie>& sprawdzane) const;
};