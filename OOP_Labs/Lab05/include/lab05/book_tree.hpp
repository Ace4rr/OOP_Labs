#pragma once

#include <cstddef>
#include <memory>

#include "lab05/book.hpp"
#include "lab05/book_criterion.hpp"
#include "lab05/book_selection.hpp"

namespace lab05 {

class BookTree final {
private:
    struct Node;
    std::unique_ptr<Node> root_;
    std::size_t size_{0};

    static std::size_t nodeHeight(const Node* node);
    static void selectInOrder(const Node* node, const BookCriterion& criterion,
                              BookSelection& out);
    static void collectReverseOrder(const Node* node, BookSelection& out);
    static bool insertNode(std::unique_ptr<Node>& node, const Book& book);
    static std::weak_ptr<const Book> findNode(const Node* node, const Book& key_sample);
    static bool removeNode(std::unique_ptr<Node>& node, const Book& key_sample);
    static std::shared_ptr<Book> extractMin(std::unique_ptr<Node>& node);

public:
    BookTree();
    ~BookTree();

    BookTree(const BookTree&) = delete;
    BookTree& operator=(const BookTree&) = delete;

    BookTree(BookTree&& other) noexcept;
    BookTree& operator=(BookTree&& other) noexcept;

    bool insert(const Book& book);
    std::weak_ptr<const Book> find(const Book& key_sample) const;
    bool remove(const Book& key_sample);

    std::size_t size() const;
    std::size_t height() const;

    BookSelection select(const BookCriterion& criterion) const;
    BookSelection inOrder() const;
    BookSelection reverseOrder() const;
};

}
