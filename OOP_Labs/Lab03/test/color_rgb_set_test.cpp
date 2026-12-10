#include "lab03/color_rgb_set.hpp"

#include <gtest/gtest.h>
#include <sstream>
#include <utility>

namespace lab03 {
namespace {

TEST(ColorRGBTest, ValidationChecksChannelBounds) {
    EXPECT_TRUE((ColorRGB{0, 0, 0}).is_valid());
    EXPECT_TRUE((ColorRGB{255, 255, 255}).is_valid());
    EXPECT_TRUE((ColorRGB{12, 34, 56}).is_valid());

    EXPECT_FALSE((ColorRGB{-1, 0, 0}).is_valid());
    EXPECT_FALSE((ColorRGB{0, -5, 0}).is_valid());
    EXPECT_FALSE((ColorRGB{0, 0, -1}).is_valid());
    EXPECT_FALSE((ColorRGB{256, 0, 0}).is_valid());
    EXPECT_FALSE((ColorRGB{0, 256, 0}).is_valid());
    EXPECT_FALSE((ColorRGB{0, 0, 300}).is_valid());
}

TEST(ColorRGBTest, LexicographicalOrderAndOutput) {
    const ColorRGB a{10, 20, 30};
    const ColorRGB b{10, 20, 40};
    const ColorRGB c{10, 25, 0};
    const ColorRGB d{20, 0, 0};

    EXPECT_TRUE(a < b);
    EXPECT_TRUE(b < c);
    EXPECT_TRUE(c < d);
    EXPECT_FALSE(a < a);
    EXPECT_TRUE(a == (ColorRGB{10, 20, 30}));
    EXPECT_TRUE(a != b);

    std::ostringstream oss;
    oss << a;
    EXPECT_EQ(oss.str(), "(10, 20, 30)");
}

TEST(ColorRGBSetTest, EmptySetInitialState) {
    const ColorRGBSet set;

    EXPECT_EQ(set.size(), 0U);
    EXPECT_TRUE(set.empty());
    EXPECT_FALSE(set.contains(ColorRGB{0, 0, 0}));
    EXPECT_FALSE(set(ColorRGB{0, 0, 0}));

    std::ostringstream oss;
    oss << set;
    EXPECT_EQ(oss.str(), "{}");
}

TEST(ColorRGBSetTest, AddRejectsDuplicatesAndInvalidColors) {
    ColorRGBSet set;
    const ColorRGB color{100, 150, 200};

    EXPECT_TRUE(set.add(color));
    EXPECT_FALSE(set.add(color));
    EXPECT_FALSE(set.add(ColorRGB{-1, 10, 10}));
    EXPECT_FALSE(set.add(ColorRGB{10, 256, 10}));

    EXPECT_EQ(set.size(), 1U);
    EXPECT_FALSE(set.empty());
    EXPECT_TRUE(set.contains(color));
}

TEST(ColorRGBSetTest, RemoveExistingMissingAndPositions) {
    ColorRGBSet set;
    const ColorRGB c1{10, 0, 0};
    const ColorRGB c2{20, 0, 0};
    const ColorRGB c3{30, 0, 0};
    const ColorRGB missing{40, 0, 0};

    EXPECT_FALSE(set.remove(c1));

    ASSERT_TRUE(set.add(c3));
    ASSERT_TRUE(set.add(c1));
    ASSERT_TRUE(set.add(c2));

    EXPECT_FALSE(set.remove(missing));
    EXPECT_FALSE(set.remove(ColorRGB{-1, 0, 0}));
    EXPECT_TRUE(set.remove(c2));
    EXPECT_EQ(set.size(), 2U);
    EXPECT_FALSE(set.contains(c2));

    EXPECT_TRUE(set.remove(c3));
    EXPECT_TRUE(set.remove(c1));
    EXPECT_TRUE(set.empty());
}

TEST(ColorRGBSetTest, ContainsAndCallOperatorAgree) {
    ColorRGBSet set;
    const ColorRGB present{1, 2, 3};
    const ColorRGB absent{4, 5, 6};
    const ColorRGB invalid{300, 0, 0};

    ASSERT_TRUE(set.add(present));

    EXPECT_TRUE(set.contains(present));
    EXPECT_TRUE(set(present));
    EXPECT_FALSE(set.contains(absent));
    EXPECT_FALSE(set(absent));
    EXPECT_FALSE(set.contains(invalid));
    EXPECT_FALSE(set(invalid));
}

TEST(ColorRGBSetTest, CompoundAddAndRemoveChaining) {
    ColorRGBSet set;
    const ColorRGB c1{1, 2, 3};
    const ColorRGB c2{4, 5, 6};

    (set += c1) += c2;
    EXPECT_EQ(set.size(), 2U);
    EXPECT_TRUE(set.contains(c1));
    EXPECT_TRUE(set.contains(c2));

    (set -= c1) -= c2;
    EXPECT_TRUE(set.empty());
}

TEST(ColorRGBSetTest, CopyConstructorAndAssignmentAreIndependent) {
    ColorRGBSet original;
    const ColorRGB c1{10, 20, 30};
    const ColorRGB c2{40, 50, 60};
    const ColorRGB c3{70, 80, 90};

    ASSERT_TRUE(original.add(c1));
    ASSERT_TRUE(original.add(c2));

    ColorRGBSet copy(original);
    ASSERT_TRUE(copy.remove(c1));
    EXPECT_TRUE(original.contains(c1));
    EXPECT_FALSE(copy.contains(c1));

    ColorRGBSet assigned;
    ASSERT_TRUE(assigned.add(c3));
    assigned = original;
    ASSERT_TRUE(assigned.add(c3));
    EXPECT_FALSE(original.contains(c3));
    EXPECT_EQ(original.size(), 2U);

    ColorRGBSet& self_ref = assigned;
    assigned = self_ref;
    EXPECT_EQ(assigned.size(), 3U);

    const ColorRGBSet empty_src;
    const ColorRGBSet empty_copy(empty_src);
    EXPECT_TRUE(empty_copy.empty());
}

TEST(ColorRGBSetTest, MoveConstructorAndAssignmentLeaveSourceEmpty) {
    ColorRGBSet source;
    const ColorRGB c1{10, 20, 30};
    const ColorRGB c2{40, 50, 60};
    ASSERT_TRUE(source.add(c1));

    ColorRGBSet moved(std::move(source));
    EXPECT_TRUE(source.empty());
    EXPECT_TRUE(moved.contains(c1));
    EXPECT_TRUE(source.add(c2));

    ColorRGBSet destination;
    ASSERT_TRUE(destination.add(c2));
    destination = std::move(moved);
    EXPECT_TRUE(moved.empty());
    EXPECT_TRUE(destination.contains(c1));
    EXPECT_FALSE(destination.contains(c2));
    EXPECT_TRUE(moved.add(c2));

    ColorRGBSet& self_ref = destination;
    destination = std::move(self_ref);
    EXPECT_TRUE(destination.contains(c1));

    ColorRGBSet empty_src;
    ColorRGBSet moved_empty(std::move(empty_src));
    EXPECT_TRUE(empty_src.empty());
    EXPECT_TRUE(moved_empty.empty());
}

TEST(ColorRGBSetTest, SetOperationsUnionIntersectionDifferenceSymDiff) {
    ColorRGBSet a;
    ColorRGBSet b;
    const ColorRGB c1{10, 0, 0};
    const ColorRGB c2{20, 0, 0};
    const ColorRGB c3{30, 0, 0};
    const ColorRGB c4{40, 0, 0};

    ASSERT_TRUE(a.add(c3));
    ASSERT_TRUE(a.add(c1));
    ASSERT_TRUE(a.add(c2));

    ASSERT_TRUE(b.add(c4));
    ASSERT_TRUE(b.add(c2));

    const ColorRGBSet united = a | b;
    const ColorRGBSet common = a & b;
    const ColorRGBSet diff = a - b;
    const ColorRGBSet sym_diff = a ^ b;

    EXPECT_EQ(united.size(), 4U);
    EXPECT_TRUE(united.contains(c1));
    EXPECT_TRUE(united.contains(c2));
    EXPECT_TRUE(united.contains(c3));
    EXPECT_TRUE(united.contains(c4));

    EXPECT_EQ(common.size(), 1U);
    EXPECT_TRUE(common.contains(c2));

    EXPECT_EQ(diff.size(), 2U);
    EXPECT_TRUE(diff.contains(c1));
    EXPECT_TRUE(diff.contains(c3));

    EXPECT_EQ(sym_diff.size(), 3U);
    EXPECT_TRUE(sym_diff.contains(c1));
    EXPECT_FALSE(sym_diff.contains(c2));
    EXPECT_TRUE(sym_diff.contains(c3));
    EXPECT_TRUE(sym_diff.contains(c4));

    EXPECT_TRUE((a ^ a).empty());
    EXPECT_TRUE((a ^ ColorRGBSet{}) == a);
    EXPECT_EQ(a.size(), 3U);
    EXPECT_EQ(b.size(), 2U);
}

TEST(ColorRGBSetTest, EqualityIgnoresInsertionOrder) {
    ColorRGBSet first;
    ColorRGBSet same;
    ColorRGBSet different;
    const ColorRGB c1{1, 2, 3};
    const ColorRGB c2{4, 5, 6};
    const ColorRGB c3{7, 8, 9};

    ASSERT_TRUE(first.add(c1));
    ASSERT_TRUE(first.add(c2));
    ASSERT_TRUE(same.add(c2));
    ASSERT_TRUE(same.add(c1));
    ASSERT_TRUE(different.add(c1));
    ASSERT_TRUE(different.add(c3));

    EXPECT_TRUE(first == same);
    EXPECT_FALSE(first != same);
    EXPECT_FALSE(first == different);
    EXPECT_TRUE(first != different);
}

TEST(ColorRGBSetTest, OutputIsLexicographicallySorted) {
    ColorRGBSet set;
    ASSERT_TRUE(set.add(ColorRGB{200, 10, 5}));
    ASSERT_TRUE(set.add(ColorRGB{10, 20, 30}));
    ASSERT_TRUE(set.add(ColorRGB{10, 20, 5}));

    std::ostringstream oss;
    oss << set;
    EXPECT_EQ(oss.str(), "{ (10, 20, 5), (10, 20, 30), (200, 10, 5) }");
}

TEST(ColorRGBSetTest, StressThousandUniqueInsertionsAndRemovals) {
    ColorRGBSet set;

    for (int i = 999; i >= 0; --i) {
        const int r = (i / 256) % 256;
        const int g = (i / 16) % 16;
        const int b = i % 16;
        EXPECT_TRUE(set.add(ColorRGB{r, g, b}));
    }

    EXPECT_EQ(set.size(), 1000U);

    for (int i = 0; i < 1000; ++i) {
        const int r = (i / 256) % 256;
        const int g = (i / 16) % 16;
        const int b = i % 16;
        const ColorRGB c{r, g, b};
        EXPECT_TRUE(set.contains(c));
        EXPECT_FALSE(set.add(c));
    }

    EXPECT_EQ(set.size(), 1000U);

    for (int i = 0; i < 500; ++i) {
        const int r = (i / 256) % 256;
        const int g = (i / 16) % 16;
        const int b = i % 16;
        EXPECT_TRUE(set.remove(ColorRGB{r, g, b}));
    }

    EXPECT_EQ(set.size(), 500U);
}

}
}
