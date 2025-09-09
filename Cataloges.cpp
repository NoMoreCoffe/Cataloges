#include <iostream>
#include <filesystem>
#include <map>
#include <string>
#include <iomanip>

namespace fs = std::filesystem;

struct FileInfo {
    std::string name;
    uintmax_t size;
    fs::path path;
};

void compareDirectories(const std::string& dir1, const std::string& dir2) {
    try {
        // Проверяем существование каталогов
        if (!fs::exists(dir1) || !fs::is_directory(dir1)) {
            std::cerr << "Ошибка: каталог " << dir1 << " не существует или не является каталогом\n";
            return;
        }

        if (!fs::exists(dir2) || !fs::is_directory(dir2)) {
            std::cerr << "Ошибка: каталог " << dir2 << " не существует или не является каталогом\n";
            return;
        }

        // Собираем информацию о файлах из первого каталога
        std::map<std::string, FileInfo> files1;
        for (const auto& entry : fs::recursive_directory_iterator(dir1)) {
            if (entry.is_regular_file()) {
                FileInfo info;
                info.name = entry.path().filename().string();
                info.size = entry.file_size();
                info.path = entry.path();
                files1[info.name] = info;
            }
        }

        // Собираем информацию о файлах из второго каталога
        std::map<std::string, FileInfo> files2;
        for (const auto& entry : fs::recursive_directory_iterator(dir2)) {
            if (entry.is_regular_file()) {
                FileInfo info;
                info.name = entry.path().filename().string();
                info.size = entry.file_size();
                info.path = entry.path();
                files2[info.name] = info;
            }
        }

        // Ищем одинаковые файлы
        bool found = false;
        std::cout << "Одинаковые файлы:\n";
        std::cout << std::setw(40) << std::left << "Имя файла"
            << std::setw(15) << "Размер (байт)"
            << std::setw(25) << "Путь в каталоге 1"
            << "Путь в каталоге 2" << std::endl;
        std::cout << std::string(100, '-') << std::endl;

        for (const auto& [name, info1] : files1) {
            if (files2.find(name) != files2.end()) {
                const auto& info2 = files2[name];
                if (info1.size == info2.size) {
                    found = true;
                    std::cout << std::setw(40) << std::left << name
                        << std::setw(15) << info1.size
                        << std::setw(25) << info1.path.string()
                        << info2.path.string() << std::endl;
                }
            }
        }

        if (!found) {
            std::cout << "Одинаковых файлов не найдено.\n";
        }

    }
    catch (const fs::filesystem_error& e) {
        std::cerr << "Ошибка файловой системы: " << e.what() << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }
}

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "");
    if (argc != 3) {
        std::cout << "Использование: " << argv[0] << " <каталог1> <каталог2>\n";
        std::cout << "Пример: " << argv[0] << " /path/to/dir1 /path/to/dir2\n";
        return 1;
    }

    std::string dir1 = argv[1];
    std::string dir2 = argv[2];

    compareDirectories(dir1, dir2);

    return 0;
}