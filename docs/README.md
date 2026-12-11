Документация актуальна для версии [v0.5.0](https://github.com/ima-kir-study/sdt-lab-6/releases/tag/v0.5.0)

# CLI

## Структуры
Ошибка в ходе работы библиотеки:

```cpp
struct CliErr {
    std::string Msg;
};
```

Конфиг для результатов парсинга аргументов:

```cpp
struct Config {
    std::filesystem::path PathToIn;
    std::filesystem::path PathToWatermark;
    std::filesystem::path PathToOut;
};
```

## Функции
`std::expected<Config, CliErr> ParseArgs(int argc, char** argv);`

Параметры:

- `int argc` — количество CLI-аргументов
- `char** argv` — массив CLI-аргументов

Результат:

- `std::expected<Config, CliErr>` — экземпляр структуры `Config`

# BMP

## Константы
- `static const constexpr double kWatermarkAlpha = 0.3;` — прозрачность водяного знака

## Структуры
Ошибка в ходе работы библиотеки:
```cpp
struct BMPErr {
    std::string Msg;
};
```

Первый заголовок BMP:
```cpp
struct BITMAPFILEHEADER {
    uint16_t bfType = 0x4D42;
    uint32_t bfSize = 0;
    uint16_t bfReserved1 = 0;
    uint16_t bfReserved2 = 0;
    uint32_t bfOffBits = 54;
};
```

Второй заголовок BMP:
```cpp
struct BITMAPINFOHEADER {
    uint32_t biSize = 40;
    int32_t biWidth = 0;
    int32_t biHeight = 0;
    uint16_t biPlanes = 1;
    uint16_t biBitCount = 24;
    uint32_t biCompression = 0;
    uint32_t biSizeImage = 0;
    int32_t biXPelsPerMeter = 3780;
    int32_t biYPelsPerMeter = 3780;
    uint32_t biClrUsed = 0;
    uint32_t biClrImportant = 0;
};
```

Объект пикселя:
```cpp
struct Pixel {
    uint8_t blue = 0;
    uint8_t green = 0;
    uint8_t red = 0;
};
```


## Функции

Конструктор:

`ImageBMP(int32_t width, int32_t height);`

Параметры:

- `int32_t width` — ширина изображения
- `int32_t height` — высота изображения

---

`std::expected<void, BMPErr> read(const std::string& filename);`

Параметры:

- `const std::string& filename` — имя входного изображения

Результат:

Читает файл и сохраняет в экземпляр класса.

---

`std::expected<void, BMPErr> write(const std::string& filename);`

Параметры:

- `const std::string& filename` — имя выходного изображения

Результат:

Записывает в файл изображение.

---

- `int32_t getHeight() const;`

Возвращает высоту изображения.

---



- `int32_t getWidth() const;`

Возвращает ширину изображения.



---

- `uint16_t getBitCount() const;`

Возвращает глубину цвета.


---

`Pixel getPixel(int32_t x, int32_t y) const;`

Параметры:

- `int32_t x` — координата `x`
- `int32_t y` — координата `y`

Результат:

Экземпляр структуры `Pixel`.

---


`void setPixel(int32_t x, int32_t y, const Pixel& color);`

Параметры:

- `int32_t x` — координата `x`
- `int32_t y` — координата `y`
- `const Pixel& color` — цвет

Результат:

Устанавливает цвет указанного пикселя.

# Watermark
## Структуры

Ошибка в ходе работы библиотеки:

```cpp
struct WatermarkErr {
    std::string Msg;
};
```

## Функции
- `std::expected<void, WatermarkErr> applyWatermark(ImageBMP& in, ImageBMP& watermark);`

Параметры:

- `ImageBMP& in` — входной файл
- `ImageBMP& watermark` — файл водяного знака

Результат:

Устанавливает водяной знак в объекте входного файла.

