# Лабораторная работа №4. Обобщённое программирование: сортировка и контейнеры

**Вариант 7.** Язык: C++17 (шаблоны и STL).

| Задание | Что реализовано | Где |
| --- | --- | --- |
| 1. Сортировка | Сортировка Шелла и поразрядная LSD-сортировка (шаблоны функций) | `include/lab4/Sorting.h` |
| 2. Граф (вариант 2.1.7) | Шаблон `Graph<T>`: неориентированный граф, упорядоченные списки рёбер | `include/lab4/Graph.h`, `GraphExceptions.h` |

## Сборка, запуск, тесты

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/lab4_app                          # консольное меню
cd build && ctest --output-on-failure     # модульные тесты
```

Покрытие (нужен `gcovr`):

```bash
cmake -S . -B build-cov -DCMAKE_BUILD_TYPE=Debug -DLAB4_ENABLE_COVERAGE=ON
cmake --build build-cov --parallel && (cd build-cov && ctest)
gcovr -r . --filter 'include/' --filter 'cli/' --exclude 'cli/main.cpp' --print-summary
```

## Структура

| Путь | Назначение |
| --- | --- |
| `include/lab4/Sorting.h` | `shell_sort`, `lsd_radix_sort`, `IdentityKey` |
| `include/lab4/Graph.h` | шаблон класса `Graph<T>` и его итераторы |
| `include/lab4/GraphExceptions.h` | исключения графа |
| `include/lab4/Student.h` | пользовательский класс для демонстрации сортировки |
| `cli/` | консольное меню (сортировки, граф) |
| `tests/` | модульные тесты GoogleTest |

## Задание 1. Сортировка (Шелл + LSD radix)

Обе функции работают с диапазоном итераторов произвольного доступа, с любым контейнером (`std::vector`, `std::deque`,
`std::array`) и со встроенным массивом; для элементов любого типа - встроенного или пользовательского.

```cpp
std::vector<int> v = {5, -3, 9};
int array[] = {42, -7, 19};
lab4::shell_sort(v);                         // контейнер
lab4::shell_sort(array);                     // встроенный массив
lab4::shell_sort(v.begin(), v.end());        // диапазон итераторов
lab4::shell_sort(students, [](const Student& a, const Student& b) { return a.score() > b.score(); });
lab4::lsd_radix_sort(v);                     // ключ по умолчанию - сам элемент
lab4::lsd_radix_sort(students, [](const Student& s) { return s.balance(); });  // ключ-функтор
```

- **Сортировка Шелла**: вставки с убывающим шагом по последовательности Кнута (…, 40, 13, 4, 1). Сравнение задаётся
  функтором (по умолчанию `std::less<>`).
- **LSD radix**: устойчивая сортировка подсчётом по байтам ключа от младшего к старшему. Ключ - целое число любой
  ширины (знаковое или беззнаковое: знаковый бит инвертируется, чтобы сохранить порядок); для пользовательских типов
  ключ задаётся функтором или лямбдой. Для ключей не целого типа компиляция остановится на `static_assert`.
- Пользовательский класс для демонстрации - `Student` (имя, номер, балл, баланс, который может быть отрицательным).

## Задание 2. Граф, вариант 2.1.7 (неориентированный, упорядоченные списки рёбер)

`lab4::Graph<T>` - один параметр типа `T` (значение в вершине). Вершины идентифицируются устойчивыми номерами
`vertex_id`, рёбра - парами `edge_type = std::pair<vertex_id, vertex_id>` (меньший номер первым). Внутри рёбра лежат в
одном отсортированном списке; наружу представление не раскрывается. Петли и кратные рёбра запрещены.

Определения: **степень вершины** - число инцидентных ей рёбер; **степень ребра** - число рёбер, смежных с ним
(имеющих общую вершину), `deg(u) + deg(v) - 2`.

### Где находятся требования

| Требование | Где |
| --- | --- |
| Параметр обобщённого типа | `template <typename T> class Graph` |
| Публичные псевдонимы типов | `value_type`, `size_type`, `difference_type`, `reference`, `const_reference`, `pointer`, `const_pointer`, `vertex_id`, `edge_type`, `*_iterator` |
| Конструктор по умолчанию | `Graph() = default;` |
| Конструктор копирования | `Graph(const Graph&)` |
| Деструктор | `~Graph() = default;` (ресурсами владеют `std::map` и `std::vector`) |
| `empty`, `clear` | `empty()`, `clear()` |
| Присваивание копированием | `operator=(const Graph&)` (через копию и `swap`) |
| `==`, `!=`, `>`, `<`, `>=`, `<=` | дружественные операторы в конце класса |
| Доступ к элементам | `at(id)`, `find_vertex`, `find_edge`, итераторы |
| Добавление | `add_vertex`, `add_edge` |
| Удаление | `remove_vertex`, `remove_edge`, `erase_vertex(it)`, `erase_edge(it)` |
| Текстовое представление через итераторы и `std::for_each` | `operator<<` после класса |
| Исключения | `GraphExceptions.h`: `VertexNotFoundException`, `EdgeNotFoundException`, `DuplicateEdgeException`, `SelfLoopException`, `InvalidIteratorException` (база - `GraphException`) |

### Операции варианта

| Операция | Метод |
| --- | --- |
| Присутствие вершины / ребра | `has_vertex(id)`, `has_edge(a, b)` |
| Число вершин / рёбер | `vertex_count()`, `edge_count()` |
| Степень вершины / ребра | `degree(id)` и `degree(it)`, `edge_degree(a, b)` и `edge_degree(it)` |
| Добавление / удаление вершины и ребра | `add_vertex`, `add_edge`, `remove_vertex`, `remove_edge` |
| Удаление по итератору | `erase_vertex(const_vertex_iterator)`, `erase_edge(const_edge_iterator)` |

### Итераторы (все двунаправленные)

Для каждого вида есть обычная, константная (`const_*`), обратная (`reverse_*`) и константная обратная
(`const_reverse_*`) модификации. Обратные построены на `std::reverse_iterator`.

| Что перебирают | Тип | Методы |
| --- | --- | --- |
| Вершины (разыменование - значение, `it.id()` - номер) | `vertex_iterator` | `vertex_begin/end`, `vertex_cbegin/cend`, `vertex_rbegin/rend`, `vertex_crbegin/crend` |
| Рёбра (разыменование - `edge_type`) | `edge_iterator` | `edge_begin/end`, `edge_cbegin/cend`, `edge_rbegin/rend`, `edge_crbegin/crend` |
| Рёбра, инцидентные вершине | `incident_iterator` | `incident_begin(id)/end(id)`, `incident_c...`, `incident_r...`, `incident_cr...` |
| Вершины, смежные вершине (разыменование - значение, `it.id()` - номер) | `adjacent_iterator` | `adjacent_begin(id)/end(id)`, `adjacent_c...`, `adjacent_r...`, `adjacent_cr...` |

Рёбра хранят только пару номеров и изменять их нельзя, поэтому `edge_iterator` и `const_edge_iterator` оба дают
доступ только на чтение; они различаются типом (и неявно преобразуются: обычный в константный).

## Консольное меню

Главное меню: «Задание 1» (сортировки: числа, слова, пользовательские объекты, встроенный массив, проверка на
случайных данных) и «Задание 2» (граф: добавление и удаление, степени, наличие, все итераторы в прямом и обратном
порядке, удаление по итератору, копия и сравнение). Код меню - `cli/`, он не зависит от внутренностей контейнера.

## Тесты

`tests/`: `SortingTests.cpp` (обе сортировки: пустые и малые входы, знаковые и беззнаковые типы, массивы, `std::deque`,
сравнение с `std::sort`/`std::stable_sort`, устойчивость radix), `GraphTests.cpp` (контейнер), `GraphIteratorTests.cpp`
(все итераторы, константность, обратный порядок, стандартные алгоритмы), `StudentTests.cpp`, `CliTests.cpp` (меню).
Покрытие строк в моём прогоне: 100% (порог 90%).
