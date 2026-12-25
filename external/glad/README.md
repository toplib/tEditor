# GLAD

Предсгенерированный загрузчик GLAD, лежит в репозитории, чтобы не генерировать его
при каждой конфигурации/сборке проекта и не требовать Python + jinja2.

- Версия генератора: **glad 2.0.8**
- API: **OpenGL 3.3 core**
- Язык: **C**
- Расширения: все доступные для GL 3.3 на момент генерации

Структура:

```text
external/glad/
├── include/
│   ├── KHR/khrplatform.h
│   └── glad/gl.h
└── src/
    └── gl.c
```

## Как перегенерировать

Если понадобится другая версия OpenGL (например, 4.6):

```bash
git clone --depth 1 --branch v2.0.8 https://github.com/Dav1dde/glad.git /tmp/glad
cd /tmp/glad
python3 -m glad --api gl:core=4.6 \
    --out-path /path/to/tEditor/external/glad c
```

После генерации замени содержимое `external/glad` и пересобери проект:

```bash
rm -rf build
cmake -S . -B build
cmake --build build
```

Сгенерированный код распространяется по лицензии Khronos (MIT / Apache 2.0),
заголовки содержат соответствующие уведомления.
