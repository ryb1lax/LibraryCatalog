# LibraryCatalog · Лабораторна робота № 6

Варіант 1 — каталог фільмотеки. LibraryCatalog виводить картки художнього
фільму, документального серіалу та анімаційної стрічки, вибірку за роком
і запис про видачу. operators_demo запускає демонстрацію попередньої роботи.
Схему ієрархії та пояснення композиції наведено в docs/hierarchy.md.
Окремий експеримент з ромбом міститься в experiments/diamond.cpp.

Відкрийте кореневу папку в Visual Studio або виконайте:

    cmake -S . -B build
    cmake --build build --config Debug
    ctest --test-dir build -C Debug --output-on-failure

Під час першого налаштування CMake завантажує GoogleTest. Для локальної копії
GoogleTest передайте -DFETCHCONTENT_SOURCE_DIR_GOOGLETEST=шлях.
На Linux збірка з ASan та UBSan вмикається параметром -DENABLE_SANITIZERS=ON.
