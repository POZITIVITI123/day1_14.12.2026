#include <iostream>
#include <fstream>
#include <string>

// Подключаем библиотеку Windows для корректной работы кириллицы в консоли
#ifdef _WIN32
#include <windows.h>
#endif

bool mergeFiles(const std::string& file1Path, const std::string& file2Path, const std::string& outputPath) {
    std::ifstream file1(file1Path, std::ios::binary);
    std::ifstream file2(file2Path, std::ios::binary);
    std::ofstream outFile(outputPath, std::ios::binary);

    if (!file1.is_open()) {
        std::cerr << "Ошибка: не удалось открыть первый файл (" << file1Path << ")\n";
        return false;
    }
    if (!file2.is_open()) {
        std::cerr << "Ошибка: не удалось открыть второй файл (" << file2Path << ")\n";
        return false;
    }
    if (!outFile.is_open()) {
        std::cerr << "Ошибка: не удалось создать выходной файл (" << outputPath << ")\n";
        return false;
    }

    outFile << file1.rdbuf() << file2.rdbuf();

    std::cout << "Файлы успешно объединены в " << outputPath << "!\n";
    return true;
}

int main() {
    // Настраиваем русскую локаль и кодировку UTF-8 для консоли
    setlocale(LC_ALL, "Russian");
#ifdef _WIN32
    SetConsoleCP(65001);       // Кодировка ввода
    SetConsoleOutputCP(65001); // Кодировка вывода
#endif

    // Теперь можно безопасно использовать русские названия файлов
    std::string firstFile = "часть_1.txt";
    std::string secondFile = "часть_2.txt";
    std::string resultFile = "итог.txt";

    mergeFiles(firstFile, secondFile, resultFile);

    return 0;
}
