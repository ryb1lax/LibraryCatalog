# LibraryCatalog · Лабораторна робота № 5

Варіант 1 — каталог фільмотеки. Ціль LibraryCatalog запускає демонстрацію
операторів і записує catalog.txt у поточний робочий каталог. Попередня програма
з меню доступна як book_demo.

Відкрийте кореневу папку в Visual Studio або виконайте:

    cmake -S . -B build
    cmake --build build --config Debug
    ctest --test-dir build -C Debug --output-on-failure

Під час першого налаштування CMake завантажує GoogleTest. Для локальної копії
GoogleTest передайте -DFETCHCONTENT_SOURCE_DIR_GOOGLETEST=шлях.
На Linux збірка з ASan та UBSan вмикається параметром -DENABLE_SANITIZERS=ON.
