# Звук и модели в версии 2.0

В сборке используются 24 записи [CC0](https://creativecommons.org/publicdomain/zero/1.0/). Исходные звуки получены из [архива с описаниями авторства](https://github.com/luanti-org/minetest_game/tree/9e895af6e9feb98332fa1a778001442f5669bc20/mods). Список файлов зафиксирован в recordings20.py.

| Назначение | Источник |
|---|---|
| Течение воды | [Yuval](https://freesound.org/s/197023/) |
| Горение | [iankath](https://freesound.org/s/173991/) |
| Взрыв и запал | [steveygos93](https://freesound.org/s/80401/), [theneedle.tv](https://freesound.org/s/316682/) |
| Металлические удары | [Iwan Gabovitch](https://opengameart.org/users/qubodup) |
| Двери и ворота | [mhtaylor67](https://freesound.org/s/126041/), [SkeetMasterFunk69](https://freesound.org/s/235546/) |
| Шаги по песку, снегу и металлу | [worthahep88](https://freesound.org/s/319224/), [Ryding](https://freesound.org/s/94337/), [mypantsfelldown](https://freesound.org/s/398937/) |
| Гравий и удары по дереву | [lolamadeus](https://freesound.org/s/179341/), [Sheyvan](https://freesound.org/s/476113/) |

Скрипт сборки проверяет хеши, декодирует Vorbis с помощью [stb_vorbis](https://github.com/nothings/stb), выравнивает уровни, подготавливает бесшовные петли и переводит звук в PCM 48 кГц. Записи сочетаются с процедурным ветром, дождём и дыханием. В микшере игры одновременно работают 24 голоса эффектов, музыка и фон. Новые музыкальные композиции отсутствуют.

## Модели и текстуры

- [Free – Biomechanical Mutant](https://sketchfab.com/3d-models/free-biomechanical-mutant-bdb9c9cfcf9c4a5eafec9f58b170bf98) от GAME-READY STUDIOS, [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Исходная сетка без анимации. Изменены масштаб, палитра и упаковка материалов, добавлена расчётная походка.
- [Walk Animation](https://sketchfab.com/3d-models/walk-animation-2be19ba9db6f4f1b8f38976f2419312b) и [Idle Animation](https://sketchfab.com/3d-models/idle-animation-03759be5e91d40f9a3fd970770996dca) от Jake_26_26, [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Скрипт bake20.py рассчитывает позы модели по 137 суставам. Для игры изменены масштаб, цвет и частота выборки. GLB получены через Objaverse, адреса и контрольные суммы записаны в sources18.json.
- Карты поверхностей 2048 × 2048 от Poly Haven под [CC0](https://polyhaven.com/license) для [асфальта 02](https://polyhaven.com/a/asphalt_02), [асфальта 05](https://polyhaven.com/a/asphalt_05), [грязи с листьями](https://polyhaven.com/a/brown_mud_leaves_01) и [травяной тропинки](https://polyhaven.com/a/grass_path_2).
