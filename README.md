# Классификация методом WPGMA

Консольная программа на C++17 объединяет пользователей в группы и выводит шаги слияния. На вход подаётся матрица расстояний или таблица оценок. Во втором режиме программа также рекомендует предметы по оценкам участников группы.

## Сборка

Из корня проекта в терминале VS Code:

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
```

## Запуск в Windows

Классификация по матрице расстояний:

```powershell
.\build\Debug\wpgma.exe data\matrix.txt --k 2
```

Рекомендации по таблице оценок (0 означает пропуск):

```powershell
.\build\Debug\wpgma.exe --ratings data\ratings.txt --k 2 --top 3
```

Параметр `--k` задаёт число групп, `--top` ограничивает число рекомендаций для одного пользователя.

## Примеры запусков

### Классификация по матрице расстояний

`data/matrix.txt`

```text
0 2 4 8 16
2 0 4 8 16
4 4 0 14 16
8 8 14 0 10.5
16 16 16 10.5 0
```

```powershell
.\build\Debug\wpgma.exe data\matrix.txt --k 2
```

![Классификация по матрице расстояний](img/matrix.png)

### Рекомендации по оценкам

`data/ratings.txt`

```text
5 4 0 0 0 0
5 4 5 0 0 0
5 4 3 0 0 0
0 0 0 4 5 0
0 0 0 4 5 4
0 0 0 4 5 2
```

#### Одна группа

```powershell
.\build\Debug\wpgma.exe --ratings data\ratings.txt --k 1 --top 3
```

![Рекомендации при k = 1](img/ratings_k1.png)

#### Две группы

```powershell
.\build\Debug\wpgma.exe --ratings data\ratings.txt --k 2 --top 3
```

![Рекомендации при k = 2](img/ratings_k2.png)