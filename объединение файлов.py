import shutil
import sys


def merge_files(file1_path: str, file2_path: str, output_path: str) -> bool:
    try:
        # Открываем файлы в бинарном режиме ('rb' — чтение байтов, 'wb' — запись байтов)
        with (
            open(file1_path, "rb") as file1,
            open(file2_path, "rb") as file2,
            open(output_path, "wb") as out_file,
        ):

            # Копируем содержимое первого файла, затем второго
            shutil.copyfileobj(file1, out_file)
            shutil.copyfileobj(file2, out_file)

        print(f"Файлы успешно объединены в {output_path}!")
        return True

    except FileNotFoundError as e:
        print(f"Ошибка: не удалось открыть файл ({e.filename})", file=sys.stderr)
        return False
    except OSError as e:
        print(f"Ошибка при работе с файлами: {e}", file=sys.stderr)
        return False


def main():
    # В Python 3 поддержка UTF-8 и кириллицы в путях работает по умолчанию
    first_file = "часть_1.txt"
    second_file = "часть_2.txt"
    result_file = "итог.txt"

    merge_files(first_file, second_file, result_file)


if __name__ == "__main__":
    main()
