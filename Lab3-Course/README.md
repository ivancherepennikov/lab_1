# Лабораторная № 3. События генераторов LFSR

Два генератора Фибоначчи и Галуа передают `OnInitialized` после `Init` и `OnStep` после `Next`. Два приёмника подписываются на оба источника. После первого шага клиент отключает аудит от Галуа. Итоговые счётчики шагов у трассировщика равны 2 и 2, у аудита 2 и 1.

## Что изменено

В [ConnectionPoints](Eco.PseudoRandom/ConnectionPoints) находятся общие для двух генераторов адаптации учебных шаблонов CROOT, CROOTConnectionPoint, CROOTEnumConnectionPoints и CROOTEnumConnections. У каждого экземпляра свой список Eco.List1. Перечислитель подписок фиксирует состав приёмников до изменения регистра. Если выделить память для снимка не удалось, операция возвращает ERR_ECO_OUTOFMEMORY и сохраняет состояние.

[Клиент](Eco.Lab1/UnitTestFiles/SourceFiles/EcoPrngEventsTest.c) проверяет поиск и перечисление точек, номера подписок до и после Unadvise, данные событий и освобождение ссылок. [Приёмник](Eco.Lab1/UnitTestFiles/SourceFiles/CPrngSink.c) адаптирован из CROOTSink. Номера подписок хранятся у клиента отдельно для каждой пары.

## Запуск в Linux ARM64

Готовый тест запускается из корня проекта.

```sh
./BuildFiles/Linux/arm64-v8a/StaticRelease/EcoPrngEventsTest
```

Для пересборки нужны компилятор C, ar и каталог Eco из комплекта преподавателя со статическими библиотеками для целевой архитектуры.

```sh
ECO_FRAMEWORK=/path/to/Eco ./build.sh
```

При успехе тест выводит `PASS: LFSR events` и возвращает код 0.

[Протокол запуска](UnitTest.txt) · [Отчёт Word](report/Lab3_Events.docx)
