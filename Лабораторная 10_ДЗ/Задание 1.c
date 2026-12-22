#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

#define MAX_SIZE 10
#define BASE_AREA 38.0

// Проверка масштаба
int proverka(int size)
{
    if (size >= 1 && size <= MAX_SIZE)
        return 1;
    else
        return 0;
}

// Вычисление площади
double ploshad(int size)
{
    return BASE_AREA * size * size;
}

// Вывод параметров
void parametri(int size, char simvol)
{
    printf("Масштаб: %d\n", size);
    printf("Символ: %c\n", simvol);
}

// Рисование треугольника
void risovanie(int size, char simvol)
{
    int i, j;

    // Вершины (столбец, строка) при масштабе 1: A(0, 7), B(6, 0), C(10, 8).
    for (i = 0; i <= 8 * size; i++)
    {
        for (j = 0; j <= 10 * size; j++)
        {
            // Проверяем стороны AB, BC и AC, включая границу.
            if (7 * j + 6 * i >= 42 * size &&
                2 * j - i <= 12 * size &&
                10 * i - j <= 70 * size)
            {
                printf("%c", simvol);
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main(void)
{
    int vibor, size = 5, input;
    char simvol = '*', noviy, extra;
    char line[80];

    setlocale(LC_CTYPE, "Russian");

    printf("Это всё о треугольнике\n");

    do
    {
        printf("\n1 - Задать масштаб и символ\n");
        printf("2 - Нарисовать треугольник\n");
        printf("3 - Вывести параметры\n");
        printf("4 - Проверить параметры\n");
        printf("5 - Рассчитать площадь\n");
        printf("6 - Вывести определение\n");
        printf("0 - Выход\n");
        printf("Выберите пункт меню: ");

        if (fgets(line, sizeof(line), stdin) == NULL)
            break;

        // После номера команды не должно быть лишних символов.
        if (sscanf(line, "%4d %c", &vibor, &extra) != 1)
            vibor = -1;

        switch (vibor)
        {
        case 1:
            printf("Введите масштаб и символ: ");

            if (fgets(line, sizeof(line), stdin) == NULL)
                return 0;

            if (sscanf(line, "%4d %c %c", &input, &noviy, &extra) != 2)
            {
                printf("Введите целый масштаб и один символ, например 2 #.\n");
                break;
            }

            if (proverka(input))
            {
                size = input;
                simvol = noviy;
            }
            else
                printf("Масштаб от 1 до %d\n", MAX_SIZE);
            break;

        case 2:
            if (proverka(size))
                risovanie(size, simvol);
            break;

        case 3:
            parametri(size, simvol);
            break;

        case 4:
            if (proverka(size))
                printf("Параметры допустимы\n");
            else
                printf("Ошибка\n");
            break;

        case 5:
            if (proverka(size))
                printf("Площадь = %.2f\n", ploshad(size));
            break;

        case 6:
            printf("Треугольник - многоугольник с тремя сторонами.\n");
            break;

        case 0:
            break;

        default:
            printf("Неверный пункт меню\n");
        }

    } while (vibor != 0);

    return 0;
}
