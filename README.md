# Лабораторные работы по C++

В каждой папке `Lab*` есть исходный код, демонстрация, GoogleTest и подробный разбор. Можно открыть весь проект или одну лабораторную в CLion. Для калькулятора оставь рядом папки `LabList` и `LabStackOnList`. Для очереди и стека на списке нужна папка `LabList`.

**Финальная работа** · [Калькулятор](LabCalculator/README.md) · [Пояснительная записка в PDF](LabCalculator/output/pdf/Calculator-Report.pdf) · [Алгоритмы](LabCalculator/ALGORITHMS.md) · [Ряды](LabCalculator/SERIES.md)

[Изменения прежних работ и результаты проверки](CHANGES.md) включают разбор итераторов без `friend`, переименования и исправление ввода длины вектора.

| Тема и разбор | Демонстрация | Цель GoogleTest |
|---|---|---|
| [Стек на массиве](LabStack/README.md) | `StackApp` | `StackTests` |
| [Очередь на кольцевом массиве](LabQueue/README.md) | `QueueApp` | `QueueTests` |
| [Односвязный список и итератор](LabList/README.md) | `ListApp` | `ListTests` |
| [Двусвязный список и итератор](LabDList/README.md) | `DListApp` | `DListTests` |
| [Стек на списке](LabStackOnList/README.md) | `StackOnListApp` | `StackOnListTests` |
| [Очередь на списке](LabQueueOnList/README.md) | `QueueOnListApp` | `QueueOnListTests` |
| [Несколько стеков в одном массиве](LabMultiStack/README.md) | `MultiStackApp` | `MultiStackTests` |
| [LabSet](LabSet/README.md) · [Битовое поле](LabSet/BitField.md) · [Множество](LabSet/Set.md) · [Решето Эратосфена](LabSet/Sieve.md) | `SieveApp` | `LabSetTests` |
| [LabMatrix](LabMatrix/README.md) · [Динамический массив](LabMatrix/VECTOR.md) · [Математический вектор](LabMatrix/MATH_VECTOR.md) · [Квадратная матрица](LabMatrix/MATRIX.md) · [Верхнетреугольная матрица](LabMatrix/TRIANGLE.md) | `MatrixApp` | `LabMatrixTests` |
| [Калькулятор выражений](LabCalculator/README.md) | `CalculatorApp` | `CalculatorTests` |

## Сборка и тестирование

Нужны CMake 3.20 или новее и компилятор с поддержкой C++20. Для всех работ, кроме LabMatrix, достаточно C++17. При включённых тестах CMake ищет установленный GoogleTest. Если он не найден, при первой настройке понадобится интернет для загрузки версии 1.17.0.

Выполни команды из корня проекта

```sh
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Для отдельной темы можно задать фильтр, например `ctest --test-dir build -C Debug -R BitFieldTest --output-on-failure`. Для сборки без тестов и загрузки GoogleTest добавь `-DBUILD_TESTING=OFF` вместо `-DBUILD_TESTING=ON`.
