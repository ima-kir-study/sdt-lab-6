# SDT Lab 6!

[![License: MIT](https://img.shields.io/badge/license-MIT-green?style=flat-square)](https://github.com/ima-kir-study/sdt-lab-6/blob/main/LICENSE) [![Latest](https://img.shields.io/github/v/release/ima-kir-study/sdt-lab-6?style=flat-square&label=latest)](https://github.com/ima-kir-study/sdt-lab-6/releases) [![Release](https://img.shields.io/github/actions/workflow/status/ima-kir-study/sdt-lab-6/release.yaml?branch=main&style=flat-square&label=release)](https://github.com/ima-kir-study/sdt-lab-6/actions/workflows/release.yaml)

## Начало работы

Сборка:

```
cmake -B build
cmake --build build
```

Пример запуска:

```
./build/bin/app -i ./tests/images/original.bmp -w ./tests/images/watermark.bmp -o ./output.bmp
```

Для просмотра результата откройте `./output.bmp`. Также уже полученный такой же файл лежит в `./tests/images/output.bmp`.

## Постановка задачи
Спроектировать и реализовать консольное приложение для работы с BMP-изображениями, позволяющее накладывать водяные знаки.

## Архитектура

Дерево проекта выглядит следующим образом:

```
.
├── .github/
│   └── workflows
│       ├── release.yaml
│       └── test.yaml
├── bin
│   ├── CMakeLists.txt
│   └── main.cpp
├── CMakeLists.txt
├── lib
│   ├── bmp
│   │   ├── bmp.cpp
│   │   └── bmp.h
│   ├── cli
│   │   ├── cli.cpp
│   │   └── cli.h
│   ├── CMakeLists.txt
│   └── watermark
│       ├── watermark.cpp
│       └── watermark.h
└── tests
    ├── cli_tests.cpp
    ├── CMakeLists.txt
    └── images
        ├── original.bmp
        ├── output.bmp
        └── watermark.bmp

```

- `bin` --- точка входа, здесь объединяются все модули
- `lib` --- библиотеки для работы с BMP и CLI
- `tests` --- unit-тесты и тестовые изображения

![Схема работы программы](assets/1-scheme.png)

## Распределение ролей в команде
- Студент 1: Калугин А. --- работа с BMP-изображениями.
- Студент 2: Демченко А. --- наложение водяного знака.
- Студент 3: Имануилов К. --- архитектура и сборка проекта.


## Тестирование

После сборки проекта выполните:

```
ctest -V --test-dir build
```

Реализовано 5 unit-тестов для проверки модуля CLI:

- `CliTest.ParseShortArgs` --- разбор коротких аргументов (`-i in.bmp`).
- `CliTest.ParseLongArgs` --- разбор длинных аргументов (`--input in.bmp`).
- `CliTest.ParseLongArgsWithEquals` --- разбор длинных аргументов со знаком `=` (`--input=in.bmp`).
- `CliTest.FailsOnUnknownArg` --- ошибка при неизвестном аргументе.
- `CliTest.FailsOnMissingValue` --- ошибка при непереданном обязательном значении.

## CI

Реализован полностью автоматизированный цикл CI. Для его запуска нужно лишь отправить PR из `dev` в `main`.

![Continuous Integration](assets/2-ci.png)

## Результат работы

Спроектирована и разработана консольная утилита на языке C++ для наложения водяных знаков на BMP-изображения.

