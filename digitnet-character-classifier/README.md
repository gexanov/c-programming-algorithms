# Классификация рукописных символов на C

Проект реализует полносвязную нейросеть на C для IDX-датасетов с изображениями 28x28. Одна и та же реализация работает с разным числом классов: MNIST распознаёт 10 цифр, EMNIST Balanced распознаёт все 47 классов датасета: цифры, заглавные буквы и выбранные строчные буквы.

Архитектура задаётся в конфиге строкой `neurons`, поэтому выходной слой меняется без переписывания кода: `784, 64, 10` для MNIST и `784, 128, 47` для EMNIST Balanced. Поддержаны ReLU, softmax, SGD, L2-регуляризация, шум во входных пикселях, сохранение модели, истории обучения и heatmap активаций.

## Сборка

Windows:

```powershell
.\build.ps1
```

Linux/WSL/macOS:

```sh
make
```

## Датасеты

MNIST скачивается в `data/`:

```powershell
.\scripts\download_mnist.ps1
```

EMNIST Balanced скачивается в `data_emnist/`:

```powershell
.\scripts\download_emnist_balanced.ps1
```

В `config.txt` и `config_emnist.txt` параметры `train_limit: 0` и `test_limit: 0` означают использование всего train/test split. Для быстрого эксперимента можно поставить положительное число.

## Обучение и оценка

MNIST, все 10 цифр:

```powershell
.\digitnet.exe train config.txt
.\digitnet.exe eval config.txt
```

EMNIST Balanced, все 47 классов:

```powershell
.\digitnet.exe train config_emnist.txt
.\digitnet.exe eval config_emnist.txt
```

EMNIST использует `data_emnist/emnist-balanced-mapping.txt`, поэтому в выводе показывается не только номер класса, но и символ.

## Классификация изображений

Поддерживаются `PGM` (`P2`/`P5`), uncompressed `BMP` 8/24-bit и CSV-строка с 784 пикселями или форматом `label,784 pixels`.

Один файл:

```powershell
.\digitnet.exe predict config_emnist.txt user_examples\emnist_sample0.pgm
```

Список файлов:

```powershell
.\digitnet.exe predict-list config_emnist.txt user_examples\emnist_list.txt
```

CSV-батч:

```powershell
.\digitnet.exe predict-csv config_emnist.txt batch.csv
```

Для чисто цифровых изображений можно запускать MNIST-конфиг:

```powershell
.\digitnet.exe predict config.txt user_examples\digit_7.pgm
```

## Графики

Программа сама строит BMP-графики без сторонних библиотек:

```powershell
.\digitnet.exe plot-loss config_emnist.txt graphs\loss_emnist.bmp
.\digitnet.exe plot-heatmap config_emnist.txt graphs\heatmap_emnist.bmp
```

`plot-loss` строит кривые loss/accuracy по файлу из конфига, `plot-heatmap` строит тепловую карту активаций скрытых слоёв.

## Основные файлы

- `src/digitnet.c` - вся реализация на C.
- `config.txt` - MNIST: все 10 цифр.
- `config_emnist.txt` - EMNIST Balanced: все 47 классов символов.
- `model.txt`, `model_emnist.txt` - сохранённые веса моделей.
- `loss.txt`, `loss_emnist.txt` - история обучения.
- `heatmap.txt`, `heatmap_emnist.txt` - активации скрытых слоёв.
- `presentation.pptx`, `presentation.html`, `presentation.md` - обновлённая презентация про все символы.
- `report.md` - краткий отчёт по проекту.
