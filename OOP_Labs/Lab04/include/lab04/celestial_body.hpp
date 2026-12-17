#pragma once
#include <cstddef>
#include <istream>
#include <ostream>

namespace lab04{

class CelestialBody{
    protected:
        double mass_{0.0};
        double radius_{0.0};

    public:
        static constexpr double kG=6.674e-11;
        static constexpr double kEps=1e-6;
        CelestialBody()=default;
        CelestialBody(double mass, double radius);
        virtual ~CelestialBody()=default;
        double mass() const;
        double radius() const;

        virtual double metric() const;
        virtual void print(std::ostream& os) const=0;
        virtual void read(std::istream& is)=0;
        virtual CelestialBody* clone() const = 0;

        explicit operator double() const;
        bool operator==(const CelestialBody& other) const;  
};
        
    class Star final:public CelestialBody{
        private:
            double temperature_{0.0};
        public:
            Star()=default;
            Star(double mass,double radius,double temperature);
            double temperature() const;
            const char* stellarClass() const;
            void print(std::ostream& os)const override;
            void read(std::istream& is) override;
            CelestialBody* clone() const override;
    };
    class Planet final:public CelestialBody{
        private:
            double temperature_{0.0};
        public:
            Planet()=default;
            Planet(double mass,double radius,double temperature);
            double temperature() const;
            bool isHabitable() const;
            void print(std::ostream& os)const override;
            void read(std::istream& is) override;
            CelestialBody* clone() const override;
    };
    class Moon final:public CelestialBody{
        private:
            double t_orbit_{0.0};
            double t_rot_{0.0};
        public:
            Moon()=default;
            Moon(double mass, double radius, double t_orbit, double t_rot);
            double orbitPeriod() const;
            double rotationPeriod() const;
            bool tidallyLocked() const;
            void print(std::ostream& os) const override;
            void read(std::istream& is) override;
            CelestialBody* clone() const override;
};
std::ostream& operator<<(std::ostream& os, const CelestialBody& body);
std::istream& operator>>(std::istream& is, CelestialBody& body);
}


