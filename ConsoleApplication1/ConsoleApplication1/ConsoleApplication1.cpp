#include <iostream>
#include <omp.h>

int main() {
    std::cout << "--- Завдання 2: Визначення версії OpenMP ---" << std::endl;
#ifdef _OPENMP
    std::cout << "Підтримувана версія OpenMP: " << _OPENMP << std::endl;
#else
    std::cout << "OpenMP не підтримується." << std::endl;
#endif
    std::cout << std::endl;

    // ======================================================================

    std::cout << "--- Завдання 3: Виконання послідовної області ---" << std::endl;
    std::cout << "Ця частина коду виконується в послідовній області." << std::endl;
    std::cout << "Кількість потоків тут: " << omp_get_num_threads() << std::endl;
    std::cout << std::endl;

    // ======================================================================

    std::cout << "--- Завдання 1 (Приклад 1): Базова паралельна область ---" << std::endl;
#pragma omp parallel
    {
        int thread_id = omp_get_thread_num();

        if (thread_id == 0) {
            std::cout << "Я МАЙСТЕР-ПОТІК (ID: " << thread_id << "), і я створив " << omp_get_num_threads() << " потоків." << std::endl;
        }
        else {
            std::cout << "Я робочий потік з ID: " << thread_id << "." << std::endl;
        }
    }
    std::cout << std::endl;

    // ======================================================================

    std::cout << "--- Завдання 1 (Приклад 2): Паралельна область з num_threads ---" << std::endl;
#pragma omp parallel num_threads(10)
    {
        std::cout << "Потік " << omp_get_thread_num() << " з 10 працює тут." << std::endl;
    }
    std::cout << std::endl;

    // ======================================================================

    std::cout << "--- Завдання 1 (Приклад 3): Встановлення фіксованої кількості потоків ---" << std::endl;

    omp_set_dynamic(0);

    omp_set_num_threads(16);

    std::cout << "Програмно встановлено 16 потоків." << std::endl;
#pragma omp parallel
    {
#pragma omp single
        std::cout << "Перша область після встановлення: виконується " << omp_get_num_threads() << " потоками." << std::endl;
    }

    std::cout << "Тепер запускаємо область з опцією num_threads(10), яка має пріоритет." << std::endl;
#pragma omp parallel num_threads(10)
    {
#pragma omp single
        std::cout << "Друга область (з num_threads(10)): виконується " << omp_get_num_threads() << " потоками." << std::endl;
    }
    std::cout << std::endl;

    // ======================================================================

    std::cout << "--- Завдання 4 та 5: Підсумки ---" << std::endl;
    std::cout << "Ця програма демонструє, що:" << std::endl;
    std::cout << "1. Програма OpenMP починається і закінчується як послідовна (один потік)." << std::endl;
    std::cout << "2. Вона не може складатися ТІЛЬКИ з паралельних областей." << std::endl;
    std::cout << "3. Майстер-потік (ID 0) ініціює паралелізм і продовжує роботу після його завершення." << std::endl;

    return 0;
}

