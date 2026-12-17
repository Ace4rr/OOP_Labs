#include "lab05/book_tree.hpp"

#include <utility>

namespace lab05 {

struct BookTree::Node final {
    std::shared_ptr<Book> value;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    explicit Node(std::shared_ptr<Book> book) : value(std::move(book)) {}
};

BookTree::BookTree() = default;
BookTree::~BookTree() = default;

BookTree::BookTree(BookTree&& other) noexcept
    : root_(std::move(other.root_)), size_(other.size_) {
    other.size_ = 0;
}

BookTree& BookTree::operator=(BookTree&& other) noexcept {
    if (this != &other) {
        root_ = std::move(other.root_);
        size_ = other.size_;
        other.size_ = 0;
    }
    return *this;
}

std::size_t BookTree::nodeHeight(const Node* node) {
    if (node == nullptr) {
        return 0;
    }
    std::size_t left_h = nodeHeight(node->left.get());
    std::size_t right_h = nodeHeight(node->right.get());
    if (left_h > right_h) {
        return 1 + left_h;
    }
    return 1 + right_h;
}

void BookTree::selectInOrder(const Node* node, const BookCriterion& criterion,
                             BookSelection& out) {
    if (node == nullptr) {
        return;
    }
    selectInOrder(node->left.get(), criterion, out);
    if (criterion.matches(*node->value)) {
        out.pushBack(node->value);
    }
    selectInOrder(node->right.get(), criterion, out);
}

void BookTree::collectReverseOrder(const Node* node, BookSelection& out) {
    if (node == nullptr) {
        return;
    }
    collectReverseOrder(node->right.get(), out);
    out.pushBack(node->value);
    collectReverseOrder(node->left.get(), out);
}

bool BookTree::insertNode(std::unique_ptr<Node>& node, const Book& book) {
    if (node == nullptr) {
        node = std::make_unique<Node>(std::make_shared<Book>(book));
        return true;
    }
    if (book < *node->value) {
        return insertNode(node->left, book);
    }
    if (*node->value < book) {
        return insertNode(node->right, book);
    }
    return false;
}

std::weak_ptr<const Book> BookTree::findNode(const Node* node, const Book& key_sample) {
    if (node == nullptr) {
        return std::weak_ptr<const Book>();
    }
    if (key_sample < *node->value) {
        return findNode(node->left.get(), key_sample);
    }
    if (*node->value < key_sample) {
        return findNode(node->right.get(), key_sample);
    }
    return node->value;
}

std::shared_ptr<Book> BookTree::extractMin(std::unique_ptr<Node>& node) {
    if (node->left == nullptr) {
        std::shared_ptr<Book> min_val = std::move(node->value);
        node = std::move(node->right);
        return min_val;
    }
    return extractMin(node->left);
}

bool BookTree::removeNode(std::unique_ptr<Node>& node, const Book& key_sample) {
    if (node == nullptr) {
        return false;
    }
    if (key_sample < *node->value) {
        return removeNode(node->left, key_sample);
    }
    if (*node->value < key_sample) {
        return removeNode(node->right, key_sample);
    }

    if (node->left == nullptr && node->right == nullptr) {
        node.reset();
    } else if (node->left == nullptr) {
        node = std::move(node->right);
    } else if (node->right == nullptr) {
        node = std::move(node->left);
    } else {
        node->value = extractMin(node->right);
    }
    return true;
}

bool BookTree::insert(const Book& book) {
    if (insertNode(root_, book)) {
        ++size_;
        return true;
    }
    return false;
}

std::weak_ptr<const Book> BookTree::find(const Book& key_sample) const {
    return findNode(root_.get(), key_sample);
}

bool BookTree::remove(const Book& key_sample) {
    if (removeNode(root_, key_sample)) {
        --size_;
        return true;
    }
    return false;
}

std::size_t BookTree::size() const {
    return size_;
}

std::size_t BookTree::height() const {
    return nodeHeight(root_.get());
}

BookSelection BookTree::select(const BookCriterion& criterion) const {
    BookSelection result;
    selectInOrder(root_.get(), criterion, result);
    return result;
}

BookSelection BookTree::inOrder() const {
    AllBooksCriterion all;
    return select(all);
}

BookSelection BookTree::reverseOrder() const {
    BookSelection result;
    collectReverseOrder(root_.get(), result);
    return result;
}

}
