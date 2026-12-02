# LibraryCatalog · Лабораторна робота № 4

Варіант 1 — фільмотека. Кожен Film володіє списком імен акторів.
ActorList використовує динамічний масив і правило п’яти, ActorListV2 —
std::vector і правило нуля. Film зберігає ActorList як поле.

У Visual Studio відкрийте кореневу папку з CMakeLists.txt. Після збирання
виберіть actor_demo для демонстрації чи film_tests для перевірки; Ctrl+F5
запускає вибрану програму. Під час першого налаштування потрібен GoogleTest.

Збірка з перевіркою пам’яті на Linux:

    cmake -S . -B build -DENABLE_SANITIZERS=ON -DCMAKE_BUILD_TYPE=Debug
    cmake --build build
    ./build/actor_demo
    ctest --test-dir build --output-on-failure

Перші 15 рядків початкової діагностики є в docs/asan_double_free.txt.
Результати фінальної збірки й порівняння noexcept — в docs/lab04.
