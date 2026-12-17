#pragma once

#include "lab05/book.hpp"

namespace lab05 {

class BookCriterion {
public:
    BookCriterion() = default;
    virtual ~BookCriterion() = default;
    BookCriterion(const BookCriterion&) = delete;
    BookCriterion& operator=(const BookCriterion&) = delete;

    virtual bool matches(const Book& book) const = 0;
};

class YearAndPagesCriterion final : public BookCriterion {
private:
    int lo_year_{0};
    int hi_year_{0};
    int min_pages_{0};

public:
    YearAndPagesCriterion(int lo_year, int hi_year, int min_pages);

    bool matches(const Book& book) const override;
};

class AllBooksCriterion final : public BookCriterion {
public:
    bool matches(const Book& book) const override;
};

}
