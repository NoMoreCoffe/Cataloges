ОПИСАНИЕ АЛГОРИТМА ПРОГРАММЫ :

1.При запуске программы через аргкменты подается название 2х каталогов для сравнения:
 * проверяем существование каталогов бправильность формата и путей к ним;
 * если оба каталога существуют и их можно открыть, то

2.Рекурсивное считывание всех папок, подпапкок и файлов из указынных каталогов:
  * собираем объекты и двух каталогов и помещаем их в std::map;

3.Ищем одинаковые название файлов :
  * если найден файл с одинаковым именем - сравниваем их размер
  * если размер совпадает - выводим в консоль название файла, путь, размер
  * если нет одинаковых файлов - то сообщение об отсутсвии таковых.

БЛОК-СХЕМА

flowchart TD
    Start([Запуск программы]) --> CheckArgs{Проверка количества аргументов}

    CheckArgs -->|argc != 3| ErrorArgs[Вывод инструкции по использованию<br>Завершение с кодом 1]
    CheckArgs -->|argc == 3| InitDirs[Инициализация путей каталогов]

    InitDirs --> CallCompare[Вызов compareDirectoriesdir1, dir2]

    CallCompare --> CheckDir1{Каталог 1 существует?}
    CheckDir1 -->|Нет| ErrorDir1[Вывод ошибки: каталог 1 не существует<br>Возврат из функции]
    
    CheckDir1 -->|Да| CheckDir2{Каталог 2 существует?}
    CheckDir2 -->|Нет| ErrorDir2[Вывод ошибки: каталог 2 не существует<br>Возврат из функции]
    
    CheckDir2 -->|Да| ScanDir1[Сканирование каталога 1]
    
    ScanDir1 --> ForEachEntry1[Для каждой entry в directory_iteratordir1]
    ForEachEntry1 --> CheckRegular1{Это обычный файл?}
    CheckRegular1 -->|Нет| NextEntry1[Следующая entry]
    CheckRegular1 -->|Да| CreateFileInfo1[Создание FileInfo]
    CreateFileInfo1 --> StoreInMap1[Добавление в files1 по имени файла]
    StoreInMap1 --> NextEntry1
    NextEntry1 --> MoreEntries1{Ещё entry?}
    MoreEntries1 -->|Да| ForEachEntry1
    MoreEntries1 -->|Нет| ScanDir2[Сканирование каталога 2]

    ScanDir2 --> ForEachEntry2[Для каждой entry в directory_iteratordir2]
    ForEachEntry2 --> CheckRegular2{Это обычный файл?}
    CheckRegular2 -->|Нет| NextEntry2[Следующая entry]
    CheckRegular2 -->|Да| CreateFileInfo2[Создание FileInfo]
    CreateFileInfo2 --> StoreInMap2[Добавление в files2 по имени файла]
    StoreInMap2 --> NextEntry2
    NextEntry2 --> MoreEntries2{Ещё entry?}
    MoreEntries2 -->|Да| ForEachEntry2
    MoreEntries2 -->|Нет| PrintHeader[Вывод заголовка таблицы]

    PrintHeader --> CompareFiles[Сравнение файлов]
    
    CompareFiles --> ForEachFile1[Для каждого файла name, info1 в files1]
    ForEachFile1 --> CheckName{Файл есть в files2?}
    CheckName -->|Нет| NextFile1[Следующий файл]
    CheckName -->|Да| CheckSize{Размеры совпадают?<br>info1.size == info2.size}
    CheckSize -->|Нет| NextFile1
    CheckSize -->|Да| PrintMatch[Вывод информации о совпадении]
    PrintMatch --> SetFound[Установка found = true]
    SetFound --> NextFile1
    NextFile1 --> MoreFiles1{Ещё файлы?}
    MoreFiles1 -->|Да| ForEachFile1
    MoreFiles1 -->|Нет| CheckFound{Были совпадения?}
    
    CheckFound -->|Нет| PrintNoMatch[Вывод: Одинаковых файлов не найдено]
    CheckFound -->|Да| Success[Завершение функции]
    
    PrintNoMatch --> Success
    
    ErrorDir1 --> ReturnMain[Возврат в main]
    ErrorDir2 --> ReturnMain
    Success --> ReturnMain
    
    ReturnMain --> Exit0[Завершение с кодом 0]
