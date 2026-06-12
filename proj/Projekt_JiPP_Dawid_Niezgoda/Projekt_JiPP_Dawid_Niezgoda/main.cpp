#include <QtWidgets/QApplication>
#include "interfejs_graficzny.hpp"
#include "menadzer_wydarzen.hpp"
#include <iostream>

int main(int argc, char* argv[]) {
    try {
        QApplication a(argc, argv);

        MenadzerWydarzen menadzer("baza_wydarzen.bin");

        // Uruchomienie okna Qt
        InterfejsGraficzny w(menadzer);
        w.show();
        int wynik = a.exec();

        menadzer.zapisz_stan();
        return wynik;

    }
    catch (const std::exception& ex) {
        std::cerr << "Blad krytyczny: " << ex.what() << "\n";
        return -1;
    }
}