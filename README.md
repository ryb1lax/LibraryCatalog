# LibraryCatalog · Лабораторна робота 3

C++17, варіант 1. Класи Film і Viewer демонструють створення та знищення
об’єктів у фільмотеці. Основа проєкту — гілка lab02.

У Visual Studio відкрийте папку з цим README та кореневим CMakeLists.txt.
Після збирання виберіть lifetime_demo для демонстрації або film_tests для
тестів і натисніть Ctrl+F5. LibraryCatalog запускає меню книг із ЛР №1.
Перше налаштування тестів потребує доступу до GoogleTest 1.15.2.

Для Linux із GCC:

    cmake -S . -B build -DENABLE_SANITIZERS=ON -DCMAKE_BUILD_TYPE=Debug
    cmake --build build
    ./build/lifetime_demo
    ctest --test-dir build --output-on-failure

Журнал друкується у std::clog (stderr). Рядок dtor Film Global live=0
завершує фінальний запуск. Прогноз і фактичні журнали збережено в docs/lab03.
