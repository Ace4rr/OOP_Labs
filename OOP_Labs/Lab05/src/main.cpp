#include <iostream>

#include "lab05/book.hpp"
#include "lab05/book_criterion.hpp"
#include "lab05/book_selection.hpp"
#include "lab05/book_tree.hpp"

int main() {
    {
        lab05::BookTree tree;

        tree.insert(lab05::Book("Master_and_Margarita", "Bulgakov", 1967, 480));
        tree.insert(lab05::Book("Dune", "Herbert", 1965, 650));
        tree.insert(lab05::Book("1984", "Orwell", 1949, 328));
        tree.insert(lab05::Book("Solaris", "Lem", 1961, 224));
        tree.insert(lab05::Book("Neuromancer", "Gibson", 1984, 320));
        tree.insert(lab05::Book("Three_Body_Problem", "Liu_Cixin", 2008, 400));

        std::cout << "Симметричный обход (все книги): ";
        tree.inOrder().print(std::cout);

        lab05::YearAndPagesCriterion criterion(1950, 2000, 300);
        lab05::BookSelection selected = tree.select(criterion);

        std::cout << "\nВыборка [1950, 2000) и страниц >= 300: ";
        selected.print(std::cout);

        std::cout << "\nУдаляем книгу 1965 года...\n";
        tree.remove(lab05::Book(1965));

        std::cout << "\nВыборка после удаления: ";
        selected.print(std::cout);
    }

    std::cout << "\nЖивых объектов Book после уничтожения дерева: " << lab05::Book::aliveCount()
              << '\n';

    return 0;
}
