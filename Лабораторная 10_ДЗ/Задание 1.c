#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif
static int valid_size(int size)
{
    return size >= 1 && size <= 10;
}

static void draw_triangle(int size, char symbol)
{
    for (int row = 0; row <= 9 * size; row++) {
        for (int col = 0; col <= 12 * size; col++) {
            int inside = 4 * col + 3 * row >= 24 * size &&
                         3 * col - 2 * row <= 18 * size &&
                         12 * row - col <= 96 * size;
            putchar(inside ? symbol : ' ');
        }
        putchar('\n');
    }
}

static double area(int size)
{
    return 12.75 * size * size;
}

static void print_parameters(int size, char symbol)
{
    printf("Масштаб: %d, символ: %c\n", size, symbol);
}

int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    int choice, size = 5, input;
    char symbol = '*', new_symbol;
    do {
        puts("1 — задать масштаб и символ; 2 — нарисовать; 3 — параметры;");
        puts("4 — проверить; 5 — площадь; 6 — определение; 0 — выход");
        if (scanf("%d", &choice) != 1) return 1;
        switch (choice) {
            case 0: break;
            case 1:
                if (scanf("%d %c", &input, &new_symbol) != 2) return 1;
                if (valid_size(input)) {
                    size = input;
                    symbol = new_symbol;
                }
                else puts("Масштаб от 1 до 10.");
                break;
            case 2: draw_triangle(size, symbol); break;
            case 3: print_parameters(size, symbol); break;
            case 4: puts(valid_size(size) ? "Параметры допустимы" : "Ошибка"); break;
            case 5: printf("Площадь = %.2f\n", area(size)); break;
            case 6: puts("Треугольник — фигура с тремя сторонами."); break;
            default: puts("Нет такого пункта.");
        }
    } while (choice != 0);
    return 0;
}
