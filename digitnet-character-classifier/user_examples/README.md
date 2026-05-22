# Примеры для классификации своих изображений

В этой папке лежат готовые файлы для проверки режимов `predict` и `predict-list`.

## Цифры MNIST

Для модели на цифрах используйте `config.txt`:

```powershell
.\digitnet.exe predict config.txt user_examples\digit_7.pgm
.\digitnet.exe predict config.txt user_examples\digit_7.bmp
.\digitnet.exe predict-list config.txt user_examples\list.txt
```

## Символы EMNIST

Для модели на всех 47 классах EMNIST Balanced используйте `config_emnist.txt`:

```powershell
.\digitnet.exe predict config_emnist.txt user_examples\emnist_sample0.pgm
.\digitnet.exe predict config_emnist.txt user_examples\emnist_sample1.pgm
.\digitnet.exe predict-list config_emnist.txt user_examples\emnist_list.txt
```

Пример вывода:

```text
user_examples\emnist_sample0.pgm -> predicted=41 (g) confidence=0.931207
user_examples\emnist_sample1.pgm -> predicted=39 (e) confidence=0.997167
```

## Как добавить своё изображение

Положите файл в эту папку, например:

```text
user_examples\my_symbol.bmp
```

Для цифры можно использовать MNIST-модель:

```powershell
.\digitnet.exe predict config.txt user_examples\my_symbol.bmp
```

Для буквы или смеси цифр и букв используйте EMNIST-модель:

```powershell
.\digitnet.exe predict config_emnist.txt user_examples\my_symbol.bmp
```

Лучше всего подходят изображения с одним символом 28x28 или близкие к ним: простой фон, контрастный символ, без лишних объектов.
