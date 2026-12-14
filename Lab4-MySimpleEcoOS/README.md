# Лабораторная № 4. Best Fit, вариант 12

Основа — проекты преподавателя MySimpleEcoOS и Eco.MemoryManager1Lab из комплекта Eco-2. Изменены только три файла шаблона:

- [CEcoMemoryAllocator1Lab.c](Eco.MemoryManager1Lab/SourceFiles/CEcoMemoryAllocator1Lab.c) — Alloc (Best Fit, разбиение), Free (слияние соседей), Realloc, Copy, Fill, Compare.
- [CEcoMemoryManager1Lab.c](Eco.MemoryManager1Lab/SourceFiles/CEcoMemoryManager1Lab.c) — Init размечает область как один свободный блок.
- [MySimpleEcoOS.c](MySimpleEcoOS/SourceFiles/MySimpleEcoOS.c) — функция TestBestFit, вызывается из EcoMain после регистрации компонентов.

Заголовок блока — 16 байт (размер данных и признак занятости), данные выравниваются на 16 байт.

- [Отчёт Word](report/Lab4_BestFit.docx)
- [Протокол запуска](UnitTest.txt)

## Запуск

```sh
./run.sh
```

Нужен qemu-system-aarch64. Результаты выводятся в UART0, то есть в терминал (`-serial stdio`, как в run.sh преподавателя). Выход из QEMU — Ctrl+C.

## Сборка

Makefile преподавателя (GCC 13.2.1) не менялся. На macOS без GCC можно собрать через Clang и Zig:

```sh
ECO_FRAMEWORK="$HOME/Downloads/Eco" ./build.sh
```

Линкер Zig не принимает `/DISCARD/ : { *(*) }` из startup.ld, поэтому build.sh правит временную копию скрипта; сам startup.ld остался как в шаблоне.
