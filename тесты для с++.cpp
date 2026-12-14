#include <iostream>
#include <fstream>
#include <string>
#include <cassert>
#include <cstdio> // для std::remove

#ifdef _WIN32
#include <windows.h>
#endif

// --- Тестируемая функция ---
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

// --- Вспомогательные функции для тестов ---
void createDummyFile(const std::string& path, const std::string& content) {
    std::ofstream f(path, std::ios::binary);
    f << content;
}

std::string readFileContent(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
}

// --- Набор тестов белого ящика ---
void runWhiteBoxTests() {
    std::cout << "=== ЗАПУСК ТЕСТОВ БЕЛОГО ЯЩИКА ===\n\n";

    // Подготовка тестовых файлов
    createDummyFile("test1.txt", "Часть 1 + ");
    createDummyFile("test2.txt", "Часть 2");
    createDummyFile("empty.txt", "");

    // TC-1: Покрытие ветви !file1.is_open()
    std::cout << "[TC-1] Проверка отсутствия 1-го файла: ";
    assert(mergeFiles("missing1.txt", "test2.txt", "out.txt") == false);
    std::cout << "ПРОЙДЕН\n\n";

    // TC-2: Покрытие ветви !file2.is_open()
    std::cout << "[TC-2] Проверка отсутствия 2-го файла: ";
    assert(mergeFiles("test1.txt", "missing2.txt", "out.txt") == false);
    std::cout << "ПРОЙДЕН\n\n";

    // TC-3: Покрытие ветви !outFile.is_open() (недопустимый путь)
    std::cout << "[TC-3] Проверка ошибки создания выходного файла: ";
    assert(mergeFiles("test1.txt", "test2.txt", "non_existent_folder/out.txt") == false);
    std::cout << "ПРОЙДЕН\n\n";

    // TC-4: Покрытие основной ветви (успешное слияние)
    std::cout << "[TC-4] Проверка корректного объединения: ";
    assert(mergeFiles("test1.txt", "test2.txt", "out.txt") == true);
    assert(readFileContent("out.txt") == "Часть 1 + Часть 2");
    std::cout << "ПРОЙДЕН\n\n";

    // TC-5: Граничный тест (склейка пустых файлов)
    std::cout << "[TC-5] Проверка пустых файлов: ";
    assert(mergeFiles("empty.txt", "empty.txt", "out.txt") == true);
    assert(readFileContent("out.txt") == "");
    std::cout << "ПРОЙДЕН\n\n";

    // Очистка временных файлов после тестов
    std::remove("test1.txt");
    std::remove("test2.txt");
    std::remove("empty.txt");
    std::remove("out.txt");

    std::cout << "=== ВСЕ 5 ТЕСТОВ УСПЕШНО ПРОЙДЕНЫ (100% покрытие ветвей) ===\n";
}

int main() {
    setlocale(LC_ALL, "Russian");
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    runWhiteBoxTests();
    return 0;
}
