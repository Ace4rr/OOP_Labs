# Лабораторная работа 6: STL и принципы SOLID (Вариант 2 — Магазин «Уценка»)

**Кафедра 806 МАИ, ООП (семестр 1)**  
**Предметная область:** Магазин «Уценка»  
**Три таблицы:** товары (`std::map<int, Product>`), клиенты (`std::map<int, Client>`), заказы (`std::vector<std::unique_ptr<Order>>`), а также множество категорий (`std::set<std::string>`).  
**Основная сущность и виды:** `Order` $\to$ `RegularOrder` (обычный заказ), `DiscountOrder` (заказ со скидкой).  
**Критерии поиска:** `OrderFilter` $\to$ `DiscountFilter` (по скидке), `CategoryFilter` (по категории).

---

## Архитектура (SOLID, CQRS, Low Coupling)

* **SRP (Единственная ответственность):** сущности (`entities.hpp`), фильтры (`filters.hpp`), хранилище (`repository.hpp`), команды/запросы (`services.hpp`), реестры фабрик (`registries.hpp`) и консольное меню (`console_menu.hpp`) разделены по отдельным классам.
* **OCP (Открытость / Закрытость):**
  1. Новый вид заказа добавляется новым наследником `Order` + `OrderCreator` и регистрируется в `OrderRegistry` одной строкой в `main.cpp` — существующие классы и `ConsoleMenu` не меняются.
  2. Новый критерий поиска добавляется новым наследником `OrderFilter` + `OrderFilterCreator` и регистрируется в `FilterRegistry` одной строкой в `main.cpp`.
* **DIP (Инверсия зависимостей):** сервисы и меню зависят от абстракций `IStoreRepository`, `Order`, `OrderFilter`, `OrderCreator`, `OrderFilterCreator`. Все конкретные классы создаются и связываются только в `main.cpp`.
* **CQRS:** операции записи (`StoreCommandService`) отделены от операций чтения и аналитики (`StoreQueryService`, все методы `const`).

---

## Используемые контейнеры и алгоритмы STL

* `std::map<int, Product>` и `std::map<int, Client>` — быстрый поиск по ID за $O(\log n)$.
* `std::set<std::string>` — хранение уникальных категорий товаров в отсортированном виде.
* `std::vector<std::unique_ptr<Order>>` — полиморфная коллекция заказов.
* Алгоритмы STL: `std::find_if`, `std::remove_if` + `erase`, `std::for_each`, `std::count_if`, `std::accumulate`, `std::sort`.

---

## Сборка и запуск

```bash
cd Lab06
mkdir -p build && cd build
cmake ..
cmake --build .

./lab06_main
./lab_06_tests
```
