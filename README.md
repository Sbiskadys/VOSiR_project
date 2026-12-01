# VOSiR Project — Шахматы 12×12 (Unreal Engine C++)

Учебный командный проект реализации расширенных шахмат на доске 12×12 на C++ для Unreal Engine.

## Структура проекта

* **Доска и фигуры (`feature/board`)**
  * `ChessTypes.h` — базовые типы, перечисления фигур и координат.
  * `ChessBoardManager.h` / `ChessBoardVisuals.cpp` — генерация доски 12×12 и разметка координат.
  * `ChessPieceActor.h` / `ChessPieceActor.cpp` — акторы фигур, модели и материалы.
* **Правила и логика (`feature/rules`)**
  * `ChessMoveGenerator.h` / `ChessMoveGenerator.cpp` — генерация допустимых ходов обычных и особых фигур.
  * `ChessRules.h` / `ChessRules.cpp` — проверка шаха, легальности ходов и изменение состояния доски.
  * `ChessBoardManager.cpp` — связывание правил с доской и обработка завершения партии.
* **Управление и интерфейс (`feature/player`)**
  * `ChessPlayerPawn.h` / `ChessPlayerPawn.cpp` — камера игрока и выбор клеток на доске.
  * `ChessGameMode.h` / `ChessGameMode.cpp` — правила игровой сессии и очередность ходов.
  * `ChessHUD.h` / `ChessHUD.cpp` — внутриигровой интерфейс партии.

## Запуск и сборка

1. Скопировать исходные файлы (`.h` и `.cpp`) в директорию `Source/<ProjectName>/` проекта Unreal Engine.
2. Нажать правой кнопкой по файлу `.uproject` → **Generate Visual Studio project files**.
3. Открыть `.sln` в Visual Studio и выполнить сборку (`Build`).
