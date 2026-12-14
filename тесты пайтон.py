import io
import os
import shutil
import sys
import tempfile
import unittest
from unittest.mock import patch


# --- Тестируемая функция ---
def merge_files(file1_path: str, file2_path: str, output_path: str) -> bool:
    try:
        with (
            open(file1_path, "rb") as file1,
            open(file2_path, "rb") as file2,
            open(output_path, "wb") as out_file,
        ):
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


# --- Набор тестов белого ящика ---
class TestMergeFilesWhiteBox(unittest.TestCase):

    def setUp(self):
        # Создаём временную папку перед каждым тестом
        self.test_dir = tempfile.mkdtemp()
        self.file1 = os.path.join(self.test_dir, "часть_1.txt")
        self.file2 = os.path.join(self.test_dir, "часть_2.txt")
        self.empty_file = os.path.join(self.test_dir, "пустой.txt")
        self.out_file = os.path.join(self.test_dir, "итог.txt")

        with open(self.file1, "wb") as f:
            f.write("Привет, ".encode("utf-8"))
        with open(self.file2, "wb") as f:
            f.write("мир!".encode("utf-8"))
        with open(self.empty_file, "wb") as f:
            pass

    def tearDown(self):
        # Удаляем временную папку после каждого теста
        shutil.rmtree(self.test_dir)

    def test_tc1_normal_execution_branch(self):
        """TC-1: Покрытие основной ветки try (успешное объединение)"""
        result = merge_files(self.file1, self.file2, self.out_file)
        self.assertTrue(result)
        self.assertTrue(os.path.exists(self.out_file))

        with open(self.out_file, "rb") as f:
            self.assertEqual(f.read().decode("utf-8"), "Привет, мир!")

    def test_tc2_first_file_not_found_branch(self):
        """TC-2: Покрытие ветки except FileNotFoundError на первом файле"""
        missing = os.path.join(self.test_dir, "нет_файла_1.txt")

        with patch("sys.stderr", new=io.StringIO()) as fake_err:
            result = merge_files(missing, self.file2, self.out_file)
            self.assertFalse(result)
            self.assertIn(missing, fake_err.getvalue())

    def test_tc3_second_file_not_found_branch(self):
        """TC-3: Покрытие ветки except FileNotFoundError на втором файле"""
        missing = os.path.join(self.test_dir, "нет_файла_2.txt")

        with patch("sys.stderr", new=io.StringIO()) as fake_err:
            result = merge_files(self.file1, missing, self.out_file)
            self.assertFalse(result)
            self.assertIn(missing, fake_err.getvalue())

    def test_tc4_os_error_branch(self):
        """TC-4: Покрытие ветки except OSError (передача папки вместо имени выходного файла)"""
        with patch("sys.stderr", new=io.StringIO()) as fake_err:
            # Попытка открыть директорию self.test_dir в режиме 'wb' вызовет OSError
            result = merge_files(self.file1, self.file2, self.test_dir)
            self.assertFalse(result)
            self.assertIn("Ошибка при работе с файлами", fake_err.getvalue())

    def test_tc5_empty_files_boundary(self):
        """TC-5: Граничный тест на пустых файлах"""
        result = merge_files(self.empty_file, self.empty_file, self.out_file)
        self.assertTrue(result)
        self.assertEqual(os.path.getsize(self.out_file), 0)


if __name__ == "__main__":
    unittest.main(verbosity=2)
