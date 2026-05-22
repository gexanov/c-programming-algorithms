# Отчёт по проекту

## Тема

Реализация адаптивной полносвязной нейросети для классификации рукописных символов на языке C.

## Цель

Разработать программу на C, которая обучает полносвязную нейронную сеть на IDX-датасетах 28x28 и классифицирует все классы символов, заданные выбранным датасетом. В проект включены MNIST с 10 цифрами и EMNIST Balanced с 47 классами цифр и букв.

## Реализация

Вся логика находится в `src/digitnet.c`. Архитектура задаётся в конфигурационном файле строкой `neurons`:

```text
neurons: 784, 64, 10
neurons: 784, 128, 47
```

Первая конфигурация используется для MNIST, вторая для EMNIST Balanced. Код не привязан к 10 выходам: количество классов берётся из последнего слоя сети.

Реализованы:

- прямое распространение сигнала;
- ReLU для скрытых слоёв;
- softmax для выходного слоя;
- cross-entropy loss;
- обратное распространение ошибки;
- SGD;
- L2-регуляризация;
- добавление шума к 7% входных пикселей;
- загрузка mapping-файла EMNIST для вывода символов;
- сохранение модели, heatmap активаций и истории обучения;
- классификация одного изображения, списка файлов и CSV-батча.

## Данные

Используются два датасета:

- MNIST: 60 000 обучающих и 10 000 тестовых изображений, 10 классов цифр.
- EMNIST Balanced: 112 800 обучающих и 18 800 тестовых изображений, 47 классов цифр и букв.

Скрипты загрузки:

```powershell
.\scripts\download_mnist.ps1
.\scripts\download_emnist_balanced.ps1
```

В конфигурациях `train_limit: 0` и `test_limit: 0` означают работу со всем train/test split. Если нужно быстро проверить обучение, можно поставить ограничение вручную.

## Обучение

MNIST:

```powershell
.\digitnet.exe train config.txt
.\digitnet.exe eval config.txt
```

EMNIST Balanced:

```powershell
.\digitnet.exe train config_emnist.txt
.\digitnet.exe eval config_emnist.txt
```

Параметры моделей:

- MNIST: `784 -> 64 -> 10`.
- EMNIST Balanced: `784 -> 128 -> 47`.
- learning rate: `0.01`.
- epochs: `10`.
- noise probability: `0.07`.

## Результаты

В проекте сохранены обученные модели и файлы результатов:

- `model.txt`, `loss.txt`, `heatmap.txt` для MNIST.
- `model_emnist.txt`, `loss_emnist.txt`, `heatmap_emnist.txt` для EMNIST Balanced.

Оценка сохранённых моделей на полных тестовых split:

```text
MNIST eval accuracy: 9573/10000 = 95.73%
EMNIST Balanced eval accuracy: 14730/18800 = 78.35%
```

EMNIST-модель выводит символы по mapping-файлу:

```text
user_examples\emnist_sample0.pgm -> predicted=41 (g) confidence=0.931207
```

## Классификация

Поддерживаемые входные форматы:

- `PGM` (`P2` и `P5`);
- uncompressed `BMP` 8/24-bit;
- CSV-строка с 784 пикселями или `label,784 pixels`.

Примеры команд:

```powershell
.\digitnet.exe predict config_emnist.txt user_examples\emnist_sample0.pgm
.\digitnet.exe predict-list config_emnist.txt user_examples\emnist_list.txt
.\digitnet.exe predict-csv config_emnist.txt batch.csv
```

## Визуализация

Команды графиков:

```powershell
.\digitnet.exe plot-loss config_emnist.txt graphs\loss_emnist.bmp
.\digitnet.exe plot-heatmap config_emnist.txt graphs\heatmap_emnist.bmp
```

Графики строятся самой C-программой и сохраняются как 24-bit BMP. В презентации дополнительно используются PNG-версии графиков и сетка примеров MNIST/EMNIST.

## Вывод

Требования расширены с классификации отдельных цифр до классификации всех классов выбранных датасетов. Одна C-реализация работает с MNIST и EMNIST Balanced, а количество выходных классов, пути к данным, mapping-файл и файлы результатов задаются конфигурацией.
