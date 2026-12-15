# Война за Кубань 2.0 • OpenRealm

Нативный прототип для Windows x64 на базе [OpenRealm](https://github.com/corepunch/open-realm/tree/35fef8151db6fe82729cedb6ff93df2fa29033bc) с [CascLib](https://github.com/ladislav-zezula/CascLib/tree/52f2edcfad3bf8ba5d88154ae6a1b79348fbe779). Оба проекта распространяются по лицензии MIT. Оригинальные данные Warcraft III не входят в репозиторий.

[Windows-сборка и исходники](https://drive.google.com/drive/folders/1RYJmAEt5_M38s49kd4BRS_gYKA6JTkwR) · [Инструкция и ограничения](START.txt)

- front.c отвечает за выбор главы и каталога данных до запуска игрового цикла. Клиент Blizzard не вызывается.
- storage.cpp читает данные CASC только с диска. modify.py добавляет этот источник в файловую систему движка, сохраняя MPQ для карт. Адаптер доступен только при KUBAN_NATIVE.
- build.py, core.j и story.json создают отдельные главы Эха. data.h содержит подписи для окна выбора глав.
- check.c проверяет открытие карт и чтение 8 разделов из каждого архива. Это проверка формата, игровой процесс проверяется отдельно.

## Сборка

В Linux с Python 3 и Pillow, gcc, zlib, curl, make, zstd, GNU binutils и MinGW-w64 POSIX (gcc и g++ для x86_64) выполни в каталоге проекта команду bash build-linux.sh. Используй путь без пробелов. Скрипт создаёт рабочий подкаталог work и загружает закреплённые версии зависимостей. Применённые версии компиляторов MinGW-w64 GCC 14.2 и GNU binutils 2.44.

Выпуск в основной канал обновлений версии 1.x не производится. Работоспособность конкретного CASC-хранилища и JASS в игре ещё требует проверки.
