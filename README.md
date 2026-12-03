# LibraryCatalog · Лабораторна робота № 8

Варіант 1 — каталог фільмотеки. Основна програма демонструє Catalog<T>,
пошук, підрахунок, виведення, перетворення й згортання для різних типів.
Фільми, жанри та видачі зберігаються окремо. Об’єкти Film, на які
посилаються видачі Loan, живуть до завершення демонстрації.

Відкрийте кореневу папку проєкту в Visual Studio або виконайте:

    cmake -S . -B build
    cmake --build build --config Debug
    ctest --test-dir build -C Debug --output-on-failure

GoogleTest 1.15.2 завантажується під час першого налаштування.
Для локальної копії вкажіть -DFETCHCONTENT_SOURCE_DIR_GOOGLETEST=шлях.
Для GCC/Clang на Linux передайте -DENABLE_SANITIZERS=ON.
Демонстрація попередньої роботи доступна як polymorphism_demo.
