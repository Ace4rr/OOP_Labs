#include "lab05/book_criterion.hpp"

namespace lab05 {

YearAndPagesCriterion::YearAndPagesCriterion(int lo_year, int hi_year, int min_pages)
    : lo_year_(lo_year), hi_year_(hi_year), min_pages_(min_pages) {}

bool YearAndPagesCriterion::matches(const Book& book) const {
    return book.year() >= lo_year_ && book.year() < hi_year_ && book.pages() >= min_pages_;
}

bool AllBooksCriterion::matches(const Book&) const {
    return true;
}

}
