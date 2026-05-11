# file-scanner

Утилита под Linux, которая периодически обходит указанный каталог,
находит мультимедийные файлы (audio / video / images) и публикует
результат в виде JSON.

## Сборка

```bash
cmake -B build
cmake --build build
```

Бинарь окажется в `build/file-scanner`.

## Запуск

```bash
./build/file-scanner
```

Все параметры:

```
--path PATH       каталог для сканирования (по умолчанию: $HOME)
--interval SEC    период сканирования в секундах (по умолчанию: 300)
--output FILE     путь к выходному JSON-файлу (по умолчанию: $HOME/.media_files)
--http            отдавать JSON по HTTP на localhost:1234/media_files
                  вместо записи в файл
--help            показать информацию по параметрам
```

## Тесты

```bash
ctest --test-dir build --output-on-failure
```
