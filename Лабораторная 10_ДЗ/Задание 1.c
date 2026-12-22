#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

// Проверка масштаба
int proverka(int size)
{
    if (size >= 1 && size <= 10)
        return 1;
    else
        return 0;
}

// Вычисление площади
double ploshad(int size)
{
    return 12.75 * size * size;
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

    // На единицу длины приходится две клетки при масштабе 1.
    for (i = 0; i <= 9 * size; i++)
    {
        for (j = 0; j <= 12 * size; j++)
        {
            // Проверка принадлежности точки треугольнику
            if (4 * j + 3 * i >= 24 * size &&
                3 * j - 2 * i <= 18 * size &&
                12 * i - j <= 96 * size)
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
    char simvol = '*', noviy;

    setlocale(LC_CTYPE, "Russian");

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

        if (scanf("%d", &vibor) != 1)
            return 1;

        switch (vibor)
        {
        case 1:
            printf("Введите масштаб и символ: ");

            if (scanf("%d %c", &input, &noviy) != 2)
                return 1;

            if (proverka(input))
            {
                size = input;
                simvol = noviy;
            }
            else
                printf("Масштаб от 1 до 10\n");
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
            printf("Треугольник - фигура с тремя сторонами.\n");
            break;

        case 0:
            break;

        default:
            printf("Неверный пункт меню\n");
        }

    } while (vibor != 0);

    return 0;
}
