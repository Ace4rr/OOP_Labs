#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "lab04/body_collection.hpp"
#include "lab04/celestial_body.hpp"

namespace lab04 {
namespace {

TEST(CelestialMetricTest, StarPlanetMoonMetrics) {
    Star star(1.0e11, 1.0, 5778.0);
    Planet planet(2.0e11, 2.0, 288.0);
    Moon moon(4.0e11, 2.0, 1000.0, 1000.0);

    EXPECT_NEAR(star.metric(), 6.674, CelestialBody::kEps);
    EXPECT_NEAR(planet.metric(), 3.337, CelestialBody::kEps);
    EXPECT_NEAR(moon.metric(), 6.674, CelestialBody::kEps);
}

TEST(CelestialSpecificTest, StarStellarClass) {
    EXPECT_STREQ(Star(1.0e11, 1.0, 35000.0).stellarClass(), "O");
    EXPECT_STREQ(Star(1.0e11, 1.0, 15000.0).stellarClass(), "B");
    EXPECT_STREQ(Star(1.0e11, 1.0, 8000.0).stellarClass(), "A");
    EXPECT_STREQ(Star(1.0e11, 1.0, 6500.0).stellarClass(), "F");
    EXPECT_STREQ(Star(1.0e11, 1.0, 5778.0).stellarClass(), "G");
    EXPECT_STREQ(Star(1.0e11, 1.0, 4000.0).stellarClass(), "K");
    EXPECT_STREQ(Star(1.0e11, 1.0, 3000.0).stellarClass(), "M");
}

TEST(CelestialSpecificTest, PlanetIsHabitable) {
    Planet earth(5.972e24, 6.371e6, 288.0);
    Planet cold_planet(5.972e24, 6.371e6, 150.0);
    Planet heavy_planet(1.0e12, 1.0, 290.0);

    EXPECT_TRUE(earth.isHabitable());
    EXPECT_FALSE(cold_planet.isHabitable());
    EXPECT_FALSE(heavy_planet.isHabitable());
}

TEST(CelestialSpecificTest, MoonTidallyLocked) {
    Moon locked(1.0e11, 1.0, 2360591.0, 2360591.0);
    Moon unlocked(1.0e11, 1.0, 2360591.0, 100000.0);

    EXPECT_TRUE(locked.tidallyLocked());
    EXPECT_FALSE(unlocked.tidallyLocked());
}

TEST(CelestialCastTest, DynamicCastCorrectType) {
    CelestialBody* body = new Star(1.0e11, 1.0, 5778.0);
    Star* star = dynamic_cast<Star*>(body);

    ASSERT_NE(star, nullptr);
    EXPECT_STREQ(star->stellarClass(), "G");

    delete body;
}

TEST(CelestialCastTest, DynamicCastWrongTypeReturnsNullptr) {
    CelestialBody* body = new Planet(1.0e11, 1.0, 290.0);

    EXPECT_EQ(dynamic_cast<Star*>(body), nullptr);
    EXPECT_EQ(dynamic_cast<Moon*>(body), nullptr);

    delete body;
}

TEST(CelestialOperatorsTest, StreamOutputContainsClassAndFields) {
    Star star(1.0e11, 1.0, 5778.0);
    std::ostringstream oss;
    oss << star;

    std::string text = oss.str();
    EXPECT_NE(text.find("Star:"), std::string::npos);
    EXPECT_NE(text.find("5778"), std::string::npos);
}

TEST(CelestialOperatorsTest, StreamInputGivesExpectedMetric) {
    Star star;
    std::istringstream iss("1e11 1.0 6000");
    iss >> star;

    EXPECT_NEAR(star.metric(), 6.674, CelestialBody::kEps);
    EXPECT_STREQ(star.stellarClass(), "F");
}

TEST(CelestialOperatorsTest, EqualityByMetric) {
    Star a(1.0e11, 1.0, 5778.0);
    Moon b(4.0e11, 2.0, 100.0, 100.0);
    Planet c(2.0e11, 2.0, 290.0);

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a == c);
}

TEST(CelestialOperatorsTest, CastToDoubleReturnsMetric) {
    Planet planet(1.0e11, 1.0, 290.0);
    double value = static_cast<double>(planet);

    EXPECT_NEAR(value, 6.674, CelestialBody::kEps);
}

TEST(BodyCollectionTest, TotalMetricAndCountByType) {
    BodyCollection col;
    col.add(new Star(1.0e11, 1.0, 5778.0));
    col.add(new Planet(2.0e11, 2.0, 288.0));
    col.add(new Planet(2.0e11, 2.0, 200.0));
    col.add(new Moon(4.0e11, 2.0, 500.0, 500.0));

    EXPECT_EQ(col.size(), 4);
    EXPECT_NEAR(col.totalMetric(), 6.674 + 3.337 + 3.337 + 6.674, CelestialBody::kEps);

    TypeCounts counts = col.countByType();
    EXPECT_EQ(counts.stars, 1);
    EXPECT_EQ(counts.planets, 2);
    EXPECT_EQ(counts.moons, 1);
}

TEST(BodyCollectionTest, CopyAndMoveRuleOfFive) {
    BodyCollection original;
    original.add(new Star(1.0e11, 1.0, 5778.0));
    original.add(new Moon(4.0e11, 2.0, 100.0, 100.0));

    BodyCollection copy(original);
    EXPECT_EQ(copy.size(), 2);
    EXPECT_NEAR(copy.totalMetric(), original.totalMetric(), CelestialBody::kEps);

    BodyCollection moved(std::move(copy));
    EXPECT_EQ(moved.size(), 2);
    EXPECT_EQ(copy.size(), 0);
}

TEST(EdgeCasesTest, NegativeSizesAndEmptyCollection) {
    Star bad_star(-10.0, 0.0, -500.0);
    EXPECT_NEAR(bad_star.metric(), 0.0, CelestialBody::kEps);
    EXPECT_NEAR(bad_star.temperature(), 0.0, CelestialBody::kEps);

    Moon bad_moon(1.0e11, 1.0, 0.0, 0.0);
    EXPECT_FALSE(bad_moon.tidallyLocked());

    BodyCollection empty;
    EXPECT_EQ(empty.size(), 0);
    EXPECT_NEAR(empty.totalMetric(), 0.0, CelestialBody::kEps);
    EXPECT_EQ(empty.at(0), nullptr);

    TypeCounts counts = empty.countByType();
    EXPECT_EQ(counts.stars, 0);
    EXPECT_EQ(counts.planets, 0);
    EXPECT_EQ(counts.moons, 0);
}

}  // namespace
}  // namespace lab04