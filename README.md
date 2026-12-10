# CartoonRenderer — Visual Studio 2026 (без CMake)

Проект демонстрирует стилизованный мультяшный рендеринг на C++17 и OpenGL 3.3 Core: Cel Shading с 3, 4 или 5 тональными уровнями и чёрный контур методом Inverted Hull. Демонстрационная модель — оригинальный low-poly голубь.

<img width="361" height="534" alt="image" src="https://github.com/user-attachments/assets/b5f30e8b-d550-435f-b50a-ad757fc048b3" />
<img width="626" height="581" alt="image" src="https://github.com/user-attachments/assets/2be682f9-005c-4d53-997e-8b3880021e76" />

## Возможности

- загрузка модели OBJ и материалов MTL (`Kd`);
- ступенчатое освещение Cel Shading;
- включаемая чёрная обводка силуэта;
- управление камерой мышью и клавишами WASD;
- переключение 3/4/5 тональных уровней.

## Используемые технологии

- C++17;
- OpenGL 3.3 Core;
- GLFW 3.x — окно и ввод;
- GLM — векторы и матрицы;
- GLAD 2 — загрузка функций OpenGL;
- stb_image — опционально для изображений-текстур.

## Структура

```text
CartoonRenderer/
├── CartoonRenderer.sln
├── CartoonRenderer.vcxproj
├── assets/model/model.obj
├── assets/model/model.mtl
├── include/
├── src/
├── shaders/
└── external/
    ├── glfw/
    ├── glm/
    ├── glad/
    └── stb/
```

## Подключение библиотек

CMake не используется. В Visual Studio уже настроены относительные пути к папке `external`. Скопируйте установленные библиотеки в следующие места. Подробный перечень файлов приведён в `external/README.txt`.

**GLFW:** `external/glfw/include/GLFW/glfw3.h` и `external/glfw/lib-vc2026/glfw3.lib`. Если у вас папка библиотеки называется `lib-vc2022` или `lib-vc2019`, оставьте её название — проект ищет эти варианты тоже. При динамической сборке положите `glfw3.dll` рядом с `.lib`.

**GLM:** `external/glm/glm/glm.hpp` (скопируйте всю папку `glm` из дистрибутива).

**GLAD 2:** `external/glad/include/glad/gl.h`, `external/glad/include/KHR/khrplatform.h`, `external/glad/src/gl.c`. Используется GLAD 2 для OpenGL 3.3 Core.

**stb_image:** необязателен для включённой модели голубя. В текущем `model.mtl` заданы цвета материалов `Kd`, ссылок на `map_Kd` нет. Чтобы включить загрузку изображений для других моделей, положите `stb_image.h` в `external/stb`.

## Сборка и запуск

1. Установите в Visual Studio workload **Desktop development with C++** (Разработка классических приложений на C++).
2. Скопируйте GLFW, GLM и GLAD 2 в папки, описанные выше.
3. Откройте `CartoonRenderer.sln` в Visual Studio Community 2026.
4. Выберите конфигурацию `Release` и платформу `x64` (или `Debug | x64`).
5. Выберите **Build → Build Solution** либо нажмите `Ctrl+Shift+B`.
6. Для запуска нажмите `F5` или `Ctrl+F5`.

Сборка копирует `assets` и `shaders` рядом с исполняемым файлом в `bin/x64/Release` или `bin/x64/Debug`. При использовании DLL-сборки GLFW соответствующая `glfw3.dll` также копируется туда при наличии в одной из настроенных папок `lib-*`.

## Управление

| Действие | Управление |
|---|---|
| Вращение камеры | Удерживать левую кнопку мыши и двигать мышь |
| Приближение / отдаление | Колёсико мыши |
| Перемещение камеры | `W`, `A`, `S`, `D` |
| 3 тональных уровня | `1` |
| 4 тональных уровня | `2` |
| 5 тональных уровней | `3` |
| Включить / выключить контур | `O` |
| Выход | `Esc` |

## Как реализованы эффекты

Cel Shading вычисляет диффузное освещение и квантует яркость в несколько дискретных диапазонов. Inverted Hull расширяет геометрию вдоль нормалей и отсекает передние грани во втором проходе, оставляя внешний контур. Оба эффекта реализованы непосредственно в GLSL-шейдерах в каталоге `shaders`.
