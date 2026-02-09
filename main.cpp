#include <iostream>
#include <string>
#include <libpq-fe.h>  // Заголовочный файл для работы с PostgreSQL (библиотека libpq)
#include <windows.h>   // Для функций Windows API (настройки кодировки консоли)

// Функция для выполнения SQL-запроса и вывода результатов в форматированном виде
// conn - указатель на подключение к базе данных
// query - SQL-запрос в виде строки
// title - заголовок для вывода результатов
void executeAndPrintQuery(PGconn* conn, const std::string& query, const std::string& title) {
    // Вывод заголовка запроса с разделительной линией
    std::cout << "\n" << title << "\n";
    std::cout << std::string(title.length(), '=') << "\n";

    // Выполнение SQL-запроса через библиотеку libpq
    // PQexec отправляет запрос на сервер PostgreSQL и получает результат
    PGresult* res = PQexec(conn, query.c_str());

    // Проверка статуса выполнения запроса
    // PGRES_TUPLES_OK означает успешное выполнение запроса, возвращающего данные (SELECT)
    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        // Если произошла ошибка, выводим сообщение об ошибке
        std::cerr << "Query error:\n" << PQerrorMessage(conn) << std::endl;
        PQclear(res);  // Освобождаем память, выделенную под результат
        return;        // Выходим из функции
    }

    // Получаем количество строк и столбцов в результате запроса
    int rows = PQntuples(res);  // Количество возвращенных строк (записей)
    int cols = PQnfields(res);  // Количество возвращенных столбцов (полей)

    // Проверяем, есть ли данные в результате
    if (rows == 0) {
        std::cout << "No data found.\n";
    }
    else {
        // Выводим заголовки столбцов (имена полей)
        for (int i = 0; i < cols; i++) {
            std::cout << PQfname(res, i);  // Получаем имя i-го столбца
            if (i < cols - 1) std::cout << " | ";  // Разделитель между столбцами
        }
        std::cout << "\n" << std::string(50, '-') << "\n";  // Разделительная линия

        // Выводим данные построчно
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                // Проверяем, является ли значение NULL
                // PQgetisnull возвращает 1, если значение NULL
                if (PQgetisnull(res, i, j)) {
                    std::cout << "NULL";
                }
                else {
                    // PQgetvalue возвращает значение как строку C
                    std::cout << PQgetvalue(res, i, j);
                }
                if (j < cols - 1) std::cout << " | ";  // Разделитель между значениями
            }
            std::cout << std::endl;  // Переход на новую строку для следующей записи
        }
    }

    // Выводим общее количество строк
    std::cout << "Total rows: " << rows << "\n";

    // Освобождаем память, выделенную под результат запроса
    // Это важно делать для предотвращения утечек памяти
    PQclear(res);
}

int main() {
    // Настройка кодировки консоли для корректного отображения UTF-8 символов
    SetConsoleOutputCP(CP_UTF8);   // Устанавливаем кодировку вывода
    SetConsoleCP(CP_UTF8);         // Устанавливаем кодировку ввода

    // Строка подключения к базе данных PostgreSQL
    // Содержит все необходимые параметры для установления соединения
    const char* conninfo =
        "host=localhost "     // Адрес сервера (локальный компьютер)
        "port=5432 "          // Порт PostgreSQL (стандартный порт 5432)
        "dbname=dishonerd_db " // Имя базы данных
        "user=postgres "      // Имя пользователя БД
        "password=1594826";   // Пароль пользователя

    // Установление соединения с базой данных
    // PQconnectdb создает новое соединение с сервером PostgreSQL
    PGconn* conn = PQconnectdb(conninfo);

    // Проверка успешности подключения
    // CONNECTION_OK означает, что подключение установлено успешно
    if (PQstatus(conn) != CONNECTION_OK) {
        // Если подключение не удалось, выводим сообщение об ошибке
        std::cerr << "Connection error:\n" << PQerrorMessage(conn) << std::endl;
        PQfinish(conn);  // Закрываем соединение и освобождаем ресурсы
        return 1;        // Завершаем программу с кодом ошибки
    }

    // Вывод приветственного сообщения при успешном подключении
    std::cout << "=========================================\n";
    std::cout << "  Database: Dishonored Characters\n";
    std::cout << "  Connection: Successful!\n";
    std::cout << "=========================================\n\n";

    int choice = 0;  // Переменная для хранения выбора пользователя

    // Главный цикл программы - отображает меню до выбора "Выход"
    while (true) {
        // Вывод меню с доступными опциями
        std::cout << "\n=== MAIN MENU ===\n";
        std::cout << "1. All characters with cities and factions\n";
        std::cout << "2. Character abilities\n";
        std::cout << "3. Number of characters in each faction\n";
        std::cout << "4. Characters with more than one ability\n";
        std::cout << "5. Characters from Dunwall\n";
        std::cout << "6. Abilities with mana cost > 25\n";
        std::cout << "7. Maximum ability level\n";
        std::cout << "8. Average ability level\n";
        std::cout << "9. Characters without abilities\n";
        std::cout << "10. Number of abilities per character\n";
        std::cout << "11. Exit\n";
        std::cout << "\nEnter your choice (1-11): ";

        // Чтение выбора пользователя
        std::cin >> choice;

        // Проверка корректности ввода (должно быть число)
        if (std::cin.fail()) {
            std::cin.clear();  // Сброс флагов ошибок потока ввода
            std::cin.ignore(10000, '\n');  // Очистка буфера ввода
            std::cout << "Invalid input! Please enter a number.\n";
            continue;  // Возврат к началу цикла для повторного ввода
        }

        // Проверка выхода из программы
        if (choice == 11) {
            std::cout << "Goodbye!\n";
            break;  // Выход из цикла while
        }

        // Оператор switch для обработки выбора пользователя
        // Каждый case соответствует одному пункту меню
        switch (choice) {
        case 1: {
            // Запрос: Все персонажи с их городами и фракциями
            // Используется JOIN для соединения трех таблиц
            std::string query =
                "SELECT c.name AS character, f.name AS faction, ct.name AS city "
                "FROM characters c "
                "JOIN factions f ON c.faction_id = f.id "      // Связь по фракциям
                "JOIN cities ct ON c.city_id = ct.id "         // Связь по городам
                "ORDER BY c.name;";                            // Сортировка по имени
            executeAndPrintQuery(conn, query, "ALL CHARACTERS WITH CITIES AND FACTIONS");
            break;
        }

        case 2: {
            // Запрос: Способности персонажей с уровнями
            // Соединяем таблицы через связующую таблицу character_abilities
            std::string query =
                "SELECT c.name, a.name AS ability, ca.level "
                "FROM characters c "
                "JOIN character_abilities ca ON c.id = ca.character_id "  // Связь персонажей со способностями
                "JOIN abilities a ON ca.ability_id = a.id "              // Связь с таблицей способностей
                "ORDER BY c.name, a.name;";                              // Сортировка
            executeAndPrintQuery(conn, query, "CHARACTER ABILITIES");
            break;
        }

        case 3: {
            // Запрос: Количество персонажей в каждой фракции
            // Используется GROUP BY для группировки и COUNT для подсчета
            // LEFT JOIN чтобы включить фракции без персонажей
            std::string query =
                "SELECT f.name, COUNT(c.id) AS character_count "
                "FROM factions f "
                "LEFT JOIN characters c ON f.id = c.faction_id "  // LEFT JOIN для всех фракций
                "GROUP BY f.name;";                               // Группировка по имени фракции
            executeAndPrintQuery(conn, query, "NUMBER OF CHARACTERS IN EACH FACTION");
            break;
        }

        case 4: {
            // Запрос: Персонажи с более чем одной способностью
            // GROUP BY + HAVING для фильтрации групп
            std::string query =
                "SELECT c.name "
                "FROM characters c "
                "JOIN character_abilities ca ON c.id = ca.character_id "
                "GROUP BY c.name "                         // Группировка по персонажу
                "HAVING COUNT(ca.ability_id) > 1;";        // Условие для групп
            executeAndPrintQuery(conn, query, "CHARACTERS WITH MORE THAN ONE ABILITY");
            break;
        }

        case 5: {
            // Запрос: Персонажи из города Dunwall
            // Простой запрос с WHERE для фильтрации
            std::string query =
                "SELECT c.name "
                "FROM characters c "
                "JOIN cities ct ON c.city_id = ct.id "
                "WHERE ct.name = 'Dunwall';";  // Фильтр по названию города
            executeAndPrintQuery(conn, query, "CHARACTERS FROM DUNWALL");
            break;
        }

        case 6: {
            // Запрос: Способности с стоимостью маны больше 25
            // WHERE для фильтрации и ORDER BY для сортировки
            std::string query =
                "SELECT name, mana_cost "
                "FROM abilities "
                "WHERE mana_cost > 25 "          // Условие фильтрации
                "ORDER BY mana_cost DESC;";      // Сортировка по убыванию
            executeAndPrintQuery(conn, query, "ABILITIES WITH MANA COST > 25");
            break;
        }

        case 7: {
            // Запрос: Максимальный уровень способности
            // Агрегатная функция MAX()
            std::string query =
                "SELECT MAX(level) AS max_level FROM character_abilities;";
            executeAndPrintQuery(conn, query, "MAXIMUM ABILITY LEVEL");
            break;
        }

        case 8: {
            // Запрос: Средний уровень способностей
            // Агрегатная функция AVG() с округлением до 2 знаков
            std::string query =
                "SELECT ROUND(AVG(level)::numeric, 2) AS avg_level FROM character_abilities;";
            executeAndPrintQuery(conn, query, "AVERAGE ABILITY LEVEL");
            break;
        }

        case 9: {
            // Запрос: Персонажи без способностей
            // Используется LEFT JOIN + IS NULL для поиска отсутствующих связей
            std::string query =
                "SELECT c.name "
                "FROM characters c "
                "LEFT JOIN character_abilities ca ON c.id = ca.character_id "
                "WHERE ca.character_id IS NULL;";  // Ищем персонажей без записей в связующей таблице
            executeAndPrintQuery(conn, query, "CHARACTERS WITHOUT ABILITIES");
            break;
        }

        case 10: {
            // Запрос: Количество способностей у каждого персонажа
            // GROUP BY + COUNT с сортировкой по количеству способностей
            std::string query =
                "SELECT c.name, COUNT(ca.ability_id) AS ability_count "
                "FROM characters c "
                "LEFT JOIN character_abilities ca ON c.id = ca.character_id "
                "GROUP BY c.name "                         // Группировка по персонажу
                "ORDER BY ability_count DESC;";            // Сортировка по убыванию количества
            executeAndPrintQuery(conn, query, "NUMBER OF ABILITIES PER CHARACTER");
            break;
        }

        default:
            // Обработка некорректного выбора (не 1-11)
            std::cout << "Invalid choice! Please select 1-11.\n";
            break;
        }

        // Пауза перед следующим выводом меню
        // Позволяет пользователю просмотреть результаты перед продолжением
        std::cout << "\nPress Enter to continue...";
        std::cin.ignore();   // Игнорируем оставшийся символ новой строки
        std::cin.get();      // Ожидаем нажатия Enter
    }

    // Очистка ресурсов перед завершением программы
    // PQfinish закрывает соединение и освобождает все связанные ресурсы
    PQfinish(conn);

    return 0;  // Успешное завершение программы
}