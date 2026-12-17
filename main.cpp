#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct Product {
    string name;
    int quantity;
    double price;
    double revenue;
    double share;
    char group;
};

void sortProducts(Product products[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (products[j].revenue < products[j + 1].revenue) {
                Product temp = products[j];
                products[j] = products[j + 1];
                products[j + 1] = temp;
            }
        }
    }
}

void abcAnalysis(Product products[], int n,
                 double total, double a, double b) {

    double sum = 0;

    for (int i = 0; i < n; i++) {

        products[i].share =
            products[i].revenue / total * 100;

        if (products[i].revenue == 0) {
            products[i].group = 'C';
        }
        else if (sum < a) {
            products[i].group = 'A';
        }
        else if (sum < b) {
            products[i].group = 'B';
        }
        else {
            products[i].group = 'C';
        }

        sum += products[i].share;
    }
}
int reverseTask(Product products[], int n,
                int index, double total, double a) {

    if (products[index].group == 'A') {
        return 0;
    }

    if (products[index].price == 0) {
        return -1;
    }

    int left = 1;
    int right = 2147483647;
    int result = -1;

    while (left <= right) {

        int mid = left + (right - left) / 2;

        double extra = mid * products[index].price;
        double newRevenue = products[index].revenue + extra;
        double newTotal = total + extra;

        double sum = 0;

        for (int i = 0; i < n; i++) {
            if (i != index &&
                (products[i].revenue > newRevenue ||
                (products[i].revenue == newRevenue && i < index))) {

                sum += products[i].revenue / newTotal * 100;
            }
        }

        if (sum < a) {
            result = mid;
            right = mid - 1;
        }
        else {
            if (mid == 2147483647) {
                break;
            }
            left = mid + 1;
        }
    }

    return result;
}

int main() {
    Product products[100] = {};
    int n;
    double total = 0;
    double a, b;

    cout << "Введите количество товаров: ";

    if (!(cin >> n) || n < 1 || n > 100) {
        cout << "Ошибка количества товаров";
        return 1;
    }

    cout << "Введите границу группы A (%): ";
    if (!(cin >> a)) {
        cout << "Ошибка ввода";
        return 1;
    }

    cout << "Введите границу группы B (%): ";
    if (!(cin >> b) || a <= 0 || a >= b || b >= 100) {
        cout << "Ошибка границ групп";
        return 1;
    }

    for (int i = 0; i < n; i++) {

        cout << "\nТовар №" << i + 1 << endl;

        cout << "Название товара: ";
        getline(cin >> ws, products[i].name);

        cout << "Количество продаж: ";
        if (!(cin >> products[i].quantity)
            || products[i].quantity < 0) {
            cout << "Ошибка количества продаж";
            return 1;
        }

        cout << "Цена товара: ";
        if (!(cin >> products[i].price)
            || products[i].price < 0) {
            cout << "Ошибка цены";
            return 1;
        }

        products[i].revenue =
            products[i].quantity * products[i].price;

        total += products[i].revenue;
    }

    if (total == 0) {
        cout << "Общая выручка равна нулю";
        return 1;
    }

    sortProducts(products, n);

    abcAnalysis(products, n, total, a, b);

    cout << fixed << setprecision(2);

    cout << "\nРезультаты ABC-анализа:\n";

    for (int i = 0; i < n; i++) {

        cout << products[i].name
             << " | " << products[i].revenue << " руб."
             << " | " << products[i].share << "%"
             << " | Группа " << products[i].group
             << endl;
    }

    cout << "\nОбщая выручка: "
         << total << " руб." << endl;
    int number;

    cout << "\nОбратная задача" << endl;

    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". "
             << products[i].name << endl;
    }

    cout << "Выберите номер товара: ";

    if (!(cin >> number) || number < 1 || number > n) {
        cout << "Ошибка номера товара" << endl;
        return 1;
    }

    int index = number - 1;

    int result = reverseTask(products, n, index, total, a);

    if (result == 0) {
        cout << "Товар уже находится в группе A" << endl;
    }
    else if (result == -1) {
        cout << "Не удалось достичь группы A" << endl;
    }
    else {
        cout << "Необходимо дополнительно продать: "
             << result << " шт." << endl;
    }
    return 0;
}