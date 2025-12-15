#include <iostream>
#include <vector>
#include <cstdlib>   // rand, srand
#include <ctime>     // time
#include <iomanip>   // setw
#include <limits>    // numeric_limits
#include <utility>   // pair

using namespace std;

vector<int> generate_vector(int n) {
    vector<int> a(n);
    const int MIN_VAL = -50;
    const int MAX_VAL = 50;

    for (int i = 0; i < n; ++i) {
        a[i] = (rand() % (MAX_VAL - MIN_VAL + 1)) + MIN_VAL;
    }
    return a;
}


void print_vector(const vector<int>& a, int width) {
    for (const auto& element : a) {
        cout << setw(width) << element;
    }
    cout << endl;
}

pair<int, int> find_smallest_odd_recursive_helper(
    const vector<int>& a,
    int current_index,
    int smallest_odd_index_so_far,
    int smallest_odd_value_so_far
) {
    // Базовий випадок: якщо ми пройшли весь вектор
    if (current_index >= a.size()) {
        return { smallest_odd_index_so_far, smallest_odd_value_so_far };
    }

    int current_val = a[current_index];
    int new_index = smallest_odd_index_so_far;
    int new_value = smallest_odd_value_so_far;

    // Рекурсивний крок: перевірка та оновлення
    if (current_val % 2 != 0) {
        if (current_val < smallest_odd_value_so_far) {
            new_value = current_val;
            new_index = current_index;
        }
    }

    // Рекурсивний виклик для наступного елемента
    return find_smallest_odd_recursive_helper(
        a,
        current_index + 1,
        new_index,
        new_value
    );
}

int find_index_of_smallest_odd_recursive(const vector<int>& a) {
    int initial_min_value = numeric_limits<int>::max();

    // Викликаємо допоміжну функцію, починаючи з індексу 0
    pair<int, int> result = find_smallest_odd_recursive_helper(
        a,
        0,
        -1, // Початковий індекс
        initial_min_value
    );

    return result.first; // Повертаємо знайдений індекс
}
int main() {
    cout << "=== СПОСІБ 2: РЕКУРСИВНИЙ АЛГОРИТМ (ПОШУК МІН. НЕПАРНОГО) ===" << endl;

    // Ініціалізація генератора випадкових чисел (використовуємо інший seed)
    srand(static_cast<unsigned int>(time(0)) + 1);

    const int N = 15;
    const int FORMAT_WIDTH = 5;

    // 1. Сформувати масив
    vector<int> arr = generate_vector(N);

    cout << "\nПочатковий вектор (N = " << N << "):" << endl;
    // 2. Вивести його на екран
    print_vector(arr, FORMAT_WIDTH);

    // 3. Виконати вказані у завдання дії
    int result_index = find_index_of_smallest_odd_recursive(arr);

    // 4. Вивести результат
    cout << "\n--- Результат виконання завдання ---" << endl;

    if (result_index != -1) {
        cout << "Індекс найменшого непарного елемента: " << result_index << endl;
        cout << "Значення найменшого непарного елемента: " << arr[result_index] << endl;
    }
    else {
        cout << "У векторі немає непарних елементів." << endl;
    }

    return 0;
}