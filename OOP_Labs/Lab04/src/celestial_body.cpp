#include "lab04/celestial_body.hpp"

#include <cmath>

namespace lab04 {

CelestialBody::CelestialBody(double mass, double radius)
    : mass_(mass > 0.0 ? mass : 0.0), radius_(radius > 0.0 ? radius : 0.0) {}

double CelestialBody::mass() const {
    return mass_;
}

double CelestialBody::radius() const {
    return radius_;
}

double CelestialBody::metric() const {
    if (mass_ <= 0.0 || radius_ <= 0.0) {
        return 0.0;
    }
    return kG * mass_ / (radius_ * radius_);
}

CelestialBody::operator double() const {
    return metric();
}

bool CelestialBody::operator==(const CelestialBody& other) const {
    return std::abs(metric() - other.metric()) < kEps;
}

std::ostream& operator<<(std::ostream& os, const CelestialBody& body) {
    body.print(os);
    return os;
}

std::istream& operator>>(std::istream& is, CelestialBody& body) {
    body.read(is);
    return is;
}

Star::Star(double mass, double radius, double temperature)
    : CelestialBody(mass, radius), temperature_(temperature > 0.0 ? temperature : 0.0) {}

double Star::temperature() const {
    return temperature_;
}

const char* Star::stellarClass() const {
    if (temperature_ >= 30000.0) {
        return "O";
    }
    if (temperature_ >= 10000.0) {
        return "B";
    }
    if (temperature_ >= 7500.0) {
        return "A";
    }
    if (temperature_ >= 6000.0) {
        return "F";
    }
    if (temperature_ >= 5200.0) {
        return "G";
    }
    if (temperature_ >= 3700.0) {
        return "K";
    }
    return "M";
}

void Star::print(std::ostream& os) const {
    os << "Star: M=" << mass_ << " kg R=" << radius_ << " m T=" << temperature_
       << " K g=" << metric();
}

void Star::read(std::istream& is) {
    double m = 0.0;
    double r = 0.0;
    double t = 0.0;
    if (is >> m >> r >> t) {
        mass_ = m > 0.0 ? m : 0.0;
        radius_ = r > 0.0 ? r : 0.0;
        temperature_ = t > 0.0 ? t : 0.0;
    }
}

CelestialBody* Star::clone() const {
    return new Star(*this);
}

Planet::Planet(double mass, double radius, double temperature)
    : CelestialBody(mass, radius), temperature_(temperature > 0.0 ? temperature : 0.0) {}

double Planet::temperature() const {
    return temperature_;
}

bool Planet::isHabitable() const {
    double g = metric();
    return std::abs(temperature_ - 290.0) < 60.0 && g >= 5.0 && g <= 15.0;
}

void Planet::print(std::ostream& os) const {
    os << "Planet: M=" << mass_ << " kg R=" << radius_ << " m T=" << temperature_
       << " K g=" << metric();
}

void Planet::read(std::istream& is) {
    double m = 0.0;
    double r = 0.0;
    double t = 0.0;
    if (is >> m >> r >> t) {
        mass_ = m > 0.0 ? m : 0.0;
        radius_ = r > 0.0 ? r : 0.0;
        temperature_ = t > 0.0 ? t : 0.0;
    }
}

CelestialBody* Planet::clone() const {
    return new Planet(*this);
}

Moon::Moon(double mass, double radius, double t_orbit, double t_rot)
    : CelestialBody(mass, radius),
      t_orbit_(t_orbit > 0.0 ? t_orbit : 0.0),
      t_rot_(t_rot > 0.0 ? t_rot : 0.0) {}

double Moon::orbitPeriod() const {
    return t_orbit_;
}

double Moon::rotationPeriod() const {
    return t_rot_;
}

bool Moon::tidallyLocked() const {
    if (t_orbit_ <= 0.0) {
        return false;
    }
    return std::abs(t_orbit_ - t_rot_) < kEps * t_orbit_;
}

void Moon::print(std::ostream& os) const {
    os << "Moon: M=" << mass_ << " kg R=" << radius_ << " m T_orbit=" << t_orbit_
       << " s T_rot=" << t_rot_ << " s g=" << metric();
}

void Moon::read(std::istream& is) {
    double m = 0.0;
    double r = 0.0;
    double to = 0.0;
    double tr = 0.0;
    if (is >> m >> r >> to >> tr) {
        mass_ = m > 0.0 ? m : 0.0;
        radius_ = r > 0.0 ? r : 0.0;
        t_orbit_ = to > 0.0 ? to : 0.0;
        t_rot_ = tr > 0.0 ? tr : 0.0;
    }
}

CelestialBody* Moon::clone() const {
    return new Moon(*this);
}

}  // namespace lab04
