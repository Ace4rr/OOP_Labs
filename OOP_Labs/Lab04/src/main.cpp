#include <iostream>

#include "lab04/body_collection.hpp"
#include "lab04/celestial_body.hpp"

int main() {
    lab04::BodyCollection system;

    system.add(new lab04::Star(1.989e30, 6.9634e8, 5778.0));
    system.add(new lab04::Planet(5.972e24, 6.371e6, 288.0));
    system.add(new lab04::Planet(6.39e23, 3.3895e6, 210.0));
    system.add(new lab04::Moon(7.342e22, 1.7374e6, 2360591.0, 2360591.0));

    std::cout << "Всего тел в коллекции: " << system.size() << '\n';

    for (std::size_t i = 0; i < system.size(); ++i) {
        const lab04::CelestialBody* body = system.at(i);
        std::cout << *body << '\n';

        if (const lab04::Star* star = dynamic_cast<const lab04::Star*>(body)) {
            std::cout << "  -> Спектральный класс: " << star->stellarClass() << '\n';
        } else if (const lab04::Planet* planet = dynamic_cast<const lab04::Planet*>(body)) {
            std::cout << "  -> Пригодна для жизни: " << (planet->isHabitable() ? "да" : "нет")
                      << '\n';
        } else if (const lab04::Moon* moon = dynamic_cast<const lab04::Moon*>(body)) {
            std::cout << "  -> Приливный захват: " << (moon->tidallyLocked() ? "да" : "нет")
                      << '\n';
        }
    }

    std::cout << "Суммарная метрика (g): " << system.totalMetric() << '\n';

    lab04::TypeCounts counts = system.countByType();
    std::cout << "Подсчёт по типам -> "
              << "Звёзд: " << counts.stars << ", "
              << "Планет: " << counts.planets << ", "
              << "Спутников: " << counts.moons << '\n';

    return 0;
}