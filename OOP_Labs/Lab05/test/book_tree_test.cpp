#include "lab05/book_tree.hpp"

#include <gtest/gtest.h>

#include <utility>

#include "lab05/book.hpp"
#include "lab05/book_criterion.hpp"
#include "lab05/book_selection.hpp"

namespace lab05 {
namespace {

TEST(BookTreeTest, InsertIncreasesSizeAndRejectsDuplicates) {
    BookTree tree;
    EXPECT_TRUE(tree.insert(Book("Dune", "Herbert", 1965, 650)));
    EXPECT_TRUE(tree.insert(Book("1984", "Orwell", 1949, 328)));
    EXPECT_EQ(tree.size(), 2);

    EXPECT_FALSE(tree.insert(Book("Other_Book", "Other_Author", 1965, 100)));
    EXPECT_EQ(tree.size(), 2);
}

TEST(BookTreeTest, FindByKeySampleReturnsActualRecord) {
    BookTree tree;
    tree.insert(Book("Dune", "Herbert", 1965, 650));

    std::weak_ptr<const Book> found = tree.find(Book(1965));
    std::shared_ptr<const Book> locked = found.lock();

    ASSERT_NE(locked, nullptr);
    EXPECT_EQ(locked->title(), "Dune");
    EXPECT_EQ(locked->author(), "Herbert");
    EXPECT_EQ(locked->year(), 1965);
    EXPECT_EQ(locked->pages(), 650);
}

TEST(BookTreeTest, FindMissingKeyReturnsEmptyWeakPtr) {
    BookTree tree;
    tree.insert(Book("Dune", "Herbert", 1965, 650));

    std::weak_ptr<const Book> missing = tree.find(Book(2000));
    EXPECT_TRUE(missing.expired());
    EXPECT_EQ(missing.lock(), nullptr);
}

TEST(BookTreeTest, FindRemovedKeyReturnsEmptyWeakPtr) {
    BookTree tree;
    tree.insert(Book("Dune", "Herbert", 1965, 650));
    EXPECT_TRUE(tree.remove(Book(1965)));

    std::weak_ptr<const Book> found = tree.find(Book(1965));
    EXPECT_TRUE(found.expired());
}

TEST(BookTreeTest, HeightEmptyLeafAndMultiLevel) {
    BookTree tree;
    EXPECT_EQ(tree.height(), 0);

    tree.insert(Book("A", "X", 1970, 200));
    EXPECT_EQ(tree.height(), 1);

    tree.insert(Book("B", "Y", 1950, 200));
    tree.insert(Book("C", "Z", 1990, 200));
    EXPECT_EQ(tree.height(), 2);

    tree.insert(Book("D", "W", 1940, 200));
    EXPECT_EQ(tree.height(), 3);
}

TEST(BookTreeTest, InOrderAscendingAndReverseOrderDescending) {
    BookTree tree;
    tree.insert(Book("C", "A", 1970, 100));
    tree.insert(Book("A", "A", 1950, 100));
    tree.insert(Book("D", "A", 1990, 100));
    tree.insert(Book("B", "A", 1960, 100));

    BookSelection asc = tree.inOrder();
    ASSERT_EQ(asc.size(), 4);
    EXPECT_EQ(asc.at(0).lock()->year(), 1950);
    EXPECT_EQ(asc.at(1).lock()->year(), 1960);
    EXPECT_EQ(asc.at(2).lock()->year(), 1970);
    EXPECT_EQ(asc.at(3).lock()->year(), 1990);

    BookSelection desc = tree.reverseOrder();
    ASSERT_EQ(desc.size(), 4);
    EXPECT_EQ(desc.at(0).lock()->year(), 1990);
    EXPECT_EQ(desc.at(1).lock()->year(), 1970);
    EXPECT_EQ(desc.at(2).lock()->year(), 1960);
    EXPECT_EQ(desc.at(3).lock()->year(), 1950);
}

TEST(BookTreeTest, RemoveLeafOneChildAndTwoChildrenPreservesBst) {
    BookTree tree;
    tree.insert(Book("Root", "A", 1970, 300));
    tree.insert(Book("Left", "A", 1950, 300));
    tree.insert(Book("Right", "A", 1990, 300));
    tree.insert(Book("LeftLeft", "A", 1940, 300));
    tree.insert(Book("RightLeft", "A", 1980, 300));
    tree.insert(Book("RightRight", "A", 2000, 300));

    EXPECT_TRUE(tree.remove(Book(1940)));
    EXPECT_EQ(tree.size(), 5);

    EXPECT_TRUE(tree.remove(Book(1950)));
    EXPECT_EQ(tree.size(), 4);

    EXPECT_TRUE(tree.remove(Book(1990)));
    EXPECT_EQ(tree.size(), 3);

    BookSelection asc = tree.inOrder();
    ASSERT_EQ(asc.size(), 3);
    EXPECT_EQ(asc.at(0).lock()->year(), 1970);
    EXPECT_EQ(asc.at(1).lock()->year(), 1980);
    EXPECT_EQ(asc.at(2).lock()->year(), 2000);
}

TEST(BookTreeTest, RemoveMissingKeyReturnsFalse) {
    BookTree tree;
    tree.insert(Book("Root", "A", 1970, 300));

    EXPECT_FALSE(tree.remove(Book(1999)));
    EXPECT_EQ(tree.size(), 1);
}

TEST(BookTreeTest, SelectByVariant4Criterion) {
    BookTree tree;
    tree.insert(Book("B1", "A", 1949, 400));
    tree.insert(Book("B2", "A", 1961, 224));
    tree.insert(Book("B3", "A", 1965, 650));
    tree.insert(Book("B4", "A", 1984, 320));
    tree.insert(Book("B5", "A", 2000, 500));

    YearAndPagesCriterion criterion(1950, 2000, 300);
    BookSelection sel = tree.select(criterion);

    ASSERT_EQ(sel.size(), 2);
    EXPECT_EQ(sel.at(0).lock()->year(), 1965);
    EXPECT_EQ(sel.at(1).lock()->year(), 1984);
}

TEST(BookTreeTest, SelectWithNoMatchesReturnsEmpty) {
    BookTree tree;
    tree.insert(Book("B1", "A", 1949, 100));

    YearAndPagesCriterion criterion(1950, 2000, 300);
    BookSelection sel = tree.select(criterion);

    EXPECT_TRUE(sel.empty());
    EXPECT_EQ(sel.size(), 0);
}

TEST(BookTreeTest, TwoDifferentCriteriaGiveDifferentSelections) {
    BookTree tree;
    tree.insert(Book("B1", "A", 1949, 100));
    tree.insert(Book("B2", "A", 1965, 650));

    YearAndPagesCriterion filtered(1950, 2000, 300);
    AllBooksCriterion all;

    EXPECT_EQ(tree.select(filtered).size(), 1);
    EXPECT_EQ(tree.select(all).size(), 2);
}

TEST(BookTreeTest, SelectDoesNotModifyTree) {
    BookTree tree;
    tree.insert(Book("B1", "A", 1965, 650));
    tree.insert(Book("B2", "A", 1949, 328));

    std::size_t size_before = tree.size();
    std::size_t height_before = tree.height();

    YearAndPagesCriterion criterion(1950, 2000, 300);
    BookSelection sel = tree.select(criterion);
    EXPECT_EQ(sel.size(), 1);

    EXPECT_EQ(tree.size(), size_before);
    EXPECT_EQ(tree.height(), height_before);
}

TEST(BookSelectionTest, CopyIsIndependentAndExpiresTogether) {
    BookTree tree;
    tree.insert(Book("B1", "A", 1965, 650));
    tree.insert(Book("B2", "A", 1984, 320));

    AllBooksCriterion all;
    BookSelection s1 = tree.select(all);
    BookSelection s2(s1);

    ASSERT_EQ(s1.size(), 2);
    ASSERT_EQ(s2.size(), 2);

    tree.remove(Book(1965));

    EXPECT_TRUE(s1.at(0).expired());
    EXPECT_TRUE(s2.at(0).expired());
    EXPECT_FALSE(s1.at(1).expired());
    EXPECT_FALSE(s2.at(1).expired());
}

TEST(BookSelectionTest, MoveLeavesSourceEmpty) {
    BookTree tree;
    tree.insert(Book("B1", "A", 1965, 650));

    AllBooksCriterion all;
    BookSelection s1 = tree.select(all);
    BookSelection s2(std::move(s1));

    EXPECT_EQ(s1.size(), 0);
    EXPECT_TRUE(s1.empty());
    ASSERT_EQ(s2.size(), 1);
    EXPECT_EQ(s2.at(0).lock()->year(), 1965);
}

TEST(BookTreeTest, MoveTreeLeavesSourceEmpty) {
    BookTree t1;
    t1.insert(Book("B1", "A", 1965, 650));
    t1.insert(Book("B2", "A", 1984, 320));

    BookTree t2(std::move(t1));

    EXPECT_EQ(t1.size(), 0);
    EXPECT_EQ(t1.height(), 0);
    EXPECT_EQ(t2.size(), 2);
    EXPECT_FALSE(t2.find(Book(1965)).expired());
}

TEST(BookTreeTest, SelectionKeepsSizeAndLinkExpiresAfterRemove) {
    BookTree tree;
    tree.insert(Book("B1", "A", 1965, 650));
    tree.insert(Book("B2", "A", 1984, 320));

    YearAndPagesCriterion criterion(1950, 2000, 300);
    BookSelection sel = tree.select(criterion);
    ASSERT_EQ(sel.size(), 2);

    tree.remove(Book(1965));

    EXPECT_EQ(sel.size(), 2);
    EXPECT_EQ(sel.at(0).lock(), nullptr);
    EXPECT_NE(sel.at(1).lock(), nullptr);
}

TEST(BookLifecycleTest, AliveCountReturnsToZero) {
    {
        BookTree tree;
        tree.insert(Book("B1", "A", 1965, 650));
        tree.insert(Book("B2", "A", 1984, 320));
        tree.insert(Book("B3", "A", 1949, 328));
        EXPECT_EQ(Book::aliveCount(), 3);

        tree.remove(Book(1984));
        EXPECT_EQ(Book::aliveCount(), 2);
    }
    EXPECT_EQ(Book::aliveCount(), 0);
}

}
}
